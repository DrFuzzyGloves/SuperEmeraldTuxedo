#!/usr/bin/env python3
"""Super Emerald: control-flow audit of the event scripts.

Run from the repo root:  python3 tools/sfr/se/audit_scripts.py [--all] [--json FILE]

Walks every script that the player can start from a map (objects, signs,
coordinate triggers) through goto / call / conditional branches / switch and
reports:

  lock-end      a path that ends the script while the player is still locked
                (the player can no longer move: soft lock)
  switch-gap    a switch on a Super Emerald variable with no fallback, where the
                variable can hold a value that no case handles
  flag-never-set   a condition on a flag that no script or C file ever sets
                   (one branch is dead, the other is always taken)
  var-never-value  a comparison with a value that the variable never receives
  reward-lost   giveitem followed by setflag/setvar before VAR_RESULT is checked

By default only findings in Super Emerald content are printed (files and maps
added or rewritten for this hack). --all includes the inherited vanilla scripts.
The analysis follows the script text; it does not know what C specials do, so
each finding is a candidate to confirm in the source or in the emulator.
"""
import glob, json, os, re, sys
from collections import defaultdict

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..')
os.chdir(ROOT)

LABEL = re.compile(r'^([A-Za-z_]\w*)::?\s*(@.*)?$')
labels = {}          # label -> (file, index into lines)
lines_of = {}        # file -> list of stripped statements
for f in sorted(glob.glob('data/**/*.inc', recursive=True) + glob.glob('data/*.s')):
    raw = open(f, errors='replace').read().split('\n')
    out = []
    for line in raw:
        s = line.split('@')[0].strip() if '"' not in line else line.strip()
        out.append(s)
        m = LABEL.match(s)
        if m:
            labels[m.group(1)] = (f, len(out) - 1)
    lines_of[f] = out

def is_se(where):
    f = where[0] if isinstance(where, tuple) else where
    return ('/se_' in f or '_sinnoh/' in f or '_hns/' in f or '_Frlg/' in f
            or 'scripts/se' in f)

TERMINATORS = ('end', 'return', 'step_end')
WARPS = ('warp', 'warpsilent', 'warpdoor', 'warphole', 'warpteleport', 'warpspinenter',
         'warpwhitefade', 'warpmossdeepgym', 'warp_silent', 'special DoDiveWarp',
         'special DoFallWarp', 'special ExitSafariMode')
BATTLES = ('trainerbattle', 'dotrainerbattle', 'gotopostbattlescript', 'gotobeatenscript')
LOCKS = ('lock', 'lockall')
RELEASES = ('release', 'releaseall')

findings = []
GLOBAL_SEEN = set()
REPORTED = set()
def report(kind, where, msg):
    findings.append({'kind': kind, 'file': where[0], 'line': where[1] + 1, 'msg': msg})

def args_of(stmt):
    parts = stmt.split(None, 1)
    if len(parts) < 2:
        return []
    return [a.strip() for a in parts[1].split(',')]

def walk(entry, entry_where):
    """Depth-first over (label, line, locked) states."""
    if entry not in labels:
        return
    seen = GLOBAL_SEEN
    stack = [(labels[entry][0], labels[entry][1] + 1, False, ())]
    reported = REPORTED
    while stack:
        f, i, locked, callstack = stack.pop()
        key = (f, i, locked, callstack[-1] if callstack else None)
        if key in seen:
            continue
        seen.add(key)
        L = lines_of[f]
        while i < len(L):
            s = L[i]
            if not s or s.startswith('.') and not s.startswith('.string'):
                if s.startswith('.byte') or s.startswith('.2byte') or s.startswith('.4byte'):
                    break  # data, not code
                i += 1
                continue
            if s.startswith('.string'):
                break
            op = s.split()[0]
            a = args_of(s)
            if LABEL.match(s):
                i += 1
                continue
            if op in LOCKS:
                locked = True
            elif op in RELEASES:
                locked = False
            elif op in ('end', 'step_end'):
                if locked and (f, i) not in reported:
                    reported.add((f, i))
                    report('lock-end', (f, i), 'script started by %s ends without release (NPCs stay frozen until the map reloads)' % entry)
                break
            elif op == 'return':
                if callstack:
                    rf, ri = callstack[-1]
                    stack.append((rf, ri, locked, callstack[:-1]))
                break
            elif op.startswith(BATTLES) or any(s.startswith(w) for w in WARPS):
                break
            elif op == 'goto' and a:
                if a[0] in labels:
                    stack.append((labels[a[0]][0], labels[a[0]][1] + 1, locked, callstack))
                break
            elif op == 'call' and a:
                if a[0] in labels and len(callstack) < 4:
                    stack.append((labels[a[0]][0], labels[a[0]][1] + 1, locked, callstack + ((f, i + 1),)))
                    break
            elif op.startswith('goto_if') and a:
                t = a[-1]
                if t in labels:
                    stack.append((labels[t][0], labels[t][1] + 1, locked, callstack))
            elif op.startswith('call_if') and a:
                t = a[-1]
                if t in labels and len(callstack) < 4:
                    stack.append((labels[t][0], labels[t][1] + 1, locked, callstack + ((f, i + 1),)))
            elif op == 'case' and len(a) >= 2:
                t = a[1]
                if t in labels:
                    stack.append((labels[t][0], labels[t][1] + 1, locked, callstack))
            i += 1

# ---------------------------------------------------------------- entry points
entries = []
for mj in sorted(glob.glob('data/maps/*/map.json')):
    j = json.load(open(mj))
    for kind in ('object_events', 'coord_events', 'bg_events'):
        for e in j.get(kind) or []:
            sc = e.get('script')
            if sc and sc not in ('0', '0x0', 'NULL') and sc in labels:
                if kind == 'object_events' and e.get('trainer_type', 'TRAINER_TYPE_NONE') != 'TRAINER_TYPE_NONE':
                    continue  # the battle engine owns the lock for sight trainers
                entries.append((sc, (mj, 0)))
done = set()
for sc, where in entries:
    if sc in done:
        continue
    done.add(sc)
    walk(sc, where)

# ---------------------------------------------------------------- switch gaps
var_values = defaultdict(set)   # values that scripts store in a variable
var_dynamic = set()             # set from C or copied: any value possible
c_var_writes, c_flag_sets = set(), set()
for f in glob.glob('src/*.c') + glob.glob('src/data/*.h'):
    t = open(f, errors='replace').read()
    c_var_writes.update(re.findall(r'(?:VarSet|GetVarPointer)\(\s*(VAR_\w+)', t))
    c_flag_sets.update(re.findall(r'FlagSet\(\s*(FLAG_\w+)', t))
for f, L in lines_of.items():
    for s in L:
        m = re.match(r'(setvar|addvar|subvar|copyvar|setorcopyvar)\s+(\w+)\s*,\s*(\S+)', s)
        if m:
            op, v, val = m.groups()
            if op == 'setvar' and re.match(r'^(0x[0-9a-fA-F]+|\d+)$', val):
                var_values[v].add(int(val, 0))
            else:
                var_dynamic.add(v)
var_dynamic |= c_var_writes

for f, L in lines_of.items():
    for i, s in enumerate(L):
        m = re.match(r'switch\s+(VAR_SE_\w+|VAR_SFR_\w+)', s)
        if not m:
            continue
        v = m.group(1)
        j = i + 1; cases = set()
        while j < len(L) and L[j].startswith('case'):
            c = args_of(L[j])[0]
            if re.match(r'^(0x[0-9a-fA-F]+|\d+)$', c):
                cases.add(int(c, 0))
            j += 1
        nxt = L[j] if j < len(L) else ''
        if nxt.split()[0:1] in (['end'], ['return']) and v not in var_dynamic:
            missing = sorted((var_values[v] | {0}) - cases)
            if missing:
                report('switch-gap', (f, i), 'switch %s has no case for value(s) %s that scripts can store' % (v, missing))

# ---------------------------------------------------------------- flags and vars never set
flag_set = set(); flag_tested = defaultdict(list)
for f, L in lines_of.items():
    for i, s in enumerate(L):
        for m in re.finditer(r'\b(setflag|clearflag)\s+(FLAG_\w+)', s):
            if m.group(1) == 'setflag':
                flag_set.add(m.group(2))
        m = re.match(r'(goto_if_set|goto_if_unset|call_if_set|call_if_unset|checkflag)\s+(FLAG_\w+)', s)
        if m:
            flag_tested[m.group(2)].append((f, i))
flag_set |= c_flag_sets
# Object visibility flags are set by removeobject through the object's flag field.
obj_flags = set()
for mj in glob.glob('data/maps/*/map.json'):
    for o in json.load(open(mj)).get('object_events') or []:
        if o.get('flag', '0') not in ('0', ''):
            obj_flags.add(o['flag'])
flag_defs = {}
for h in glob.glob('include/constants/flags*.h'):
    for m in re.finditer(r'#define\s+(FLAG_\w+)\s+(\S+)', open(h).read()):
        flag_defs[m.group(1)] = m.group(2)
for flag, uses in sorted(flag_tested.items()):
    if flag in flag_set or flag in obj_flags:
        continue
    if flag.startswith(('FLAG_TEMP', 'FLAG_HIDDEN_ITEM', 'FLAG_DAILY', 'FLAG_DEFEATED_', 'FLAG_SYS_', 'FLAG_BADGE', 'FLAG_ITEM_',
                        'FLAG_UNUSED', 'FLAG_HIDE_', 'FLAG_RECEIVED_')) and not flag.startswith(('FLAG_SE_', 'FLAG_SFR_')):
        continue
    if 'TRAINER' in flag:
        continue
    # aliases: #define FLAG_A FLAG_B
    alias = flag_defs.get(flag)
    if alias and (alias in flag_set or alias in obj_flags):
        continue
    report('flag-never-set', uses[0], '%s is tested (%d place(s)) but nothing sets it' % (flag, len(uses)))

for f, L in lines_of.items():
    for i, s in enumerate(L):
        m = re.match(r'(goto_if_eq|call_if_eq|goto_if_ge|call_if_ge)\s+(VAR_SE_\w+|VAR_SFR_\w+)\s*,\s*(0x[0-9a-fA-F]+|\d+)\s*,', s)
        if not m:
            continue
        op, v, val = m.groups(); val = int(val, 0)
        if v in var_dynamic or not var_values.get(v):
            continue
        if op.endswith('eq') and val not in var_values[v] and val != 0:
            report('var-never-value', (f, i), '%s is compared with %d but scripts only store %s' % (v, val, sorted(var_values[v])))
        if op.endswith('ge') and val > max(var_values[v]):
            report('var-never-value', (f, i), '%s >= %d can never be true (highest stored value %d)' % (v, val, max(var_values[v])))

# ---------------------------------------------------------------- rewards lost with a full Bag
# giveitem sets VAR_RESULT to FALSE when nothing fits. A flag or variable that
# marks the reward as given, written before that result is checked, loses it.
for f, L in lines_of.items():
    for i, s in enumerate(L):
        m = re.match(r'giveitem\s+(\w+)', s)
        if not m:
            continue
        for k in range(i + 1, min(i + 6, len(L))):
            t = L[k]
            if 'VAR_RESULT' in t or t.startswith(('goto ', 'end', 'return', 'call ')):
                break
            if re.match(r'(setflag|setvar|addvar)\s', t) and 'FLAG_TEMP' not in t and 'VAR_TEMP' not in t:
                report('reward-lost', (f, i), 'giveitem %s marks the reward as given (%s) before checking that it fit in the Bag' % (m.group(1), t))
                break

show_all = '--all' in sys.argv
shown = [x for x in findings if show_all or is_se(x['file'])]
if '--json' in sys.argv:
    json.dump(shown, open(sys.argv[sys.argv.index('--json') + 1], 'w'), indent=1)
by = defaultdict(int)
for x in shown:
    by[x['kind']] += 1
    print('[%s] %s:%d %s' % (x['kind'], x['file'], x['line'], x['msg']))
print('%d entry scripts walked; findings: %s' % (len(done), dict(by)))
