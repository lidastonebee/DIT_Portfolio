///////////////////////////////////////
///                                 ///
///    Implementation of world.h    ///
///                                 ///
///////////////////////////////////////


#include <iostream>
#include <vector>
#include <cstdlib>
#include "../include/object.h"

#include "../include/world.h"

using namespace std;

//////////////// Grid World ////////////////

// Grid World Constructor
GridWorld::GridWorld(int x, int y, int car, int bike, int p_car, int stop, int light)
  : dimX(x), dimY(y), cars(car), bikes(bike), p_cars(p_car), stop_signs(stop), t_lights(light) {

    //////// Adding objects ////////
    
    // Adding Cars
    for (int i = 0; i < cars; i++) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        int rand_direction = rand() % 4;
        objects.push_back(new Car(pos, Car::C_SPEED, Direction(rand_direction)));
    }

    // Adding Bicycles
    for (int i = 0; i < bikes; i++) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        int rand_direction = rand() % 4;
        objects.push_back(new Bicycle(pos, Bicycle::B_SPEED, Direction(rand_direction)));
    }

    // Adding Parked Cars
    for (int i = 0; i < p_cars; i++) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        objects.push_back(new StationaryVehicle(pos));
    }

    // Adding Traffic Signs
    for (int i = 0; i < stop_signs; i++) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        objects.push_back(new TrafficSign('S', pos, "STOP"));
    }

    // Adding Traffic Lights
    for (int i = 0; i < t_lights; i++) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        int rand_color = rand() % 2;
        int rand_ticks = rand() % 9;
        if (rand_color == 0) {
            objects.push_back(new TrafficLight('R', pos, LightColor(rand_color), rand_ticks));
        }
        else if (rand_color == 1) {
            objects.push_back(new TrafficLight('Y', pos, LightColor(rand_color), rand_ticks));
        }
        else if (rand_color == 2) {
            objects.push_back(new TrafficLight('G', pos, LightColor(rand_color), rand_ticks));
        }
    }
}

// Grid World Destructor
GridWorld::~GridWorld() {
    for (int i = 0; i < getObjCount(); i++) {
        delete objects[i];
    }
}

vector <WorldObject*> GridWorld::getObjs() const {
    return objects;
}

int GridWorld::getObjCount() const {
    return objects.size();
}

void GridWorld::update() {
    for (int i = 0; i < getObjCount(); i++) {

        // Updating every object
        objects[i]->update();

        // Checking if a Moving Object has left the world
        Position pos = objects[i]->getPos();
        if (pos.getX() < 0 || pos.getX() >= dimX || pos.getY() < 0 || pos.getY() >= dimY) {
            ObjType type = objects[i]->getType();

            // if so, we delete it and add a new one
            delete objects[i];
            objects.erase(objects.begin() + i);
            i--;
            addObject(type);
        }        
    }
}

// Adds an object in case it left the world (Car or Bicycle)
void GridWorld::addObject(ObjType type) {
    if (type == CAR) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        int rand_direction = rand() % 4;
        objects.push_back(new Car(pos, Car::C_SPEED, Direction(rand_direction)));
    } else if (type == BIKE) {
        int rand_x = rand() % (dimX);
        int rand_y = rand() % (dimY);
        Position pos(rand_x, rand_y);
        int rand_direction = rand() % 4;
        objects.push_back(new Bicycle(pos, Bicycle::B_SPEED, Direction(rand_direction)));
    }
}

// Full world visualization
void GridWorld::visualization_full(const Position& car_pos) const {

    // Starting out with an empty map
    vector<vector<char>> map(dimX, vector<char>(dimY, '.'));

    // Adding top boarder of the map
    for (int i = 0; i < dimX + 2; i++) {
        cout << "X ";
    }
    cout << endl;

    // Adding all objects
    for (int i = 0; i < getObjCount(); i++) {
        int x = objects[i]->getPos().getX();
        int y = objects[i]->getPos().getY();

        // Checking if an object is out of bounds
        if (x >= 0 && x < dimX && y >= 0 && y < dimY) {
            map[x][y] = objects[i]->getGlyph();
        }
    }

    // Adding the self-driving car
    map[car_pos.getX()][car_pos.getY()] = '@';


    // Printing the entire map
    for (int j = dimY - 1; j >= 0; j--) {
        cout << "X ";   // adding left boarder
        for (int i = 0; i < dimX; i++) {
            cout << map[i][j] << " ";
        }
        cout << "X ";   // and right boarder
        cout << endl;
    }

    // Adding bottom boarder of the map
    for (int i = 0; i < dimX + 2; i++) {
        cout << "X ";
    }
    cout << endl;
}

// Partial world visualization (centered with radius 3)
void GridWorld::visualization_pov(const Position& car_pos) const {

    // Importing radius and diameter
    int radius = GridWorld::RADIUS;
    int diameter = 2*GridWorld::RADIUS + 1;

    // Starting out with an empty mini map
    vector<vector<char>> mini_map(diameter, vector<char>(diameter, '.'));

    // The car position is the center of the mini map
    int x0 = car_pos.getX();
    int y0 = car_pos.getY();

    // Adding out-of-bounds areas
    for (int i = 0; i < diameter; i++) {
        for (int j = 0; j < diameter; j++) {

            // checking if near-by coordinates are off limits
            int map_x = x0 - radius + i;
            int map_y = y0 - radius + j;

            // if so, we mark the areas with X's
            if (map_x < 0 || map_x >= dimX || map_y < 0 || map_y >= dimY) {
                mini_map[i][j] = 'X';
            }
        }
    }

    // Adding objects
    for (int i = 0; i < getObjCount(); i++) {

        // Checking if the object is close to the car
        int dx = objects[i]->getPos().getX() - x0;
        int dy = objects[i]->getPos().getY() - y0;
        
        if (abs(dx) <= radius && abs(dy) <= radius) {

            // if so, we calculate the map coordinates and
            // add the object inside the mini map
            int map_x = dx + radius;
            int map_y = dy + radius;
            mini_map[map_x][map_y] = objects[i]->getGlyph();
        }
    }

    // Adding the self-driving car in the center
    mini_map[radius][radius] = '@';

    // Printing the mini map
    for (int j = diameter - 1; j >= 0; j--) {
        for (int i= 0; i < diameter; i++) {
            cout << mini_map[i][j] << " ";
        }
        cout << endl;
    }
}