/// --------- SELF DRIVING CAR SIMULATION PROJECT ------- ///
///
///           Main file name: project.cc                  ///
///      Authors: Iasonas Baltas (sdi2400135)             ///
///               Amaryllis Papoutsa (sdi2400159)         ///
///   Functionality:                                      ///
///      The following program simulates a self-driving   ///
///   car that tries to drive safely to destinations      ///
///   inside a grid world, while also avoiding hazards    ///
///   such as other vehicles and following traffic.       ///

#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>

#include "include/general.h"
#include "include/world.h"
#include "include/autocar.h"

using namespace std;

// Help function for user
void printHelp() {
    cout << "Self-Driving Car Simulation" << endl;
    cout << "Usage:" << endl;
    cout << " --seed <n> Random seed (default: current time)" << endl;
    cout << " --dimX <n> World width (default: 40)" << endl;
    cout << " --dimY <n> World height (default: 40)" << endl;
    cout << " --numMovingCars <n> Number of moving cars (default: 3)" << endl;
    cout << " --numMovingBikes <n> Number of moving bikes (default: 4)" << endl;
    cout << " --numParkedCars <n> Number of parked cars (default: 5)" << endl;
    cout << " --numStopSigns <n> Number of stop signs (default: 2)" << endl;
    cout << " --numTrafficLights <n> Number of traffic lights (default: 2)" << endl;
    cout << " --simulationTicks <n> Maximum simulation ticks (default: 100)" << endl;
    cout << " --minConfidenceThreshold <n> Minimum confidence cutoff (default: 40)" << endl;
    cout << " --gps <x1> <y1> [x2 y2 . . .] GPS target coordinates (required)" << endl;
    cout << " --help Show this help message" << endl;
    cout << "Example usage:" << endl;
    cout << " ./oopproj_2025 --seed 12 --dimY 50 --gps 10 20 32 15" << endl;
}

int main(int argc, char* argv[]) {

    // Case where the user asks for help
    if (argc == 2 && string(argv[1]) == "--help") {
        printHelp();
        return 0;
    }

    // Default values for all parameters
    int seed = 0;
    int dimX = 40;
    int dimY = 40;
    int cars = 3;
    int bikes = 4;
    int parked = 5;
    int stops = 2;
    int lights = 2;
    int ticks = 100;
    int minConf = 40;

    //////// Initializing data from the command line ////////

    // Setting up the GPS targets
    vector <Position> targets;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (string(argv[i]) == "--seed") {
            seed = stoi(argv[i+1]);
        } else if (arg == "--dimX") {
            dimX = stoi(argv[i+1]);
        } else if (arg == "--dimY") {
            dimY = stoi(argv[i+1]);
        } else if (arg == "--numMovingCars") {
            cars = stoi(argv[i+1]);
        } else if (arg == "--numMovingBikes") {
            bikes = stoi(argv[i+1]);
        } else if (arg == "--numParkedCars") {
            parked = stoi(argv[i+1]);
        } else if (arg == "--numStopSigns") {
            stops = stoi(argv[i+1]);
        } else if (arg == "--numTrafficLights") {
            lights = stoi(argv[i+1]);
        } else if (arg == "--simulationTicks") {
            ticks = stoi(argv[i+1]);
        } else if (arg == "--minConfidenceThreshold") {
            minConf = stoi(argv[i+1]);
        } else if (arg == "--gps") {
            int j = i + 1;
            while (j + 1 < argc) {
                int x = stoi(argv[j]);
                int y = stoi(argv[j+1]);
                targets.push_back(Position(x, y));
                j = j + 2;
            }
        }
    }
    int total_targets = targets.size();

    // Initializing seed for generating random coordinates and directions
    if (seed == 0) {
        srand(time(nullptr));
    } else {
        srand(seed);
    }

    // Constructing the self-drivng car and grid world
    int rand_autocar_x = rand() % dimX;
    int rand_autocar_y = rand() % dimY;
    int rand_autocar_direction = rand() % 4;
    SelfDrivingCar autocar(rand_autocar_x, rand_autocar_y, Direction(rand_autocar_direction), STOPPED, targets, minConf);
    GridWorld world(dimX, dimY, cars, bikes, parked, stops, lights);

    // Simulation begins
    cout << "\n##### STARTING SELF-DRIVING CAR SIMULATION #####\n" << endl;
    cout << "Loading world..." << endl;
    world.visualization_full(autocar.getPos());
    autocar.printTargets();

    // Main simulation loop
    for (int i = 0; i < ticks; i++) {

        // If there are no more targets, the simulation ends
        if (autocar.isFinished()) {
            break;
        }

        // If the self driving car is out of bounds, the simulation ends immediately
        if (autocar.isOutOfBounds(dimX, dimY)) {
            cout << "\nSELF-DRIVING CAR HAS LEFT THE WORLD. SIMULATION TERMINATED" << endl;
            return 1;
        }

        // Updating the world and the self-driving car
        world.update();
        vector <vector <SensorReading> > data = autocar.collectSensorData(world);
        Nav_Decision decision = autocar.syncNavigationSystem(data, autocar.getSensorCount(), world.getObjCount(), autocar.getPos(), autocar.getDir());
        autocar.executeMovement(decision);

        // Printing the mini map and self-driving car data
        cout << "\n\n# --- Tick " << i+1 << " --- #\n" << endl; 
        world.visualization_pov(autocar.getPos());
        autocar.printInfo();
    }

    // Simulation ends
    cout << "\n\nLoading world..." << endl;
    world.visualization_full(autocar.getPos());
    autocar.printSummary(total_targets);
    cout << "\n##### END OF SIMULATION #####\n" << endl;

    return 0;
}