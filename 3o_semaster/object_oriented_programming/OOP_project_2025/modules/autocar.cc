///////////////////////////////////////
///                                 ///
///   Implementation of autocar.h   ///
///                                 ///
///////////////////////////////////////

#include <iostream>
#include "../include/general.h"
#include "../include/object.h"
#include "../include/world.h"
#include "../include/sensor.h"

#include "../include/autocar.h"

using namespace std;

//////////////// Sensor Fusion Engine ////////////////

// Sensor Fusion Engine Constructor
SensorFusionEngine::SensorFusionEngine(float minConf) : minConfidenceThreshold(minConf) {}

// Sensor Fusion Engine Destructor
SensorFusionEngine::~SensorFusionEngine() {}

// Sensor Fusion function for fusing all the data from
// all the different SensorReadings into the final accurate SensorReading
vector<SensorReading> SensorFusionEngine::fuseSensorData(const vector<vector<SensorReading>>& ReasultOfSenRead, int size_sensors, int size_objects) {
    vector<SensorReading> finalresult;

    // For every object (with different ID)
    for (int j = 0; j < size_objects; j++) {
        
        // Temporary variables for object j
        // for calculating the weighted average
        float sumWeightedDistance = 0.0; // Numerator for the weighted average of distance
        float sumWeightedSpeed = 0.0; // Numerator for the weighted average of speed
        float sumWeightsDist = 0.0; // Denominator for the weighted average of distance
        float sumWeightsSpeed = 0.0; // Denominator for the weighted average of speed
        
        float totalHighConf = 0.0;
        float totalLowConf = 0.0;
        int validSensorsCount = 0;

        // Temporary SensorReading for storing the final results
        SensorReading fusedObject;

        // Flag for detecting object from at least one sensor
        bool objectDetected = false;

        for (int i = 0; i < size_sensors; i++) {
            SensorReading currentReading = ReasultOfSenRead[i][j];

            // If the sensor does not detect an object, continue
            if (currentReading.getType() == NA_OBJECT) {
                continue; 
            }

            // Calculation of average confidence
            float weight = (currentReading.getHighConfidence() + currentReading.getLowConfidence()) / 2.0;

            // Threshold check
            // If it is below the threshold and not a bike, ignore it
            if (weight < minConfidenceThreshold && currentReading.getType() != BIKE) {
                continue; 
            }

            // At this point, we have detected a valid object
            objectDetected = true;
            validSensorsCount++;

            // Weighted Average for Distance (All sensors)
            sumWeightedDistance += currentReading.getDistance() * weight;
            sumWeightsDist += weight;

            // Weighted Average for Speed (Only Radar & Camera)
            float speed = currentReading.getSpeed();

            // Check if speed exists
            if (speed != NA_SPEED) { 
                 sumWeightedSpeed += speed * weight;
                 sumWeightsSpeed += weight;
            }

            // Assignment of remaining values (Type, Text, Light)
            // Here we cannot use average. We will keep the value from the sensor 
            // with the highest confidence.
            fusedObject.setType(currentReading.getType());
            fusedObject.setObjectID(currentReading.getObjectID());
            fusedObject.setPos(currentReading.getPos()); // Position
            
            // The camera has better confidence for text/lights
            if (currentReading.getType() == SIGN && !currentReading.getSignText().empty()) {
                fusedObject.setSignText(currentReading.getSignText());
            }
            if (currentReading.getType() == LIGHT) {
                fusedObject.setTrafficLight(currentReading.getTrafficLight());
            }
            
            // Sum of confidences for the final average
            totalHighConf += currentReading.getHighConfidence();
            totalLowConf += currentReading.getLowConfidence();
        }

        // Final calculations for object j
        if (objectDetected) {

            // Weighted Average for Distance
            if (sumWeightsDist > 0) {
                fusedObject.setDistance(sumWeightedDistance / sumWeightsDist);
            }

            // Weighted Average for Speed
            if (sumWeightsSpeed > 0) {
                fusedObject.setSpeed(sumWeightedSpeed / sumWeightsSpeed);
            }
            
            // Average confidence (simple average of valid sensors)
            fusedObject.setHighConfidence(totalHighConf / validSensorsCount);
            fusedObject.setLowConfidence(totalLowConf / validSensorsCount);
            
            // Add to the results list
            finalresult.push_back(fusedObject);
        }
    }
    
    return finalresult;
}

//////////////// Navigation System ////////////////

// Navigation System Constructor
NavigationSystem::NavigationSystem(const vector <Position>& targts, float minConf) : targets(targts), engine(minConf) {}

// Navigation System Destructor
NavigationSystem::~NavigationSystem() {}

Position NavigationSystem::getTarget(int index) const {
    return targets[index];
}

int NavigationSystem::getTargetCount() const {
    return targets.size();
}

void NavigationSystem::setReadings(const vector <vector <SensorReading>>& readings) {
    this->readings = readings;
}

// The decision made by the navigation system
// gives priority to the different hazards (cars
// traffic lights ect.) and secondly to the
// targets the car needs to drive at.
Nav_Decision NavigationSystem::makeDecision(int sensors, int objects, const Position& car_pos, Direction car_dir) {

    //////// Checks for hazards ////////

    vector <SensorReading> fused = engine.fuseSensorData(readings, sensors, objects);

    for (int i = 0; i < (int)fused.size(); i++) {

        // If nothing was scanned, we move one
        if (fused[i].getType() == NA_OBJECT) {
            continue;
        }

        // Checking if another vehicle is close (if so, we must stop)
        if ((fused[i].getType() == CAR || fused[i].getType() == BIKE) && fused[i].getDistance() <= 2) {
            return SLOW_DOWN;
        }

        // Traffic Light check (we must stop for RED or slow down for YELLOW)
        if (fused[i].getType() == LIGHT && fused[i].getDistance() <= 3) {
            if (fused[i].getTrafficLight() == RED) {
                return STOP;
            } else if (fused[i].getTrafficLight() == YELLOW) {
                return SLOW_DOWN;
            }
        }

        // STOP check (we must stop)
        if (fused[i].getType() == SIGN && fused[i].getSignText() == "STOP") {
            return STOP;
        }        
    }

    //////// Driving towards the targets ////////

    // If we have visited all targets, we stop
    if (targets.empty()) {
        return STOP;
    }

    // We start we with the first target in 
    // the vector and calculate the distances
    // between the car and the target
    Position cur_target = targets.front();
    int dx = cur_target.getX() - car_pos.getX();
    int dy = cur_target.getY() - car_pos.getY();

    // If the distances are 0, we made it to the target
    // we erase it and move on to the next
    if (dx == 0 && dy == 0) {
        targets.erase(targets.begin());
        return STOP;
    }

    // If not, we go to the correct horizontal coordinate
    // and then to the correct vertical coordinate

    // First we turn to the correct direction
    if (dx > 0) {

        // Case we want to face RIGHT
        if (car_dir == UP || car_dir == LEFT) {
            return TURN_RIGHT;
        } else if (car_dir == DOWN) {
            return TURN_LEFT;
        }
    } else if (dx < 0) {

        // Case we want to face LEFT
        if (car_dir == UP || car_dir == RIGHT) {
            return TURN_LEFT;
        } else if (car_dir == DOWN) {
            return TURN_RIGHT;
        }
    } else if (dy > 0) {

        // Case we want to face UP
        if (car_dir == RIGHT || car_dir == DOWN) {
            return TURN_LEFT;
        } else if (car_dir == LEFT) {
            return TURN_RIGHT;
        }            
    } else if (dy < 0) {

        // Case we want to face DOWN
        if (car_dir == RIGHT || car_dir == UP) {
            return TURN_RIGHT;
        } else if (car_dir == LEFT) {
            return TURN_LEFT;
        }            
    }

    // If we approach the correct horizontal
    // coordinate, we go slow so we don't overshoot
    if (abs(dx) <= 2 && dx != 0) {
        return GO_SLOW;
    }

    // If we approach the correct vertical
    // coordinate, we go slow so we don't overshoot
    if (abs(dy) <= 2) {
        return GO_SLOW;
    }

    // If we are still far from the current target
    // and there are no hazards, we go fast
    return GO;
}

//////////////// Self Driving Car ////////////////

// Self-Driving Car Constructor
SelfDrivingCar::SelfDrivingCar(int x, int y, Direction d, CarSpeed s, const vector<Position>& targets, float minConf) : pos(x, y), dir(d), speed(s), nav(targets, minConf) {

    // Constructing sensors
    sensors.push_back(new LidarSensor(0.99));
    sensors.push_back(new RadarSensor(0.95));
    sensors.push_back(new CameraSensor(0.95));
}

// Self-Driving Car Destructor
SelfDrivingCar::~SelfDrivingCar() {
    for (int i = 0; i < getSensorCount(); i++) {
        delete sensors[i];
    }
}

Position SelfDrivingCar::getPos() const {
    return pos;
}

Direction SelfDrivingCar::getDir() const {
    return dir;
}

int SelfDrivingCar::getSensorCount() const {
    return sensors.size();
}

// Increasing speed
void SelfDrivingCar::accelerate() {

    // We update the car's speed
    if (speed == STOPPED) {
        speed = HALF_SPEED;
    } else if (speed == HALF_SPEED) {
        speed = FULL_SPEED;
    }
}

// Decreasing speed
void SelfDrivingCar::decelerate() {

    // We update the car's speed
    if (speed == FULL_SPEED) {
        speed = HALF_SPEED;
    } else if (speed == HALF_SPEED) {
        speed = STOPPED;
    }
}

// Turning (LEFT or RIGHT)
void SelfDrivingCar::turn(Direction direction) {

    // The turn is executed according to the
    // direction the car is facing at and the
    // direction we want to turn (left or right)
    if (dir == UP) {
        if (direction == RIGHT) {
            dir = RIGHT;
        } else {
            dir = LEFT;
        }
    } else if (dir == DOWN) {
        if (direction == RIGHT) {
            dir = LEFT;
        } else {
            dir = RIGHT;
        }
    } else if (dir == RIGHT) {
        if (direction == RIGHT) {
            dir = DOWN;
        } else {
            dir = UP;
        }
    } else {
        if (direction == RIGHT) {
            dir = UP;
        } else {
            dir = DOWN;
        }
    }
}

// Moving the self-driving car
void SelfDrivingCar::move() {

    // We update the position of the car
    // according the speed and the direction
    //
    // one space for HALF_SPEED
    // two spaces for FULL_SPEED
    if (speed == HALF_SPEED) {
        if (dir == UP) {
            pos.setY(pos.getY()+1);
        } else if (dir == DOWN) {
            pos.setY(pos.getY()-1);
        } else if (dir == RIGHT) {
            pos.setX(pos.getX()+1);
        } else {
            pos.setX(pos.getX()-1);
        }
    } else if (speed == FULL_SPEED) {
        if (dir == UP) {
            pos.setY(pos.getY()+2);
        } else if (dir == DOWN) {
            pos.setY(pos.getY()-2);
        } else if (dir == RIGHT) {
            pos.setX(pos.getX()+2);
        } else {
            pos.setX(pos.getX()-2);
        }  
    }
}

// Prints the targets of the GPS at the start of the simulation
void SelfDrivingCar::printTargets() const {
    cout << "\nTotal targets: " << nav.getTargetCount() << endl;
    for (int i = 0; i < nav.getTargetCount(); i++) {
        cout << "Target " << i+1 << ": (" << nav.getTarget(i).getX() << "," << nav.getTarget(i).getY() << ")" << endl;
    }
}

// Prints the current target and current position of
// the self-driving car on every tick
//
// - If the current target has been achieved, a message is printed
//
// - If all targets have been achieved, a message is printed
void SelfDrivingCar::printInfo() const {

    // Case where all targets have been achieved
    if (isFinished()) {
        cout << "No more targets to be achieved. Simulation ending..." << endl;
        return;
    }

    // counter to keep track of the target number
    static int target_count = 1;

    // current target
    Position target = nav.getTarget(0);
    cout << "Driving to: (" << target.getX() << "," << target.getY() << ")" << endl;
    cout << "Current Location: (" << pos.getX() << "," << pos.getY() << ")" << endl;

    // Case where the current target has been achieved
    if (target.getX() == pos.getX() && target.getY() == pos.getY()) {
        cout << "Target " << target_count << " has been achieved!" << endl;
        target_count++;
    }
}

// Prints the amount of targets that were achieved
// during the simulation and simulation result
//
// - If all targets have been achieved, a message is printed
// - If all ticks have been done, a message is printed
void SelfDrivingCar::printSummary(int total_targets) const {
    cout << "\nSimulation Summary: " << endl;
    cout << "Targets achieved: " << total_targets-nav.getTargetCount() << "/" << total_targets << endl;
    if (nav.getTargetCount() == 0) {
        cout << "Simulation finished due to all targets being achieved." << endl;
    } else {
        cout << "Simulation finished due to all ticks being done." << endl; 
    }
}

// Check if the self-driving car has left the world
bool SelfDrivingCar::isOutOfBounds(int maxX, int maxY) const {
    if (pos.getX() < 0 || pos.getX() >= maxX || pos.getY() < 0 || pos.getY() >= maxY) {
        return true;
    } else {
        return false;
    }
}

// Check if the self-driving car has achieved all targets
bool SelfDrivingCar::isFinished() const {
    if (nav.getTargetCount() == 0) {
        return true;
    } else {
        return false;
    }
}

// Collecting all data for all the objects
vector <vector <SensorReading>> SelfDrivingCar::collectSensorData(const GridWorld& world) {
    vector <vector <SensorReading>> s_readings(sensors.size());
    vector <WorldObject*> objects = world.getObjs();

    // We scan every object with every sensor
    // and add its reading into a vector
    for (int i = 0; i < getSensorCount(); i++) {
        for (int j = 0; j < world.getObjCount(); j++) {
            SensorReading reading = sensors[i]->scanObj(objects[j], pos, dir);
            s_readings[i].push_back(reading);
        }  
    }
    return s_readings;
}

// Updating the navigation system and receiving
// a decision for the self-driving car
Nav_Decision SelfDrivingCar::syncNavigationSystem(const vector <vector <SensorReading>>& readings, int sensors, int objects, const Position& car_pos, Direction carDir) {
    nav.setReadings(readings);
    return nav.makeDecision(sensors, objects, car_pos, carDir);
}

// Executing the decision the navigation system made
void SelfDrivingCar::executeMovement(Nav_Decision decision) {

    // According to the navigation system's
    // decision, we update the speed and move
    // or turn the self-driving car
    if (decision == STOP) {
        speed = STOPPED;
    } else if (decision == SLOW_DOWN) {
        decelerate();
        move();
    } else if (decision == GO_SLOW) {
        speed = HALF_SPEED;
        move();
    } else if (decision == GO) {
        accelerate();
        move();
    } else if (decision == TURN_LEFT) {
        turn(LEFT);
    } else {
        turn(RIGHT);
    }
}