# Surface Roughening with Monte Carlo

An undergraduate project for Surface Physical Chemistry by José Aguilera Rodríguez.

This project uses the Metropolis Monte Carlo algorithm to study a crystalline surface described by the absolute-value solid-on-solid (ASOS) model. Blocks move between neighbouring columns on a periodic square lattice, conserving the total amount of material. The simulation measures mean energy, heat capacity, and mean squared surface roughness.

## Build and run

From the project folder, compile with a C++17 compiler and run:

```bash
g++ -std=c++17 -O2 cpp/simulation.cpp cpp/surface.cpp -o simulation
mkdir -p simulation_output
./simulation < simulation_inputs.txt
```

The output folder must exist before running. It can initially be empty.

## Inputs

Edit `simulation_inputs.txt`. Its six values, in order, are:

| Parameter | Example | Meaning |
| --- | --- | --- |
| Lattice size | 50 | Number of columns along each side |
| Initial height | 30 | Initial number of blocks per column |
| Temperature | 300 | Bath temperature in kelvin |
| Snapshot interval | 50 | Sweeps between recorded snapshots |
| Total sweeps | 5000 | Total simulation length |
| Equilibration cutoff | 500 | Only snapshot steps after this cutoff contribute to averages |

One sweep attempts one transfer per lattice site. The initial surface is flat. The step energy (`0.01 eV`) and random seed (`222`) are set in `cpp/simulation.cpp`.

Use a positive temperature and snapshot interval, and enough sweeps to collect measurements after equilibration. Input validation is limited.

## Outputs

The simulation writes three files in `simulation_output/`:

- `THERMO_HISTORY.txt`: one row per run, containing temperature in kelvin, mean reduced energy, total heat capacity in eV/K, and mean squared roughness.
- `thermo_record.txt`: instantaneous reduced energy for the initial configuration and recorded snapshots.
- `trajectory_record.xyz`: column-top coordinates, which can be opened in VMD.

Reduced energy is `E* = E / epsilon`. Roughness is calculated from column heights in block units.

Each run appends to `THERMO_HISTORY.txt` and overwrites the other two files. To study temperature dependence, change the temperature in the input file and repeat the run. Keep other settings consistent when comparing results.

## Plotting

The Python scripts use NumPy and Matplotlib. From the project folder:

```bash
cd simulation_output
python3 ../python/stabilization_analysis.py
python3 ../python/thermo_history_analysis.py
```

The first script plots the energy history of the latest run. The second plots mean energy, heat capacity, and roughness against temperature using the accumulated runs. Close each plot window to advance to the next plot.

The scripts currently assume a lattice of `50 × 50` columns. The stabilization script also assumes a snapshot interval of `50` and labels the temperature as `300 K`. Adjust these hard-coded values for different simulation settings. Its reduced-energy axis is dimensionless; the current `eV` label should be removed.

## Limitations

This is an exploratory student project. Equilibration and sampling intervals are selected manually. Uncertainty estimates and systematic comparisons between lattice sizes are not included. The results illustrate surface roughening behaviour, but a heat-capacity peak alone does not determine the roughening transition temperature.
