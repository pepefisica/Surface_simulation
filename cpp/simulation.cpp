#include "surface.h"


// #include <iostream>

constexpr double k_B = 8.617333262e-5; // eV / K
double T_kelvin = 300.0;
double J_eV = 0.01;  // <------------------------------ HERE IM CHANGING THE VALUE OF EPSILON IN MY FORMULA, TO MAKE IT EASIER TO TRANSFER BLOCKS.
double T_star = (k_B * T_kelvin) / J_eV; 
int snapshot_interval = 50;


int main(){

    int N = 50;
    int steps = 5000;

    std::ofstream thermo_history("../simulation_output/THERMO_HISTORY.txt"), // To clean
        thermo_record("../simulation_output/thermo_record.txt"), 
        trajectory_record("../simulation_output/trajectory_record.xyz");

    thermo_history.close();
    thermo_record.close();
    trajectory_record.close();

    Surface SYSTEM1(N, 30, 222);


    for (int step = 0; step < steps; step++){

        for (int i = 0; i < N; i++){

            for (int j = 0; j < N; j++){

                SYSTEM1.transfer(T_star, i, j);

            }


        }
    
        if (step % snapshot_interval == 0) {SYSTEM1.export_data();}
    }   



}
