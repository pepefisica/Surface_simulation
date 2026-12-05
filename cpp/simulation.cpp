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

    std::ofstream thermo_record("simulation_output/thermo_record.txt"), // to clean
        trajectory_record("simulation_output/trajectory_record.xyz"),
        thermo_history("simulation_output/THERMO_HISTORY.txt", std::ios::app);

    if (!thermo_record.is_open()){

        std::cout << "Error, couldn't open\n";
        exit(1);

    } 

    if (!trajectory_record.is_open()){

        std::cout << "Error, couldn't open\n";
        exit(1);

    }

    if (!thermo_history.is_open()){

        std::cout << "Error, couldn't open\n";
        exit(1);

    }


    thermo_record.close();
    trajectory_record.close();

    Surface SYSTEM1(L, H_0, 222);

    SYSTEM1.export_data();

    std::vector<long long> energy_tracker;

    std::vector<double> sq_roughness_tracker;
    std::vector<double> sq_energy_tracker;
    int stabilization;
    std::cin >> stabilization;

    for (int step = 0; step < steps; step++){

        for (int i = 0; i < L; i++){

            for (int j = 0; j < L; j++){

                SYSTEM1.transfer(T_star, i, j);

            }


        }
    
        if (step % snapshot_interval == 0) {
            
            SYSTEM1.export_data();
            
            if (step > stabilization){

                energy_tracker.push_back(SYSTEM1.energy_of_microstate());
                sq_energy_tracker.push_back(SYSTEM1.energy_of_microstate() * SYSTEM1.energy_of_microstate());
                sq_roughness_tracker.push_back(SYSTEM1.sq_roughness_of_microstate());

            }
        }
    }   

    double mean_e(0); 

    for (auto item : energy_tracker){mean_e += item;}
    mean_e = mean_e/energy_tracker.size();

    double mean_e_sq(0); 

    for (auto item : sq_energy_tracker){mean_e_sq += item;}
    mean_e_sq = mean_e_sq/sq_energy_tracker.size();

    double r(0); 

    for (auto item : sq_roughness_tracker){r += item;}
    r = r/sq_roughness_tracker.size();    

    thermo_history << T_kelvin << " " << mean_e << " " << J_eV * J_eV * (mean_e_sq - mean_e*mean_e)/(k_B*T_kelvin*T_kelvin) << " " << r << "\n";

    thermo_history.close();
}
