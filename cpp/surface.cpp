#include "surface.h"

#include <cmath>
#include <algorithm>
#include <iostream>

Surface::Surface(const int L, const int H_0, std::uint64_t seed): grid(L, std::vector<int>(L, H_0)), rng_(seed), current_microstate_energy(0), current_microstate_sq_roughness(0)
{}


int Surface::height_at(const int i, const int j) const {

    std::pair<int, int> indexes = get_indexes(i, j);

    return grid[indexes.first][indexes.second];

}



long long Surface::energy_of_microstate() const {

    return current_microstate_energy;

}



long long Surface::energy_around_two_blocks(const int i1, const int j1, const int i2, const int j2) const {

    long long answ(0);

    auto [lower_i1, lower_j1] = get_indexes(i1 - 1, j1 - 1);
    auto [greater_i1, greater_j1] = get_indexes(i1 + 1, j1 + 1);

    auto [lower_i2, lower_j2] = get_indexes(i2 - 1, j2 - 1);
    auto [greater_i2, greater_j2] = get_indexes(i2 + 1, j2 + 1);

    answ += 1LL * (
        std::abs(grid[lower_i1][j1] - grid[i1][j1]) + 
        std::abs(grid[i1][lower_j1] - grid[i1][j1]) +
        std::abs(grid[i1][j1] - grid[greater_i1][j1]) + 
        std::abs(grid[i1][j1] - grid[i1][greater_j1]) +
        std::abs(grid[lower_i2][j2] - grid[i2][j2]) + 
        std::abs(grid[i2][lower_j2] - grid[i2][j2]) +
        std::abs(grid[i2][j2] - grid[greater_i2][j2]) + 
        std::abs(grid[i2][j2] - grid[i2][greater_j2]) -
        std::abs(grid[i1][j1] - grid[i2][j2])
        );


    return answ;

}




double Surface::sq_roughness_of_microstate() const {

    return current_microstate_sq_roughness;

}




void Surface::transfer(const double bath_temperature, int i, int j) {

    // first we choose one of the adyacent squares

    int options[] = {1, 0, -1, 0, 1};

    std::uniform_int_distribution<int> direction(0,3); // distribution that gives 0, 1, 2 or 3.
    int d = direction(rng_); // d has now this output

    int a(options[d]), b(options[d + 1]);

    std::pair<int , int> indexes = get_indexes(i + a, j + b); // Here we have the target


    std::uniform_int_distribution<int> sense(0,1); // We must leave the system to choose the direction to have symetric chance of canceling a movement in case height = 0.
        // (so we flip a coin and choose the sense, according to de direction. this is, swapping between donor and receiver)

    int s = sense(rng_);
    if (s == 0){

        std::swap(indexes.first, i);
        std::swap(indexes.second, j);

    }

    if (grid[i][j] <= 0) {
        return;
    }
 

    // secondly, we must check if we transfer or not to this square. WE APPLY HERE METROPOLIS

    long long delta_E = move_block_from_to(i, j, indexes.first, indexes.second);

    std::bernoulli_distribution yes_or_no(std::min(std::exp(-delta_E/bath_temperature), 1.0));

    int yes(yes_or_no(rng_));

    if (yes){

        current_microstate_energy += delta_E;
        grid[indexes.first][indexes.second]++;
        grid[i][j]--;


        // But wait, we still have to change the sq_roughness. We use this formula: delta w^2 = (2/L^2) * hreceiver - hdonator - 1. 
        //      we can deduce this inmediately from the difference knowing that the first one decreases on height 1 and the latter the opposite. 

        current_microstate_sq_roughness +=  (2.0/(grid.size()*grid.size())) * ( height_at(indexes.first, indexes.second) - height_at(i, j) - 1);

    }



}


void Surface::export_data(){

    std::fstream thermo_record("simulation_output/thermo_record.txt", std::ios::app),
    trajectory_record("simulation_output/trajectory_record.xyz", std::ios::app);

    if (!thermo_record.is_open()){

        std::cout << "Error, couldn't open\n";
        exit(1);

    } 

    if (!trajectory_record.is_open()){

        std::cout << "Error, couldn't open\n";
        exit(1);

    }

    thermo_record << energy_of_microstate() << "\n";

    // TITLE AND THIS STUFF FOR XYZ FORMATING!
    trajectory_record << grid.size() * grid.size() << "\n";
    trajectory_record << "Surface snapshot\n";

    for (int i = 0; i < grid.size(); i++){

        for (int j = 0; j < grid.size(); j++){

            // Each point represents the top of a column
            trajectory_record << "C " << i << " " << j << " " << grid[i][j] << "\n";

        }

    }

}


std::pair<int, int> Surface::get_indexes(int i, int j) const {

    int a, b;
    int L = static_cast<int>(grid.size());

    a = ((i % L) + L) % L;
    b = ((j % L) + L) % L;

    return {a , b};
}



long long Surface::move_block_from_to(int a, int b, int c, int d){
    // I assume that a,b and c,d are already inside boundaries so everything is perfect

    double local_E_before = energy_around_two_blocks(a, b, c, d);
    
    grid[a][b]--;
    grid[c][d]++;


    double local_E_after = energy_around_two_blocks(a, b, c, d);

    grid[a][b]++;
    grid[c][d]--;

    return 1LL * (local_E_after - local_E_before);

}
