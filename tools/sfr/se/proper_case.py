#!/usr/bin/env python3
"""Super Emerald: write proper names in dialogue with their usual capitalisation.

SCOTT: Have you met STEVEN in DEWFORD TOWN?  ->  Scott: Have you met Steven in Dewford Town?

Only proper names change: characters (and the label that says who speaks), Pokémon species,
places, regions and named organisations/facilities. Generic game terms (POKéMON, TRAINER, GYM,
BADGE...), moves, items, types, abilities and interface labels keep their style.

Usage: python3 tools/sfr/se/proper_case.py [--dry] [--report FILE]
"""
import json, os, re, sys, collections

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
os.chdir(ROOT)

WORD = r"[A-Z0-9][A-Z0-9é'’\.\-&♀♂]*"

def up(s):
    """Game-style upper case: letters upper, but 'é' stays as in POKéMON."""
    return ''.join(c if c == 'é' else c.upper() for c in s)

ACRONYMS = {'S.S.', 'HQ', 'TV', 'MC', 'PC', 'TM', 'HM', 'DJ', 'CEO', 'UFO', 'PWT', 'PI', 'NPC',
            'II', 'III', 'IV', 'ID', 'OK', 'B1F', 'B2F', 'GTS', 'SS', 'HP', 'PP', 'EXP', 'BP', 'KO', 'NG', 'GBA', 'DS', 'EV', 'EVS', 'IV', 'IVS', 'RPG', 'ATM', 'SOS', 'VS', 'VS.'}
LOWER = {'OF', 'THE', 'AND', 'DE', 'IN', 'ON', 'AT', 'TO'}

def title_word(w, first):
    if w in ACRONYMS or re.fullmatch(r'[0-9]+[A-Z]?F?', w) or w.startswith('{'):
        return w
    if not first and w in LOWER:
        return w.lower()
    if w == "POKéMON":
        return 'Pokémon'
    out = []
    cap = True
    for c in w:
        if c.isalpha() or c == 'é':
            out.append(c.upper() if cap and c != 'é' else (c if c == 'é' else c.lower()))
            cap = False
        else:
            out.append(c)
            if c in '-. &':
                cap = True
            if c in "'’":
                cap = False
    return ''.join(out)

def title(phrase):
    ws = phrase.split(' ')
    return ' '.join(title_word(w, i == 0) for i, w in enumerate(ws))

def read(p):
    return open(p, encoding='utf-8', errors='replace').read()

# ---------------------------------------------------------------- exclusions (not proper names)
EXCLUDE = set()
for f in ['src/data/moves_info.h', 'src/data/items.h', 'src/data/abilities.h']:
    for m in re.finditer(r'\.name\s*=\s*(?:COMPOUND_STRING|ITEM_NAME|_)\("([^"]+)"\)', read(f)):
        EXCLUDE.add(up(m.group(1)))
for t in ['NORMAL', 'FIGHTING', 'FLYING', 'POISON', 'GROUND', 'ROCK', 'BUG', 'GHOST', 'STEEL', 'FIRE',
          'WATER', 'GRASS', 'ELECTRIC', 'PSYCHIC', 'ICE', 'DRAGON', 'DARK', 'FAIRY', 'STELLAR']:
    EXCLUDE.add(t)
GENERIC = set('''POKéMON TRAINER TRAINERS GYM GYMS LEADER LEADERS BADGE BADGES CHAMPION BERRY BERRIES
EGG EGGS CONTEST CONTESTS BAG PC TV OK HP PP TM HM KO BOX COINS BOSS MASTER FANS FAN SAILOR CAPTAIN
PRESIDENT GRUNT GRUNTS ADMIN EXP MONEY ITEMS ITEM SEAL SEALS RIBBON RIBBONS SPEED ATTACK DEFENSE
SINGLE DOUBLE BATTLE BATTLES MULTI POINTS BP YES NO TRAINER'S POKéDEX POKéNAV SECRET BASE
LEVEL TYPE TYPES MOVE MOVES DECORATION RECORD MIX MAIL TOWER DOME PIKE ARENA PALACE FACTORY PYRAMID
NURSE JOY'''.split())

# ---------------------------------------------------------------- dictionary UPPER -> Proper
DICT = {}
def add(key, val, force=False):
    key = key.strip()
    if not key or (not force and (key in EXCLUDE or key in GENERIC)):
        return
    DICT.setdefault(key, val)

# Pokémon species
for d, _, fs in os.walk('src/data/pokemon/species_info'):
    for f in fs:
        for m in re.finditer(r'\.speciesName\s*=\s*_\("([^"]+)"\)', read(os.path.join(d, f))):
            name = m.group(1)
            if name.strip('?-') and name != 'Egg':
                add(up(name), name, force=True)

# Places (region map sections) and their short forms
MAPSEC = json.load(open('src/data/region_map/region_map_sections.json'))
for ms in MAPSEC['map_sections']:
    n = ms.get('name')
    if not n or n in ('UNDERWATER', 'SPECIAL AREA', 'SECRET BASE', 'LIGHTHOUSE'):
        continue
    add(n, title(n), force=True)
    ws = n.split(' ')
    if len(ws) >= 2 and ws[-1] in ('TOWN', 'CITY', 'ISLAND', 'PORT') and ws[0] not in GENERIC:
        add(' '.join(ws[:-1]), title(' '.join(ws[:-1])), force=True)

EXTRA_PLACES = '''HOENN KANTO JOHTO SINNOH SEVII ISLANDS ORRE UNOVA KALOS ALOLA GALAR PALDEA HISUI
SEVII ISLANDS|SEVII ISLES|ORRE REGION|SAFARI ZONE|GAME CORNER|BATTLE FRONTIER|BATTLE TOWER|BATTLE DOME|
BATTLE PALACE|BATTLE PIKE|BATTLE ARENA|BATTLE FACTORY|BATTLE PYRAMID|BATTLE TENT|BATTLE TENTS|
BATTLE GROUND|BATTLEGROUND|BATTLE ZONE|BATTLE PARK|FIGHT AREA|TRAINER HILL|TRAINER TOWER|TRICK HOUSE|
WEATHER INSTITUTE|SPACE CENTER|MOSSDEEP SPACE CENTER|CYCLING ROAD|MAGNET TRAIN|RADIO TOWER|
GOLDENROD RADIO TOWER|POKéMON LEAGUE|POKéMON FAN CLUB|POKéMON TOWER|POKéMON MANSION|DEVON CORPORATION|
DEVON CORP.|DEVON|SILPH CO.|SILPH|S.S. TIDAL|S.S. ANNE|S.S. AQUA|ABANDONED SHIP|MIRAGE ISLAND|
SOUTHERN ISLAND|FARAWAY ISLAND|NAVEL ROCK|BIRTH ISLAND|SKY PILLAR|CAVE OF ORIGIN|SEAFLOOR CAVERN|
ELITE FOUR|SEVEN ISLAND|GREAT MARSH|AMITY SQUARE|GLOBAL TERMINAL|UNION ROOM|CONTEST HALL|
POKéTCH COMPANY|JUBILIFE TV|LILYCOVE MUSEUM|OCEANIC MUSEUM|NEW MAUVILLE|MAUVILLE GAME CORNER|
TEAM AQUA|TEAM MAGMA|TEAM ROCKET|TEAM GALACTIC|TEAM PLASMA|TEAM FLARE|TEAM SKULL|TEAM YELL|
AQUA|MAGMA|ROCKET|GALACTIC|PWT|POKéMON WORLD TOURNAMENT|WORLD TOURNAMENT|BATTLE RESORT|PAL PARK|
SINJOH RUINS|MT. SILVER|MT. MOON|MT. PYRE|MT. CHIMNEY|MT. CORONET|MT. EMBER|MT. MORTAR|
DEPT. STORE|DEPARTMENT STORE|LILYCOVE DEPT. STORE|CELADON DEPT. STORE|GOLDENROD DEPT. STORE|
VEILSTONE DEPT. STORE|SAFFRON DOJO|FIGHTING DOJO|KARATE DOJO|POKéMON DAY CARE|DAY CARE|
SEAFOAM|CINNABAR|INDIGO|BIRTH|NAVEL'''
for p in re.split(r'[|\n]', EXTRA_PLACES):
    p = p.strip()
    if not p:
        continue
    if ' ' not in p and '\n' not in p and p == p.upper() and p in ('HOENN', 'KANTO', 'JOHTO', 'SINNOH'):
        pass
    for q in (p.split() if p in ('HOENN KANTO JOHTO SINNOH SEVII ISLANDS ORRE UNOVA KALOS ALOLA GALAR PALDEA HISUI',) else [p]):
        add(q, title(q), force=True)
for r in 'HOENN KANTO JOHTO SINNOH ORRE UNOVA KALOS ALOLA GALAR PALDEA HISUI SEVII'.split():
    add(r, title(r), force=True)
for k, v in {'VERITY': 'Verity', 'ACUITY': 'Acuity', 'VALOR': 'Valor', 'ALPH': 'Alph', 'SEAGALLOP': 'Seagallop',
             'KIMONO GIRLS': 'Kimono Girls', 'HALL OF FAME': 'Hall of Fame', 'TRICK MASTER': 'Trick Master',
             'BLEND MASTER': 'Blend Master', 'SUNYSHORE': 'Sunyshore', 'SUNNYSHORE': 'Sunyshore', 'EVERGRANDE': 'Ever Grande',
             'PROF.OAK': 'Prof. Oak', 'PROF.ELM': 'Prof. Elm', 'MR.POKéMON': 'Mr. Pokémon', 'MT.MORTAR': 'Mt. Mortar',
             'S.S.AQUA': 'S.S. Aqua', 'MR.PSYCHIC': 'Mr. Psychic', 'WINSTRATES': 'Winstrates',
             'OLIVINE LIGHTHOUSE': 'Olivine Lighthouse', 'GLITTER LIGHTHOUSE': 'Glitter Lighthouse'}.items():
    add(k, v, force=True)
# 'AQUA', 'MAGMA', 'ROCKET' alone are only names of the teams in dialogue
DICT['DAY CARE'] = 'Day Care'

# Characters: trainer names, speakers and a few people who never battle
PEOPLE_EXTRA = '''MOM DAD RYDEL GABBY TY SCOTT STEVEN WALLY MAY BRENDAN BIRCH COZMO LANETTE BILL CELIO
MR. BRINEY BRINEY PEEKO CAPT. STERN STERN MR. STONE PROF. BIRCH PROF. OAK PROF. ELM PROF. ROWAN
PROF. COZMO OAK ELM ROWAN LOOKER BEBE DAISY MR. FUJI FUJI KURT BUENA LANCE MR. POKéMON MR. BRINEY'S
NURSE JOY OFFICER JENNY JENNY DEXTER WATTSON ARCHIE MAXIE TABITHA SHELLY MATT COURTNEY ROXANNE BRAWLY
FLANNERY NORMAN WINONA TATE LIZA JUAN WALLACE SIDNEY PHOEBE GLACIA DRAKE ANABEL TUCKER SPENSER GRETA
NOLAND LUCY BRANDON GIOVANNI BROCK MISTY LT. SURGE SURGE ERIKA KOGA JANINE SABRINA BLAINE BLUE RED
GREEN LORELEI BRUNO AGATHA FALKNER BUGSY WHITNEY MORTY CHUCK JASMINE PRYCE CLAIR WILL KAREN SILVER
GOLD ORO LYRA ETHAN KRIS ARCHER ARIANA PROTON PETREL ROARK GARDENIA MAYLENE CRASHER WAKE WAKE FANTINA
BYRON CANDICE VOLKNER AARON BERTHA FLINT LUCIAN CYNTHIA CYRUS MARS JUPITER SATURN CHARON BARRY DAWN
LUCAS PALMER THORTON DAHLIA ARGENTA DARACH CASPIAN RILEY CHERYL MARLEY BUCK MIRA IRIS LEON HAU
MR. BACKLOT BACKLOT SEBASTIAN JULIA CAPTAIN STERN
AMANDA AMBER AMPHY AMY ANNA ANNE ANN BAOBA EVE FRIEDA GIA HIRO IVY JAK JAN JANNE JEN JES JODI JON JONN
KAMON KAY KAZ KENE KIA KIKO KIRA KIRI LEA LEX LIV LOSTELLE MEG MIA MICHI MIMI MONICA MOOMOO NORIE NYA OMI
PIPPI REY SAI SANTOS SARA SEDA SPEARY SUZI TAMIA TEALA TORU TOSH TUSCANY TYRA WALDA WANDA WINSTRATE
WINSTRATES ZIGG MARIO MECHADOLL TECTONIX PEKACHU CHARINE ROAK MOMO'''
PEOPLE = set()
for p in re.split(r'\s(?=(?:[A-Z]))', ' ' + PEOPLE_EXTRA.replace('\n', ' ')):
    pass
# multi-word people in the list are written with a single space; split carefully
toks = PEOPLE_EXTRA.replace('\n', ' ').split(' ')
i = 0
while i < len(toks):
    t = toks[i]
    if t in ('MR.', 'PROF.', 'CAPT.', 'LT.', 'NURSE', 'OFFICER', 'CRASHER', 'CAPTAIN') and i + 1 < len(toks):
        PEOPLE.add(t + ' ' + toks[i + 1]); i += 2; continue
    if t:
        PEOPLE.add(t)
    i += 1
for d, _, fs in os.walk('src/data'):
    for f in fs:
        if f.endswith('.party'):
            for m in re.finditer(r'^Name:\s*(.+?)\s*$', read(os.path.join(d, f)), re.M):
                n = m.group(1)
                if n and n == n.upper() and re.fullmatch(r"[A-Z][A-Zé'\.\- &]*", n):
                    PEOPLE.add(n)
for p in PEOPLE:
    if p in EXCLUDE or p in GENERIC:
        continue
    add(p, title(p))
DICT['MR. MIME'] = 'Mr. Mime'
DICT['MIME JR.'] = 'Mime Jr.'
DICT['HO-OH'] = 'Ho-Oh'
DICT['PORYGON-Z'] = 'Porygon-Z'
DICT['PORYGON2'] = 'Porygon2'
DICT["FARFETCH'D"] = "Farfetch'd"
DICT["SIRFETCH'D"] = "Sirfetch'd"

# names that are also ordinary words: only when no other capitalised word follows (RED TENT, WILL GO)
AMBIG = {'RED', 'BLUE', 'GREEN', 'GOLD', 'SILVER', 'CRYSTAL', 'YELLOW', 'BLACK', 'WHITE', 'PEARL', 'RUBY',
         'SAPPHIRE', 'EMERALD', 'WILL', 'JOY', 'MAX', 'SUNNY', 'DAWN', 'BUCK', 'WAKE', 'MARS', 'IRIS', 'IVY',
         'AMBER', 'KAY', 'EVE', 'JUNE', 'GIA'}
# words that belong to the name of a place after a town or person name (CELADON MANSION, CERULEAN CAPE)
PLACE_TAIL = {'MANSION', 'CAPE', 'HARBOR', 'CAFE', 'MUSEUM', 'SHIPYARD', 'CYCLES', 'CONDOMINIUMS', 'MARKET',
              'HOTEL', 'GATE', 'MINE', 'LIGHTHOUSE', 'CITY', 'TOWN', 'HEAD', 'OFFICE', 'WOODS', 'FOREST', 'CAVE',
              'GARDEN', 'GARDENS', 'BEACH', 'PARK', 'SQUARE', 'PLAZA', 'CONDOS', 'TV', 'COMPANY', 'CORP.',
              'CORPORATION', 'DOJO', 'STUDIO', 'DRUGSTORE', 'PIER', 'DOCK', 'BRIDGE', 'PATH', 'SPRING'}
for k in ('DEVON GOODS', 'DEVON SCOPE', 'DEVON PARTS', 'SILPH SCOPE', 'CANALAVE TICKET', 'RED TENT', 'BLUE TENT',
          'ROTOM CATALOG', 'GOLD CARD', 'SILVER CARD', 'GOLD SHIELD', 'SILVER SHIELD', 'BRAVO TRAINER'):
    GENERIC.add(k)
DICT['SUNYSHORE CITY'] = 'Sunyshore City'  # official English spelling: one N
DICT['SUNNYSHORE CITY'] = 'Sunyshore City'

# titles before a known name (PROF. ROWAN, MR. STONE...)
TITLES = {'PROF.': 'Prof.', 'MR.': 'Mr.', 'MRS.': 'Mrs.', 'MS.': 'Ms.', 'DR.': 'Dr.', 'CAPT.': 'Capt.',
          'LT.': 'Lt.', 'OLD': 'Old', 'NURSE': 'Nurse', 'OFFICER': 'Officer', 'UNCLE': 'Uncle',
          'GRANNY': 'Granny', 'AUNT': 'Aunt', 'GRAMPS': 'Gramps'}

# speaker labels that are interface/signs, not people
NOT_SPEAKERS = re.compile(r"^(B\d+F|\d+F|LIFT \d+|VOLUME \d+|YOUR PC STATUS|WEST|EAST|NORTH|SOUTH|ROOFTOP( SQUARE)?|"
                          r"POKé BALLS|ERROR \d+|NOTE|P\.S\.|PS|HINT|TIP|WARNING|CAUTION|NOTICE|ATTENTION|"
                          r"TRAINER TIPS|ADVICE|RULES?|INFO|IMPORTANT|FLOOR \d+|DIRECTORY|CLOSED|OPEN|BEWARE)$")

# ---------------------------------------------------------------- conversion
MAXW = 5
SEP = r"(?: |\\n|\\l|\\p)"
RUN = re.compile(r"(?<![A-Za-z0-9é{])(" + WORD + r"(?:" + SEP + WORD + r")*)(?![a-z0-9é}])")

def lookup(words):
    """words: list of raw words. Return replacement list or None for the whole span."""
    key = ' '.join(words)
    suffix = ''
    for suf in ("'S", "'", '.'):
        if key.endswith(suf) and key not in DICT and key[:-len(suf)] in DICT:
            base = key[:-len(suf)]
            return DICT[base] + ("'s" if suf == "'S" else suf)
    return DICT.get(key)

def convert_run(run, counter):
    parts = re.split(r"( |\\n|\\l|\\p)", run)
    words = parts[0::2]
    seps = parts[1::2]
    out = list(words)
    i = 0
    while i < len(words):
        done = False
        # an item, move, ability or generic term that starts here wins (RED SHARD, DEVON GOODS)
        skip = 0
        for n in range(min(MAXW, len(words) - i), 1, -1):
            k = ' '.join(words[i:i + n]).rstrip('.!?,')
            if k in EXCLUDE or k in GENERIC:
                skip = n
                break
        if skip:
            i += skip
            continue
        for n in range(min(MAXW, len(words) - i), 0, -1):
            span = words[i:i + n]
            rep = lookup(span)
            if rep is None and n >= 2 and span[0] in TITLES:
                rest = lookup(span[1:])
                if rest is not None:
                    rep = TITLES[span[0]] + ' ' + rest
            if rep is not None and n == 1 and words[i].rstrip(".!?,") in AMBIG and i + 1 < len(words):
                rep = None
            if rep is not None:
                reps = rep.split(' ')
                # extend with place nouns that are part of the name
                while i + n < len(words) and words[i + n] in PLACE_TAIL and span[-1] not in ('POKéMON',):
                    if (' '.join(words[i:i + n + 1]) in GENERIC):
                        break
                    reps.append(title_word(words[i + n], False))
                    span = words[i:i + n + 1]
                    n += 1
                    rep = ' '.join(reps)
                if len(reps) > n:
                    reps = reps[:n - 1] + [' '.join(reps[n - 1:])]
                if len(reps) < n:
                    break
                for k in range(n):
                    if out[i + k] != reps[k]:
                        counter[' '.join(span)] += 1
                    out[i + k] = reps[k]
                i += n
                done = True
                break
        if not done:
            i += 1
    res = []
    for k, w in enumerate(out):
        res.append(w)
        if k < len(seps):
            res.append(seps[k])
    return ''.join(res)

SPEAKER = re.compile(r'((?:^|\\p|\\n|\\l))([A-Z][A-Z0-9é\.\'&\- ]{0,28}?[A-Z\.])(:)(?= |\\n|\\l|\\p|$)')

def convert_speaker(m, counter):
    label = m.group(2)
    if NOT_SPEAKERS.match(label) or re.search(r'\d', label):
        return m.group(0)
    new = DICT.get(label)
    if new is None:
        ws = label.split(' ')
        new = ' '.join(TITLES.get(w) or title_word(w, j == 0) for j, w in enumerate(ws))
    if new != label:
        counter['speaker:' + label] += 1
    return m.group(1) + new + m.group(3)

def convert_text(t, counter):
    # keep {PLACEHOLDERS} untouched by splitting them out
    pieces = re.split(r'(\{[^}]*\})', t)
    for k in range(0, len(pieces), 2):
        s = pieces[k]
        s = SPEAKER.sub(lambda m: convert_speaker(m, counter), s)
        s = RUN.sub(lambda m: convert_run(m.group(1), counter), s)
        pieces[k] = s
    return ''.join(pieces)

STR_INC = re.compile(r'(\.string\s+")((?:[^"\\]|\\.)*)(")')

def process_inc(path, counter):
    s = read(path)
    # Speaker labels can only be seen on the first .string of a text: join per label first
    new = STR_INC.sub(lambda m: m.group(1) + convert_text(m.group(2), counter) + m.group(3), s)
    return new


# ---------------------------------------------------------------- C sources and generated names
C_FILES = """src/data/contest_opponents.h src/trainer_tower_sets.c src/data/battle_frontier/se_pwt.h
src/data/battle_frontier/trainer_hill.h src/data/battle_frontier/battle_frontier_trainers.h
src/data/battle_frontier/battle_tent.h src/data/battle_frontier/apprentice.h
src/strings.c src/battle_message.c src/battle_controller_oak_old_man.c src/field_specials.c src/match_call.c
src/data/text/match_call_messages.h src/data/trade.h src/trader.c src/data/text/ribbon_descriptions.h
src/data/text/gift_ribbon_descriptions.h src/trainer_fan_club.c src/field_screen_effect.c
src/data/speaker_names.h src/data/script_menu.h""".split()
C_STR = re.compile(r'((?:\b_|COMPOUND_STRING)\(")((?:[^"\\]|\\.)*)("\))')
CLASS_FIX = {'POKéFAN': 'PokéFan', 'POKéMANIAC': 'PokéManiac', 'POKé KID': 'Poké Kid', 'COOLTRAINER': 'CoolTrainer',
             'SR. AND JR.': 'Sr. and Jr.', 'P.I.': 'P.I.', 'BELLE & PA': 'Belle & Pa', 'SIS AND BRO': 'Sis and Bro'}

SPELLING_FIX = {'Sunnyshore': 'Sunyshore'}

def full_title(t):
    """Title-case a whole name (trainer names, classes, map sections, landmarks)."""
    if up(t) in DICT and ' ' in t:
        return DICT[up(t)]
    if t in CLASS_FIX:
        return CLASS_FIX[t]
    if not re.search(r'[A-Z]{2}', re.sub(r'\{[^}]*\}', '', t)):
        return t
    t = title(t)
    for a, b in SPELLING_FIX.items():
        t = t.replace(a, b)
    return t

def process_c(path, counter):
    s = read(path)
    def f(m):
        t = m.group(2)
        if path.endswith('field_specials.c') and 'CLEAR_TO' in t:
            return m.group(0)  # decoration names (DOLL, CUSHION) are items
        return m.group(1) + convert_text(t, counter) + m.group(3)
    return C_STR.sub(f, s)

def process_landmarks(path, counter):
    return C_STR.sub(lambda m: m.group(1) + full_title(m.group(2)) + m.group(3), read(path))

def process_classes(path, counter):
    pat = re.compile(r'(\[TRAINER_CLASS_[A-Z0-9_]+\] = \{ _\(")([^"]*)("\))')
    return pat.sub(lambda m: m.group(1) + full_title(m.group(2)) + m.group(3), read(path))

def process_party(path, counter):
    return re.sub(r'(?m)^(Name: )(.+)$', lambda m: m.group(1) + full_title(m.group(2)), read(path))

def process_mapsec(path, counter):
    return re.sub(r'("name": ")([^"]*)(")', lambda m: m.group(1) + full_title(m.group(2)) + m.group(3), read(path))

def process_matchcall_names(path, counter):
    pat = re.compile(r'(\.name = COMPOUND_STRING\(")([^"]*)("\))')
    return pat.sub(lambda m: m.group(1) + full_title(m.group(2)) + m.group(3), read(path))

def c_jobs():
    jobs = [(p, process_c) for p in C_FILES]
    jobs.append(('src/landmark.c', process_landmarks))
    jobs.append(('src/battle_main.c', process_classes))
    jobs.append(('src/pokenav_match_call_data.c', process_matchcall_names))
    jobs.append(('src/data/region_map/region_map_sections.json', process_mapsec))
    for f in sorted(os.listdir('src/data')):
        if f.endswith('.party') and not f.startswith('debug'):
            jobs.append((os.path.join('src/data', f), process_party))
    return jobs

def main():
    dry = '--dry' in sys.argv
    counter = collections.Counter()
    changed = []
    targets = []
    for d, _, fs in os.walk('data'):
        for f in fs:
            if f.endswith('.inc'):
                targets.append(os.path.join(d, f))
    jobs = [(p, process_inc) for p in sorted(targets)] + c_jobs()
    for p, fn in jobs:
        s = read(p)
        n = fn(p, counter)
        if n != s:
            changed.append(p)
            if not dry:
                open(p, 'w', encoding='utf-8').write(n)
    print('files changed:', len(changed))
    print('replacements:', sum(counter.values()))
    for k, v in counter.most_common(60):
        print(v, k)
    if '--report' in sys.argv:
        open(sys.argv[sys.argv.index('--report') + 1], 'w').write(
            '\n'.join('%d\t%s' % (v, k) for k, v in counter.most_common()) + '\n' + '\n'.join(changed))

if __name__ == '__main__':
    main()
