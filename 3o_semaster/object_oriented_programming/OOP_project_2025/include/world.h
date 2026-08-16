#pragma once

#include <vector>
#include "general.h"
#include "object.h"

class GridWorld {
  public:
    GridWorld(int x, int y, int car, int bike, int p_car, int stop, int lights);
    ~GridWorld();

    vector <WorldObject*> getObjs() const; // "get" functions
    int getObjCount() const;

    void update();
    void addObject(ObjType type);

    void visualization_full(const Position& car_pos) const; // visualization functions
    void visualization_pov(const Position& car_pos) const;

    static const int RADIUS = 3;
    
  private:
    int dimX;
    int dimY;
    int cars;
    int bikes;
    int p_cars;
    int stop_signs;
    int t_lights;
    vector <WorldObject*> objects;
};