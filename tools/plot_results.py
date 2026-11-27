"""Draw the figures in the README.

    python3 tools/plot_results.py

Figures are written to figures/:
    chords_12.png, chords_1000.png   all chords, with the maximum planar subset highlighted
    performance.png                  running time and peak memory of the two methods
"""
import os

import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FIG = os.path.join(ROOT, "figures")

INK, MUTED, GRID, AXIS = "#191919", "#666666", "#e7e7e7", "#c2c2c2"
BLUE, ORANGE, FAINT = "#257de0", "#f47230", "#c2c2c2"

plt.rcParams.update({
    "font.family": "DejaVu Sans", "font.size": 10, "text.color": INK,
    "axes.edgecolor": AXIS, "axes.labelcolor": MUTED, "axes.titlesize": 11, "axes.titleweight": "bold",
    "xtick.color": MUTED, "ytick.color": MUTED, "axes.spines.top": False, "axes.spines.right": False,
})

# Measurements from the README (course Linux server, /usr/bin/time -v).
# endpoints: (bottom-up seconds, top-down seconds, bottom-up MB, top-down MB)
MEASURED = {
    1000: (0.28, 0.07, 51.42, 19.46),
    10000: (45.40, 6.51, 4567.23, 1519.53),
    60000: (1681.95, 325.64, 152078.46, 81037.39),
}


def read_input(name):
    with open(os.path.join(ROOT, "inputs", name)) as f:
        tokens = f.read().split()
    n2 = int(tokens[0])
    vals = list(map(int, tokens[1:1 + n2]))
    return n2, list(zip(vals[0::2], vals[1::2]))


def read_output(name):
    with open(os.path.join(ROOT, "outputs", name)) as f:
        tokens = f.read().split()
    vals = list(map(int, tokens[1:]))
    return list(zip(vals[0::2], vals[1::2]))


def point(i, n2):
    """Endpoint i of n2, numbered clockwise from the top of the circle."""
    a = np.pi / 2 - 2 * np.pi * i / n2
    return np.cos(a), np.sin(a)


def plot_chords(stem, label_points):
    n2, chords = read_input(stem + ".in")
    chosen = set(tuple(sorted(c)) for c in read_output(stem + ".out"))
    fig, axes = plt.subplots(1, 2, figsize=(10, 5.3))
    titles = [f"All {len(chords)} chords", f"Maximum planar subset: {len(chosen)} chords"]
    for ax, title, only_chosen in zip(axes, titles, (False, True)):
        t = np.linspace(0, 2 * np.pi, 400)
        ax.plot(np.cos(t), np.sin(t), color=AXIS, lw=1)
        for a, b in chords:
            picked = tuple(sorted((a, b))) in chosen
            if only_chosen and not picked:
                continue
            (x0, y0), (x1, y1) = point(a, n2), point(b, n2)
            if only_chosen:
                ax.plot([x0, x1], [y0, y1], color=BLUE, lw=1.6 if n2 <= 50 else 0.9)
            else:
                ax.plot([x0, x1], [y0, y1], color=MUTED, lw=1.2 if n2 <= 50 else 0.35, alpha=0.9 if n2 <= 50 else 0.6)
        if label_points:
            for i in range(n2):
                px, py = point(i, n2)
                ax.plot(px, py, "o", color=INK, ms=4)
                ax.text(px * 1.11, py * 1.11, str(i), ha="center", va="center", color=MUTED, fontsize=9)
        ax.set_aspect("equal"); ax.axis("off")
        ax.set_xlim(-1.2, 1.2); ax.set_ylim(-1.2, 1.2)
        ax.set_title(title)
    fig.suptitle(f"{stem}.in: {n2:,} endpoints", x=0.02, y=0.985, ha="left", fontweight="bold")
    fig.tight_layout(rect=(0, 0, 1, 0.95))
    fig.savefig(os.path.join(FIG, f"chords_{stem}.png"), dpi=160)
    plt.close(fig)
    return len(chords), len(chosen)


def plot_performance():
    n = sorted(MEASURED)
    fig, axes = plt.subplots(1, 2, figsize=(10.5, 4.4))
    panels = [("Elapsed time (s)", 0, 1), ("Peak memory (MB)", 2, 3)]
    for ax, (ylabel, bu, td) in zip(axes, panels):
        for idx, color, name in ((bu, ORANGE, "Bottom-up"), (td, BLUE, "Top-down")):
            ys = [MEASURED[k][idx] for k in n]
            ax.plot(n, ys, color=color, lw=2, marker="o", ms=7, mec="white", mew=1.5, label=name)
            ax.annotate(name, (n[-1], ys[-1]), xytext=(8, 0), textcoords="offset points", va="center", color=INK, fontsize=9)
        ax.set_xscale("log"); ax.set_yscale("log")
        ax.set_xlim(700, 250000)
        ax.set_xlabel("Endpoints (2n)"); ax.set_ylabel(ylabel)
        ax.grid(color=GRID, lw=0.8); ax.set_axisbelow(True)
        ax.set_title(ylabel.split(" (")[0], loc="left")
    axes[0].legend(frameon=False, loc="upper left")
    fig.tight_layout()
    fig.savefig(os.path.join(FIG, "performance.png"), dpi=160)
    plt.close(fig)


if __name__ == "__main__":
    os.makedirs(FIG, exist_ok=True)
    print("12:", plot_chords("12", label_points=True))
    print("1000:", plot_chords("1000", label_points=False))
    plot_performance()
