#include "surface.h"

#include <cmath>
#include <algorithm>


Surface::Surface(const int L, const int H_0, std::uint64_t seed): grid(L, std::vector<int>(L, H_0)), rng_(seed)
{}


int Surface::height_at(const int i, const int j) const {

    std::pair<int, int> indexes = get_indexes(i, j);

    return grid[indexes.first][indexes.second];

}




long long Surface::energy_of_microstate() const {

    long long answ(0);
    std::pair<int, int> ind;


    for (int i = 0; i < grid.size(); i++){

        for (int j = 0; j < grid.size(); j++){
            ind = get_indexes(i + 1, j + 1);
            answ += 1LL * (
                std::abs(grid[ind.first][j] - grid[i][j]) + 
                std::abs(grid[i][ind.second] - grid[i][j])
                );
        }

    }

    return answ;

}


long long Surface::mean_energy() const {

    return 0;

}



long long Surface::sigmasq_energy() const {

    return 0;

}




long long Surface::sq_roughness() const {

    return 0;

}




void Surface::transfer(const double bath_temperature, const int i, const int j) {

    // first we choose one of the adyacent squares

    int options[] = {1, 0, -1, 0, 1};

    std::uniform_int_distribution<int> direction(0,3); // distribution that gives 0, 1, 2 or 3.
    int d = direction(rng_); // d has now this output

    int a(options[d]), b(options[d + 1]);

    std::pair<int , int> indexes = get_indexes(i + a, j + b); // Here we have the target


    // secondly, we must check if we transfer or not to this square. WE APPLY HERE METROPOLIS

    long long E_a, E_b, delta_E; // E_a is the energy of the original microstate, E_b the energy if the transference is performed.

    if (grid[i][j] <= 0) {
    return;
    }

    E_a = energy_of_microstate();

    grid[i][j]--;
    grid[indexes.first][indexes.second]++;

    E_b = energy_of_microstate();

    delta_E = E_b - E_a;

    // Now we have to see if the randomness aprooves this change regarding T and delta_E. In case it doesn't, we have to un-do the 
    //      movement!!!

    std::bernoulli_distribution yes_or_no(std::min(std::exp(-delta_E/bath_temperature), 1.0));

    int yes(yes_or_no(rng_));


    if (!yes){

        grid[indexes.first][indexes.second]--;
        grid[i][j]++;

    }



}




void Surface::export_data(){

    std::fstream thermo_history("../simulation_output/THERMO_HISTORY.txt", std::ios::app), // To append info.
            thermo_record("../simulation_output/thermo_record.txt", std::ios::app), 
            trajectory_record("../simulation_output/trajectory_record.xyz", std::ios::app);

    // I have to finish this!!

    thermo_history << energy_of_microstate() << "\n";
    
    for (int i = 0; i < grid.size(); i++){

        for (int j = 0; j < grid.size(); j++){

            //trajectory_record << grid[i][j] << " ";

        }

        //trajectory_record << "\n";

    }

    //trajectory_record << "\n\n";

}


std::pair<int, int> Surface::get_indexes(int i, int j) const {

    int a, b;
    int L = static_cast<int>(grid.size());

    a = ((i % L) + L) % L;
    b = ((j % L) + L) % L;

    return {a , b};
}
