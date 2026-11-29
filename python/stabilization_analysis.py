import matplotlib.pyplot as plt
import numpy as np

energy = np.loadtxt("../simulation_output/THERMO_HISTORY.txt", ndmin=1)
steps = np.arange(len(energy))

window = max(1, len(energy) // 10)
moving_avg = np.convolve(energy, np.ones(window) / window, mode="valid")
moving_steps = np.arange(len(moving_avg)) + (window - 1) / 2

fig, ax = plt.subplots(figsize=(10, 5), facecolor="#FDFDFD")
ax.set_facecolor("#FAF9F6")  # Soft off-white plot background

ax.plot(
    steps,
    energy/len(energy),
    alpha=0.7,
    color="#89CFF0",  # Pastel Baby Blue
    linewidth=1.2,
    label="Microstate energy $E(step)$",
)
ax.plot(
    moving_steps,
    moving_avg/len(energy),
    color="#FF6F7D",  # Pastel Coral Pink
    alpha = 0.8,
    linewidth=2.4,
    label=f"Moving Average ({window}-step window)",
    linestyle = "--"
)

ax.set_title("Energy Stabilization Analysis", fontsize=13, fontweight="bold", color="#333333")
ax.set_xlabel("Step number", fontsize=11, color="#444444")
ax.set_ylabel("Energy DENSITY $E^* / N$ (eV)", fontsize=11, color="#444444")

ax.legend(frameon=True, facecolor="white", edgecolor="#E0E0E0")
ax.grid(True, linestyle="--", alpha=0.5, color="#CCCCCC")


fig.tight_layout()
plt.show()
