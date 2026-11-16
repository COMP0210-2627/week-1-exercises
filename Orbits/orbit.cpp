#include <iostream>
#include <array>
#include <vector>
#include <string> 
#include <cmath>
#include <fstream>
#include <stdexcept>

using vec2 = std::array<double, 2>;

vec2 gravity_acceleration(vec2 pos1, vec2 pos2, double M)
{
    // calculate separation vector 
    vec2 r = {pos2[0]-pos1[0], pos2[1]-pos1[1]};

    // calculate the square distance 
    double r2 = r[0]*r[0] + r[1]*r[1];

    // calculate the distance 
    double r_mag = std::sqrt(r2);
    
    // calculate the magnitude of the acceleration 
    double A = M/r2;

    // the vector r/r_mag is the unit vector in the direction of r
    // the output is this unit vector scaled by M/r^2 
    return {r[0]/r_mag * A, r[1]/r_mag*A};
}

void write_snapshots(std::vector<vec2> snapshots, std::string filename)
{
    // Open the file and check for filesystem error
    std::fstream fileout;
    fileout.open(filename, std::fstream::out);
    if(!fileout)
    {
        throw std::runtime_error("File " + filename + " failed to open.");
    }

    // Loop over snapshot data and stream it to the file 
    for(auto &v : snapshots)
    {
        fileout << v[0] << " " << v[1] << "\n";
    }

    // good practice to close files when you're done
    // (will automatically close when fileout goes out of scope)
    fileout.close();
}

int main(int argc, char* argv[])
{
    if(argc != 3)
    {
        std::cout << "Invalid command line arguments provided, please run as per the example below." << std::endl;
        std::cout << "./ORBIT <num steps> <output file>" << std::endl;
        std::cout << "num steps: int, the number of timesteps to run the simulation." << std::endl;
        std::cout << "output file: string, the destination file name for the simulation results." << std::endl;
        std::cout << "Example:" << std::endl;
        std::cout << "./ORBIT 100 output.txt" << std::endl;
        return -1; // return failure!
    }

    // read the first command line argument and convert it to an int
    int steps = std::stoi(argv[1]);

    std::string outfile = argv[2];

    vec2 pos_star = {0,0};
    vec2 pos_planet = {2, 0};
    vec2 vel_planet = {0, 0.2};

    double mass_star = 1.0;

    double dt = 0.001;

    std::vector<vec2> snapshots;

    std::cout << "Running a simulation with " << steps << " time steps." << std::endl;

    for(int i = 0; i < steps; i++)
    {
        vec2 a = gravity_acceleration(pos_planet, pos_star, mass_star);
        // implement the forward integration here

        // update the snapshots here with the planet's position here

    }

    std::cout << "Writing results to output file: " << outfile << std::endl;
    write_snapshots(snapshots, outfile);

    return 0; // return success!
}