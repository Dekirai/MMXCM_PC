"""Renews src/platform/gx/gx_shader_states.inc, the shader set-ups that are prepared ahead of time.

py scripts/shader_states.py [--fresh] LOG_OR_FOLDER...

The logs come from runs with --shader-log FILE (docs/DEVELOPING.md): a line for every set-up a run drew
with, its row of digits first. The set-ups of the list stay (--fresh: the list starts anew), new ones are
added, those of the most runs first. Fog, the alpha test and scrolling textures are switched by area and
material on their own, so every set-up is also listed with each fog type and alpha test seen in any of
them, and with its texture still and scrolling.
"""
import collections
import pathlib
import re
import sys

LIST = pathlib.Path(__file__).resolve().parent.parent / "src/platform/gx/gx_shader_states.inc"
HEAD = """// The shader set-ups the game draws with (gx_shaderwarm.cpp): which inputs the combiner stages of the
// graphics chip take and how they are combined, as the rows of digits of config_text (gx_shader.cpp).
// Made by scripts/shader_states.py from recorded runs: do not edit.
"""
MORE = "// ... the same with another fog or alpha test, or with the texture scrolling or still\n"
# config_text's last seven digits: alpha test (comparison, operation, comparison), fog, point sprites (2 + 1)
ALPHA, FOG, POINTS = slice(-7, -4), slice(-4, -3), slice(-3, None)
ROW = re.compile(r"[0-9A-F]{40,}$")
# the first texture coordinate (type, source, matrix): the model's own, still and scrolling (set_texel_offset)
STILL, SCROLLING = "1043C", "10421"


def with_scrolling(row):
    at = 1 + 14 * int(row[0], 16) + 1  # (behind the lighting channels, 14 digits each, and the coordinates' number)
    first = row[at:at + 5]
    if row[at - 1] == "0" or first not in (STILL, SCROLLING):
        return [row]
    return [row, row[:at] + (SCROLLING if first == STILL else STILL) + row[at + 5:]]


def main():
    args = sys.argv[1:]
    fresh = "--fresh" in args
    paths = [pathlib.Path(a) for a in args if a != "--fresh"]
    if not paths:
        sys.exit(__doc__)
    listed = LIST.read_text().split(MORE[:6])[0] if LIST.exists() and not fresh else ""
    old = re.findall(r'^"([0-9A-F]+)",$', listed, re.M)
    runs = collections.Counter()
    logs = [f for p in paths for f in (sorted(p.rglob("*.txt")) if p.is_dir() else [p])]
    for f in logs:
        words = (line.split()[0] for line in f.read_text(errors="replace").splitlines() if line.strip())
        runs.update({w for w in words if ROW.match(w)})
    drawn = [r for r, _ in sorted(runs.items(), key=lambda e: (-e[1], e[0]))]
    drawn += [r for r in old if r not in runs]
    tests = sorted({(r[ALPHA], r[FOG]) for r in drawn})
    seen = set(drawn)
    more = []
    siblings = [with_scrolling(r) for r in drawn]
    for same in ([s[0] for s in siblings], [s[1] for s in siblings if len(s) > 1]):
        for r in same:
            for alpha, fog in tests:
                sibling = r[:-7] + alpha + fog + r[POINTS]
                if sibling not in seen:
                    seen.add(sibling)
                    more.append(sibling)
    text = HEAD + "".join(f'"{r}",\n' for r in drawn)
    text += MORE + "".join(f'"{r}",\n' for r in more)
    LIST.write_text(text, newline="\n")
    print(f"{len(logs)} logs: {len(drawn)} set-ups drawn with ({len(set(drawn) - set(old))} new), {len(more)} more "
          f"with another fog, alpha test or scrolling")


main()
