import matplotlib.pyplot as plt
import numpy as np

import preset_MATPLOTLIB

offset = 11 

# you need to consider that this script is only valid for my configuration of N because im dividing by 2500. Also 
#   im considering my number of steps multiplying by 50. 

energy = np.loadtxt("thermo_record.txt", ndmin=1)
steps = np.arange(len(energy))

fig, ax = plt.subplots(figsize=(10, 5), facecolor="#FDFDFD")

ax.set_facecolor("#FAF9F6")  # Soft off-white plot background
ax.set_prop_cycle(color=preset_MATPLOTLIB.COLORS[offset:] + preset_MATPLOTLIB.COLORS[:offset])
ax.plot(
    steps*50,
    energy/2500,
    linewidth=2,
    label="Microstate energy $E(step)$",
)

ax.set_title(r"Energy Stabilization for $N = 2500$ and $T = 300 \mathrm{K}$", fontsize=18, fontweight="bold", color="#333333")
ax.set_xlabel("Step", fontsize=15, color="#444444")
ax.set_ylabel("Energy DENSITY $E^* / N$ (eV)", fontsize=15, color="#444444")

ax.legend(frameon=True, facecolor="white", edgecolor="#E0E0E0", fontsize = 15)
ax.grid(True, linestyle="--", alpha=0.5, color="#CCCCCC")


fig.tight_layout()
plt.show()
