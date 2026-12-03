import colorsys

import matplotlib as mpl
from cycler import cycler


# ============================================================
# LONG CATEGORICAL PALETTE
# ============================================================
#
# A long, muted colour cycle generated with golden-angle hue
# spacing. The goal is not to make colour the visual signature:
# typography and axis geometry are.
#
# Only "color" is placed in axes.prop_cycle, so this remains
# compatible with lines, bars, scatter plots, histograms, etc.
# without imposing markers or line styles.
#

def _build_color_cycle(n=32):
    golden_ratio = 0.618033988749895

    colors = []
    hue = 0.58  # begin around a restrained scientific blue

    for i in range(n):
        hue = (hue + golden_ratio) % 1.0

        # Slight alternation avoids a mechanically uniform palette
        # while keeping every colour muted and paper-friendly.
        saturation = 0.48 if i % 2 == 0 else 0.58
        value = 0.72 if i % 3 == 0 else 0.80

        r, g, b = colorsys.hsv_to_rgb(hue, saturation, value)
        colors.append(mpl.colors.to_hex((r, g, b)))

    return colors


COLORS = _build_color_cycle(3)


# ============================================================
# GLOBAL VISUAL PRESET
# ============================================================

mpl.rcParams.update({

    # --------------------------------------------------------
    # TYPOGRAPHY — LaTeX-like without requiring LaTeX
    # --------------------------------------------------------

    "font.family": "serif",
    "font.serif": [
        "STIXGeneral",
        "DejaVu Serif",
    ],

    "mathtext.fontset": "stix",

    "font.size": 12,

    "axes.titlesize": 15,
    "axes.titleweight": "normal",

    "axes.labelsize": 13,

    "xtick.labelsize": 11,
    "ytick.labelsize": 11,

    "legend.fontsize": 11,


    # --------------------------------------------------------
    # AXES — classic scientific / paper geometry
    # --------------------------------------------------------

    "axes.facecolor": "white",

    "axes.edgecolor": "#282828",
    "axes.linewidth": 0.85,

    "axes.labelcolor": "#202020",
    "axes.titlecolor": "#202020",

    "axes.spines.top": True,
    "axes.spines.right": True,

    "axes.prop_cycle": cycler(color=COLORS),

    # Deliberately off by default:
    # a grid is useful for some plots and harmful for others.
    "axes.grid": False,


    # --------------------------------------------------------
    # TICKS — the main geometric signature
    # --------------------------------------------------------

    "xtick.direction": "in",
    "ytick.direction": "in",

    "xtick.top": True,
    "ytick.right": True,

    "xtick.color": "#282828",
    "ytick.color": "#282828",

    "xtick.major.size": 5.0,
    "ytick.major.size": 5.0,

    "xtick.major.width": 0.8,
    "ytick.major.width": 0.8,

    "xtick.minor.visible": True,
    "ytick.minor.visible": True,

    "xtick.minor.size": 2.8,
    "ytick.minor.size": 2.8,

    "xtick.minor.width": 0.55,
    "ytick.minor.width": 0.55,


    # --------------------------------------------------------
    # LINES
    # --------------------------------------------------------

    "lines.linewidth": 1.65,

    "lines.markersize": 5.5,
    "lines.markeredgewidth": 0.7,

    "lines.solid_capstyle": "round",
    "lines.solid_joinstyle": "round",


    # --------------------------------------------------------
    # LEGEND — unobtrusive, typeset feel
    # --------------------------------------------------------

    "legend.frameon": False,

    "legend.handlelength": 2.0,
    "legend.handletextpad": 0.6,
    "legend.labelspacing": 0.35,


    # --------------------------------------------------------
    # PATCHES — bars / histograms / filled objects
    # --------------------------------------------------------

    "patch.edgecolor": "#303030",
    "patch.linewidth": 0.65,

    # Do not force edges onto plot types that do not request them.
    "patch.force_edgecolor": False,


    # --------------------------------------------------------
    # CONTINUOUS DATA
    # --------------------------------------------------------

    # Keep categorical colour and continuous colour conceptually
    # separate. Viridis remains robust for images and scalar fields.
    "image.cmap": "viridis",


    # --------------------------------------------------------
    # FIGURE / OUTPUT
    # --------------------------------------------------------

    "figure.facecolor": "white",
    "savefig.facecolor": "white",

    "figure.dpi": 130,
    "savefig.dpi": 300,

    # Preserve text as text in SVG output.
    "svg.fonttype": "none",
})
