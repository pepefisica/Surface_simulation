import matplotlib.pyplot as plt
import numpy as np

import preset_MATPLOTLIB



def plot_energy(filename="THERMO_HISTORY.txt", N=2500, offset=11):
    with open(filename) as file:
        data = np.loadtxt(
            (line for line in file
             if line.strip() and not line.lstrip().startswith("T")),
            ndmin=2,
        )

    data = data[np.argsort(data[:, 0])]
    T = data[:, 0]
    energy = data[:, 1] / N

    fig, ax = plt.subplots(figsize=(10, 5), facecolor="#FDFDFD")
    ax.set_facecolor("#FAF9F6")
    ax.set_prop_cycle(
        color=preset_MATPLOTLIB.COLORS[offset:]
        + preset_MATPLOTLIB.COLORS[:offset]
    )

    ax.plot(T, energy, marker="o", linewidth=2)

    ax.set_title(
        "Mean Energy",
        fontsize=18, fontweight="bold", color="#333333",
    )
    ax.set_xlabel("Temperature (K)", fontsize=15, color="#444444")
    ax.set_ylabel(
        r"$\langle E^* \rangle / N$",
        fontsize=15, color="#444444",
    )
    ax.grid(True, linestyle="--", alpha=0.5, color="#CCCCCC")

    fig.tight_layout()
    plt.show()


def plot_heat_capacity(filename="THERMO_HISTORY.txt", offset=12):
    with open(filename) as file:
        data = np.loadtxt(
            (line for line in file
             if line.strip() and not line.lstrip().startswith("T")),
            ndmin=2,
        )

    data = data[np.argsort(data[:, 0])]
    T = data[:, 0]
    Cv = 0.0001 * data[:, 2] / 2500 #we divide by N 

    fig, ax = plt.subplots(figsize=(10, 5), facecolor="#FDFDFD")
    ax.set_facecolor("#FAF9F6")
    ax.set_prop_cycle(
        color=preset_MATPLOTLIB.COLORS[offset:]
        + preset_MATPLOTLIB.COLORS[:offset]
    )

    ax.plot(T, Cv, marker="o", linewidth=2)

    ax.set_title(
        "Heat Capacity",
        fontsize=18, fontweight="bold", color="#333333",
    )
    ax.set_xlabel("Temperature (K)", fontsize=15, color="#444444")

    ax.set_ylabel(
        r"$C_V/N$ (eV K$^{-1}$)",
        fontsize=15,
        color="#444444",
    )
    ax.grid(True, linestyle="--", alpha=0.5, color="#CCCCCC")

    fig.tight_layout()
    plt.show()


def plot_roughness(filename="THERMO_HISTORY.txt", offset=13):
    with open(filename) as file:
        data = np.loadtxt(
            (line for line in file
             if line.strip() and not line.lstrip().startswith("T")),
            ndmin=2,
        )

    data = data[np.argsort(data[:, 0])]
    T = data[:, 0]
    roughness_sq = data[:, 3]

    fig, ax = plt.subplots(figsize=(10, 5), facecolor="#FDFDFD")
    ax.set_facecolor("#FAF9F6")
    ax.set_prop_cycle(
        color=preset_MATPLOTLIB.COLORS[offset:]
        + preset_MATPLOTLIB.COLORS[:offset]
    )

    ax.plot(T, roughness_sq, marker="o", linewidth=2)

    ax.set_title(
        "Mean Squared Roughness",
        fontsize=18, fontweight="bold", color="#333333",
    )
    ax.set_xlabel("Temperature (K)", fontsize=15, color="#444444")
    ax.set_ylabel(
        r"$\langle w^2 \rangle$",
        fontsize=15, color="#444444",
    )
    ax.grid(True, linestyle="--", alpha=0.5, color="#CCCCCC")

    fig.tight_layout()
    plt.show()


plot_energy(offset = 14)
plot_heat_capacity(offset = 15)
plot_roughness(offset = 16)
