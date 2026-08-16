#pragma once

#include <vector>
#include "object.h"
#include "world.h"
#include "sensor.h"

using namespace std;

class SensorFusionEngine {
  public:
    SensorFusionEngine(float minConf);
    ~SensorFusionEngine();

    vector <SensorReading> fuseSensorData(const vector <vector <SensorReading>>& ReasultOfSenRead, int size_sensors, int size_objects);

  private:
    float minConfidenceThreshold;
};

class NavigationSystem {
  public:
    NavigationSystem(const vector <Position>& targets, float minConf);
    ~NavigationSystem();

    Position getTarget(int index) const;  // "get" functions
    int getTargetCount() const;

    void setReadings(const vector <vector <SensorReading>>& readings);
    Nav_Decision makeDecision(int sensors, int objects, const Position& car_pos, Direction carDir);

  private:
    vector <Position> targets;
    vector <vector <SensorReading>> readings;
    SensorFusionEngine engine;
};

class SelfDrivingCar {
  public:
    SelfDrivingCar(int x, int y, Direction d, CarSpeed s, const vector<Position>& targets, float minConf);
    ~SelfDrivingCar();

    Position getPos() const;  // "get" functions
    Direction getDir() const;
    int getSensorCount() const;

    void accelerate();    // movement functions
    void decelerate();
    void turn(Direction dir);
    void move();

    void printTargets() const;  // print functions
    void printInfo() const;
    void printSummary(int total_targets) const;

    bool isOutOfBounds(int maxX, int maxY) const; // check functions
    bool isFinished() const;

    vector <vector <SensorReading>> collectSensorData(const GridWorld& world);
    Nav_Decision syncNavigationSystem(const vector <vector <SensorReading>>& readings, int sensors, int objects, const Position& car_pos, Direction carDir);
    void executeMovement(Nav_Decision decision);

  private:
    Position pos;
    Direction dir;
    CarSpeed speed;
    vector <Sensor*> sensors;
    NavigationSystem nav;
};