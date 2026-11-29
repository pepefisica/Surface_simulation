import matplotlib.pyplot as plt
import numpy as np



energy_of_micro = np.loadtxt("../simulation_output/THERMO_HISTORY.txt")


x = [i for i in range(energy_of_micro.__len__())]

plt.plot(x, energy_of_micro);
plt.show()

