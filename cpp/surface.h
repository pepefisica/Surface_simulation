#pragma once

#include <vector>
#include <utility>
#include <fstream>
#include <random>
#include <cstdint>

class Surface{
public:

    Surface(const int L, const int H_0, std::uint64_t seed); 
        // This method creates a grid L x L with L = H_0. 
        // Remember: the total amount of material will be conserved. 

    int height_at(const int i, const int j) const;
        // You get hij from grid

    long long energy_of_microstate() const;
        // Outputs the energy of an exact microstate -> O(1)

    long long mean_energy() const;
        // outputs the mean energy of the system (using an average over energy_of_microstate)
        // The unit will be normalized to epsilon. 

    long long sigmasq_energy() const;
        // outputs \sigma^{2} = <E^2> - <E>^2 of the system

    long long sq_roughness() const;
        // outputs w^2, as we defined 

    void transfer(const double bath_temperature, int i, int j); // RIGHT NOW IT IS NOT FORMALLY BEHAVING AS BOLTZMAN LAW SAYS WHEN A CERTAIN COLUMN REACHES 0. THIS IS WHY I HAVE TO ADD SOME THINGS... I DIDN'T NOTICE BEFORE. BASICALLY IT CONSISTS IN SWITCHING DONOR AND RECIEVER BY THROWING A COIN (50%), THEN WE ADD THE SIMETRY THAT WE NEED.
        // Performs a random transfer of a block to one of the four neighbours (1/4 for each neighbour
        //       and metropolis rule for giving or not giving min(1, e^{\Delta E^* / T^*}) ). 
        //      (it uses the probability given by the bath_temperature canonical eq.) -> O(1)

    void export_data();
        // outputs everything -> O(L^2). We must control the simulation to do it every X steps. 


private:

    std::vector<std::vector<int>> grid;

    std::mt19937_64 rng_;
        // Our random number motor generator.

    std::pair<int, int> get_indexes(int i, int j) const;
        // This will be used for manage periodic boundary conditions
        //      in height_at, mean_energy, sigmasq_energy, sq_roughness 
        //      and transfer. 

    long long current_microstate_energy;

    long long move_block_from_to(int a, int b, int c, int d);
        // Moves the block and updates current_microstate_energy

    long long energy_around_two_blocks(const int i1, const int j1, const int i2, const int j2) const ;
        // Outputs the energy accumulated around a specific group of two blocks (i1, j1) and (i2,j2)

};






