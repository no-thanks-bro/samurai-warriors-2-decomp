#!/usr/bin/env python3
"""Draw the progress image shown in README.md.

    tools/progress_svg.py "<progress line>"

The progress line is what `ninja progress` / tools/verify.sh print:

    progress: 22.338% of game code in matching C (494,816 / 2,215,120 bytes; 1489 / 4974 functions)

Writes docs/progress-dark.svg and docs/progress-light.svg (README.md picks one by the
reader's colour scheme): 50 blocks, one block = 2 % of the game's code bytes, the block
in progress drawn half-lit. The output depends only on the numbers, so running it twice
gives identical files. tools/commit_batch.sh runs it with every real-build commit; do
not edit the two images by hand.
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
THEMES = {
    "dark": dict(card="#161b22", line="#30363d", text="#e6edf3", mute="#8b949e", track="#21262d", fill="#3fb950"),
    "light": dict(card="#f6f8fa", line="#d0d7de", text="#1f2328", mute="#656d76", track="#e1e6eb", fill="#1a7f37"),
}
SANS = "-apple-system,BlinkMacSystemFont,'Segoe UI',Helvetica,Arial,sans-serif"
MONO = "ui-monospace,SFMono-Regular,Consolas,'Liberation Mono',Menlo,monospace"
W, H = 840, 132
BLOCKS, GAP, X0, BAR_W = 50, 4, 24, 792


def parse(line):
    m = re.search(r"\(\s*([\d,]+)\s*/\s*([\d,]+)\s*bytes;\s*([\d,]+)\s*/\s*([\d,]+)\s*functions\s*\)", line)
    if not m:
        sys.exit("progress_svg.py: cannot read the progress line: %r" % line)
    return [int(g.replace(",", "")) for g in m.groups()]


def text(x, y, s, fill, size, anchor="start", weight=400, font=MONO):
    return ('<text x="%s" y="%s" font-family="%s" font-size="%s" font-weight="%s" fill="%s" text-anchor="%s">%s</text>'
            % (x, y, font, size, weight, fill, anchor, s))


def draw(t, nbytes, tbytes, nfuncs, tfuncs):
    frac = nbytes / tbytes
    pct = "%.2f%%" % (frac * 100)
    step = 100.0 / BLOCKS
    full = int(frac * 100 // step)
    part = (frac * 100 - full * step) / step
    bw = (BAR_W - (BLOCKS - 1) * GAP) / BLOCKS
    out = ['<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" viewBox="0 0 %d %d" role="img" '
           'aria-label="Decompilation progress: %s of the game code is matching C">' % (W, H, W, H, pct)]
    out.append('<rect x="0.5" y="0.5" width="%d" height="%d" rx="8" fill="%s" stroke="%s"/>' % (W - 1, H - 1, t["card"], t["line"]))
    out.append(text(X0, 42, "Matching C code", t["mute"], 14, font=SANS))
    out.append(text(X0 + BAR_W, 46, pct, t["text"], 30, "end", 600))
    for i in range(BLOCKS):
        x = X0 + i * (bw + GAP)
        if i < full:
            fill, extra = t["fill"], ""
        elif i == full and part > 0:
            out.append('<rect x="%.2f" y="60" width="%.2f" height="20" rx="3" fill="%s"/>' % (x, bw, t["track"]))
            fill, extra = t["fill"], ' opacity="%.2f"' % (0.25 + 0.6 * part)
        else:
            fill, extra = t["track"], ""
        out.append('<rect x="%.2f" y="60" width="%.2f" height="20" rx="3" fill="%s"%s/>' % (x, bw, fill, extra))
    out.append(text(X0, 108, "{:,} / {:,} functions".format(nfuncs, tfuncs), t["mute"], 12.5))
    out.append(text(W / 2, 108, "{:,} / {:,} bytes".format(nbytes, tbytes), t["mute"], 12.5, "middle"))
    out.append(text(X0 + BAR_W, 108, "one block = %g%%" % step, t["mute"], 12.5, "end"))
    out.append("</svg>")
    return "\n".join(out) + "\n"


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    nbytes, tbytes, nfuncs, tfuncs = parse(sys.argv[1])
    for name, t in THEMES.items():
        path = os.path.join(ROOT, "docs", "progress-%s.svg" % name)
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(draw(t, nbytes, tbytes, nfuncs, tfuncs))
    print("progress images written: docs/progress-dark.svg docs/progress-light.svg (%.2f%%)" % (nbytes * 100.0 / tbytes))


if __name__ == "__main__":
    main()
