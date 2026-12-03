#include "surface.h"

#include <iostream>

constexpr double k_B = 8.617333262e-5; // eV / K
const double J_eV = 0.01;  // <------------------------------ HERE IM CHANGING THE VALUE OF EPSILON IN MY FORMULA, TO MAKE IT EASIER TO TRANSFER BLOCKS.



int main(){

    double T_kelvin = 300.0;
    int L = 50;
    int H_0 = 30;
    int steps = 5000;
    int snapshot_interval = 50;

    std::cin >> L >> H_0 >> T_kelvin >> snapshot_interval >> steps;

    double T_star = (k_B * T_kelvin) / J_eV; 

    std::ofstream thermo_history("../simulation_output/THERMO_HISTORY.txt"), // To clean
        thermo_record("../simulation_output/thermo_record.txt"), 
        trajectory_record("../simulation_output/trajectory_record.xyz");

    thermo_history.close();
    thermo_record.close();
    trajectory_record.close();

    Surface SYSTEM1(L, H_0, 222);

    SYSTEM1.export_data();

    for (int step = 0; step < steps; step++){

        for (int i = 0; i < L; i++){

            for (int j = 0; j < L; j++){

                SYSTEM1.transfer(T_star, i, j);

            }


        }
    
        if (step % snapshot_interval == 0) {
            
            SYSTEM1.export_data();
            std::cout << "Mean Energy isn't " << SYSTEM1.energy_of_microstate() << "\n";
            // I will create here a window of values for E, E^2, and w^2
        }
    }   

    // Here I will output the equilibrium data of the simulation. Not what I have now, obviously.


}
