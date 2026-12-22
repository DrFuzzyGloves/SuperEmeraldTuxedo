#!/usr/bin/env python3
"""Build classic family headers and a sparse rebalanced species table.

The ported gen_*_families.h files keep the Tuxedo rebalanced fields.
SpeciesInfo stays the classic size, so the compiler reads stripped copies.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / "src/data/pokemon/species_info"
OUT = ROOT / "build/generated"
HEADER_OUT = OUT / "rebalanced_build"

FIELD_RE = re.compile(r"^\s*\.(rebalanced\w+)\b")
CLASSIC_FIELDS = [
    "baseHP", "baseAttack", "baseDefense", "baseSpeed", "baseSpAttack", "baseSpDefense",
    "types", "abilities", "evolutions",
]
REBAL_FIELDS = [
    "rebalancedHP", "rebalancedAttack", "rebalancedDefense", "rebalancedSpeed",
    "rebalancedSpAttack", "rebalancedSpDefense", "rebalancedTypes", "rebalancedAbilities",
    "rebalancedEvolutions",
]
PAIRS = list(zip(CLASSIC_FIELDS, REBAL_FIELDS))


def code_part(line):
    in_string = False
    i = 0
    while i < len(line):
        ch = line[i]
        if ch == '"' and (i == 0 or line[i - 1] != "\\"):
            in_string = not in_string
        elif not in_string and ch == "/" and i + 1 < len(line) and line[i + 1] == "/":
            return line[:i]
        i += 1
    return line


def statement_end(lines, start, limit):
    i = start
    depth = 0
    pp = 0
    saw_end = False
    while i < limit:
        raw = lines[i]
        stripped_raw = raw.strip()
        if stripped_raw.startswith("#if"):
            pp += 1
        elif stripped_raw.startswith("#endif") and pp > 0:
            pp -= 1
        line = code_part(raw)
        depth += line.count("(") + line.count("{") - line.count(")") - line.count("}")
        stripped = line.rstrip()
        continued = stripped.endswith("\\")
        body = stripped[:-1].rstrip() if continued else stripped
        if depth <= 0 and (body.endswith(",") or body.endswith("}") or body.endswith(")")):
            saw_end = True
        if saw_end and pp == 0 and depth <= 0:
            return i
        i += 1
    return limit - 1


def strip_rebalanced(lines):
    out = []
    i = 0
    while i < len(lines):
        if FIELD_RE.match(lines[i]):
            i = statement_end(lines, i, len(lines)) + 1
            continue
        out.append(lines[i])
        i += 1
    # Repair macro continuation after a removed last field.
    fixed = []
    for i, line in enumerate(out):
        if line.rstrip().endswith("\\"):
            nxt = out[i + 1] if i + 1 < len(out) else ""
            if nxt.strip() == "" or nxt.lstrip().startswith("[") or nxt.startswith("#"):
                line = line.rstrip()[:-1].rstrip()
                if line.endswith(","):
                    line = line[:-1].rstrip()
        elif (
            i + 1 < len(out)
            and out[i + 1].rstrip().endswith("\\")
            and line.startswith(" ")
            and not line.rstrip().endswith("\\")
            and not line.rstrip().endswith(",")
            and line.strip().startswith(".")
        ):
            line = line.rstrip() + ", \\"
        fixed.append(line)
    return fixed


def norm(text):
    text = re.sub(r"//.*", "", text)
    text = text.replace("\\", "")
    text = re.sub(r"\s+", "", text)
    text = text.replace(".rebalancedEvolutions", "").replace(".evolutions", "")
    for classic, rebal in PAIRS:
        text = text.replace("." + rebal, "").replace("." + classic, "")
    return text.strip(",")


def field_statements(lines, field):
    found = []
    i = 0
    pat = re.compile(r"^\s*\." + re.escape(field) + r"\b")
    while i < len(lines):
        if pat.match(lines[i]):
            end = statement_end(lines, i, len(lines))
            found.append(lines[i:end + 1])
            i = end + 1
        else:
            i += 1
    return found


def field_value(stmt_lines):
    text = " ".join(code_part(line).strip().rstrip("\\").strip() for line in stmt_lines)
    text = re.sub(r"^\.[A-Za-z0-9_]+\s*=\s*", "", text)
    return text.rstrip(",").strip()


def parse_macros(lines):
    macros = {}
    i = 0
    while i < len(lines):
        m = re.match(r"^#define\s+([A-Za-z0-9_]+)\(([^)]*)\)\s*\\?\s*$", lines[i])
        if m and lines[i].rstrip().endswith("\\"):
            name = m.group(1)
            params = [p.strip() for p in m.group(2).split(",") if p.strip()]
            body = []
            i += 1
            while i < len(lines):
                body.append(lines[i])
                if not lines[i].rstrip().endswith("\\"):
                    break
                i += 1
            macros[name] = (params, body)
        i += 1
    return macros


def substitute(lines, params, args):
    out = []
    for line in lines:
        text = line
        for param, arg in zip(params, args):
            text = re.sub(r"\b" + re.escape(param) + r"\b", arg, text)
        text = text.replace(" ##", "").replace("## ", "").replace("##", "")
        out.append(text)
    return out


def split_args(arg_text):
    args = []
    cur = []
    depth = 0
    for ch in arg_text:
        if ch in "({[":
            depth += 1
        elif ch in ")}]":
            depth -= 1
        if ch == "," and depth == 0:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    if cur:
        args.append("".join(cur).strip())
    return args


def expand_body(lines, macros):
    out = []
    for line in lines:
        m = re.match(r"^\s*([A-Z][A-Z0-9_]+)\((.*)\)\s*,?\s*\\?\s*$", line)
        if m and m.group(1) in macros:
            params, body = macros[m.group(1)]
            args = split_args(m.group(2))
            out.extend(substitute(body, params, args))
        else:
            out.append(line)
    return out


def species_regions(lines):
    starts = []
    for i, line in enumerate(lines):
        m = re.match(r"^\s*\[(SPECIES_[A-Z0-9_]+)\]\s*=\s*(.*)$", line)
        if m:
            starts.append((i, m.group(1), m.group(2)))
    regions = []
    for n, (i, name, rest) in enumerate(starts):
        end = starts[n + 1][0] if n + 1 < len(starts) else len(lines)
        regions.append((name, rest, lines[i:end]))
    return regions


def values_differ(classic_stmts, rebal_stmts):
    if not rebal_stmts:
        return False
    if len(classic_stmts) != len(rebal_stmts):
        return True
    for a, b in zip(classic_stmts, rebal_stmts):
        if norm("\n".join(a)) != norm("\n".join(b)):
            return True
    return False


def emit_table(all_lines_by_gen):
    entries = []
    evo_defs = []
    for gen, lines in all_lines_by_gen:
        macros = parse_macros(lines)
        for species, rest, region in species_regions(lines):
            body = expand_body(region, macros)
            # Macro invocation on the species line itself.
            invoke = re.match(r"^([A-Z][A-Z0-9_]+)\((.*)\)\s*,?\s*$", rest.strip())
            if invoke and invoke.group(1) in macros:
                params, macro_body = macros[invoke.group(1)]
                body = substitute(macro_body, params, split_args(invoke.group(2)))
            differ = False
            extracted = {}
            for classic, rebal in PAIRS:
                c_stmts = field_statements(body, classic)
                r_stmts = field_statements(body, rebal)
                if values_differ(c_stmts, r_stmts):
                    differ = True
                extracted[rebal] = r_stmts
                extracted[classic] = c_stmts
            if not differ:
                continue
            # Prefer rebalanced statements; fall back to classic if a field was omitted.
            def pick(rebal, classic):
                stmts = extracted[rebal] or extracted[classic]
                return stmts[0] if stmts else None

            hp = pick("rebalancedHP", "baseHP")
            atk = pick("rebalancedAttack", "baseAttack")
            df = pick("rebalancedDefense", "baseDefense")
            spe = pick("rebalancedSpeed", "baseSpeed")
            spa = pick("rebalancedSpAttack", "baseSpAttack")
            spd = pick("rebalancedSpDefense", "baseSpDefense")
            types = pick("rebalancedTypes", "types")
            abil = pick("rebalancedAbilities", "abilities")
            evo = extracted["rebalancedEvolutions"]
            evo_differs = values_differ(extracted["evolutions"], evo)
            if not all([hp, atk, df, spe, spa, spd, types, abil]):
                raise SystemExit(f"{species}: missing rebalanced fields")
            evo_name = "NULL"
            if evo_differs and evo:
                evo_name = f"sRebalancedEvo_{species}"
                evo_defs.append((evo_name, evo[0]))
            entries.append({
                "species": species,
                "hp": field_value(hp),
                "atk": field_value(atk),
                "def": field_value(df),
                "spe": field_value(spe),
                "spa": field_value(spa),
                "spd": field_value(spd),
                "types": field_value(types),
                "abil": field_value(abil),
                "evo": evo_name,
            })
    return entries, evo_defs


def write_outputs():
    HEADER_OUT.mkdir(parents=True, exist_ok=True)
    all_lines = []
    for gen in range(1, 10):
        src = SRC / f"gen_{gen}_families.h"
        lines = src.read_text(encoding="utf-8").splitlines()
        all_lines.append((gen, lines))
        stripped = strip_rebalanced(lines)
        (HEADER_OUT / f"gen_{gen}_families.h").write_text("\n".join(stripped) + "\n", encoding="utf-8")

    entries, evo_defs = emit_table(all_lines)
    out = []
    out.append("#ifndef GUARD_REBALANCED_SPECIES_H")
    out.append("#define GUARD_REBALANCED_SPECIES_H")
    out.append("")
    out.append("struct RebalancedSpeciesInfo")
    out.append("{")
    out.append("    u16 species;")
    out.append("    u8 baseHP;")
    out.append("    u8 baseAttack;")
    out.append("    u8 baseDefense;")
    out.append("    u8 baseSpeed;")
    out.append("    u8 baseSpAttack;")
    out.append("    u8 baseSpDefense;")
    out.append("    u8 types[2];")
    out.append("    enum Ability abilities[NUM_ABILITY_SLOTS];")
    out.append("    const struct Evolution *evolutions; // kept for the generated table")
    out.append("};")
    out.append("")
    for name, raw_lines in evo_defs:
        out.append(f"static const struct Evolution *const {name} =")
        first = True
        for line in raw_lines:
            text = code_part(line).rstrip()
            if first:
                text = re.sub(r"\.rebalancedEvolutions\s*=\s*", "", text)
                first = False
            if text.endswith("\\"):
                text = text[:-1].rstrip()
            out.append(text)
        # The family field ends with a comma. The pointer initializer needs a semicolon.
        last = out[-1].rstrip()
        if last.endswith(","):
            last = last[:-1].rstrip()
        if not last.endswith(";"):
            last = last + ";"
        out[-1] = last
        out.append("")
    out.append("static const struct RebalancedSpeciesInfo sRebalancedSpeciesInfo[] =")
    out.append("{")
    for e in entries:
        types = e["types"]
        out.append("    {")
        out.append(f"        .species = {e['species']},")
        out.append(f"        .baseHP = {e['hp']},")
        out.append(f"        .baseAttack = {e['atk']},")
        out.append(f"        .baseDefense = {e['def']},")
        out.append(f"        .baseSpeed = {e['spe']},")
        out.append(f"        .baseSpAttack = {e['spa']},")
        out.append(f"        .baseSpDefense = {e['spd']},")
        out.append(f"        .types = {types},")
        out.append(f"        .abilities = {e['abil']},")
        out.append(f"        .evolutions = {e['evo']},")
        out.append("    },")
    out.append("};")
    out.append("")
    # Direct species lookup. GetSpeciesPreEvolution asks for every species, and a
    # linear scan of this table on each of those calls stalls a wild spawn.
    # 0 means the species is absent. Other values are the table index plus 1.
    out.append("static const u16 sRebalancedSpeciesIndex[NUM_SPECIES] =")
    out.append("{")
    for i, e in enumerate(entries):
        out.append(f"    [{e['species']}] = {i + 1},")
    out.append("};")
    out.append("")
    out.append("#endif")
    (OUT / "rebalanced_species.h").write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"rebalanced entries {len(entries)} evolution tables {len(evo_defs)}")


if __name__ == "__main__":
    write_outputs()
