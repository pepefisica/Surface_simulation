#include "surface.h"

#include <cmath>


Surface::Surface(const int L, const int H_0): grid(L, std::vector<int>(L, H_0))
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



long long Surface::sigmasq_energy() const {

    return 0;

}




long long Surface::sq_roughness() const {

    return 0;

}




void Surface::transfer(const long long bath_temperature, const int i, const int j) {

    return;

}




void Surface::export_data(){

    std::fstream thermo_history("../simulation_output/THERMO_HISTORY.txt", std::ios::app), // To append info.
            thermo_record("../simulation_output/thermo_record.txt", std::ios::app), 
            trajectory_record("../simulation_output/trajectory_record.xyz", std::ios::app);

    

}


std::pair<int, int> Surface::get_indexes(int i, int j) const {

    int a, b;
    int L = static_cast<int>(grid.size());

    a = ((i % L) + L) % L;
    b = ((j % L) + L) % L;

    return {a , b};
}
