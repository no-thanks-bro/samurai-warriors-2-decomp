#!/usr/bin/env python3
"""Update the progress display of README.md: the row of blocks and the sentence under it.

    tools/progress_svg.py "<progress line>"

The progress line is what `ninja progress` / tools/verify.sh print:

    progress: 22.338% of game code in matching C (494,816 / 2,215,120 bytes; 1489 / 4974 functions)

Writes
  - docs/progress-dark.svg and docs/progress-light.svg (README.md picks one by the
    reader's colour scheme): 50 blocks and nothing else - no frame, no text, transparent
    background - so that the image stretches to the width of the README's text. One
    block = 2 % of the game's code bytes; the block in progress is drawn half-lit;
  - the sentence between the `progress:begin` / `progress:end` markers of README.md.

The output depends only on the numbers, so running it twice changes nothing.
tools/commit_batch.sh runs it with every real-build commit; do not edit the two images
or that sentence by hand.
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
THEMES = {
    "dark": dict(track="#21262d", fill="#3fb950"),
    "light": dict(track="#e1e6eb", fill="#1a7f37"),
}
W, H, BLOCKS, GAP, RX = 1000, 18, 50, 4, 3
BEGIN, END = "<!-- progress:begin -->", "<!-- progress:end -->"


def parse(line):
    m = re.search(r"\(\s*([\d,]+)\s*/\s*([\d,]+)\s*bytes;\s*([\d,]+)\s*/\s*([\d,]+)\s*functions\s*\)", line)
    if not m:
        sys.exit("progress_svg.py: cannot read the progress line: %r" % line)
    return [int(g.replace(",", "")) for g in m.groups()]


def draw(t, frac):
    step = 100.0 / BLOCKS
    full = int(frac * 100 // step)
    part = (frac * 100 - full * step) / step
    bw = (W - (BLOCKS - 1) * GAP) / BLOCKS
    out = ['<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" role="img" '
           'aria-label="%.2f%% of the game code is matching C">' % (W, H, W, H, frac * 100)]
    for i in range(BLOCKS):
        x = i * (bw + GAP)
        if i < full:
            fill, extra = t["fill"], ""
        elif i == full and part > 0:
            out.append('<rect x="%.2f" y="0" width="%.2f" height="%d" rx="%d" fill="%s"/>' % (x, bw, H, RX, t["track"]))
            fill, extra = t["fill"], ' opacity="%.2f"' % (0.25 + 0.6 * part)
        else:
            fill, extra = t["track"], ""
        out.append('<rect x="%.2f" y="0" width="%.2f" height="%d" rx="%d" fill="%s"%s/>' % (x, bw, H, RX, fill, extra))
    out.append("</svg>")
    return "\n".join(out) + "\n"


def sentence(nbytes, tbytes, nfuncs, tfuncs):
    return ("**%.2f%%** of the game's code is matching C: {:,} of {:,} functions, {:,} of {:,} bytes."
            % (nbytes * 100.0 / tbytes)).format(nfuncs, tfuncs, nbytes, tbytes)


def update_readme(line):
    path = os.path.join(ROOT, "README.md")
    with open(path, encoding="utf-8", newline="") as f:
        s = f.read()
    a, b = s.find(BEGIN), s.find(END)
    if a < 0 or b < a:
        sys.exit("progress_svg.py: README.md has no progress:begin / progress:end markers")
    nl = "\r\n" if "\r\n" in s else "\n"
    new = s[:a] + BEGIN + nl + line + nl + s[b:]
    if new != s:
        with open(path, "w", encoding="utf-8", newline="") as f:
            f.write(new)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    nbytes, tbytes, nfuncs, tfuncs = parse(sys.argv[1])
    for name, t in THEMES.items():
        path = os.path.join(ROOT, "docs", "progress-%s.svg" % name)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(draw(t, nbytes / tbytes))
    update_readme(sentence(nbytes, tbytes, nfuncs, tfuncs))
    print("README progress updated: docs/progress-dark.svg docs/progress-light.svg and the sentence (%.2f%%)"
          % (nbytes * 100.0 / tbytes))


if __name__ == "__main__":
    main()
