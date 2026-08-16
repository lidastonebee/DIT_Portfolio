///////////////////////////////////////
///                                 ///
///   Implementation of sensor.h    ///
///                                 ///
///////////////////////////////////////

#include <iostream>
#include <vector>
#include "../include/object.h"

#include "../include/sensor.h"

using namespace std;

//////////////// Sensor Reading //////////////

// Sensor Reading Default-Constructor
SensorReading::SensorReading() : type(NA_OBJECT), distance(-1), pos(-1, -1), objectID(" "), Highconfidence(-1.0), Lowconfidence(-1.0), speed(-1), direction(NA_DIRECTION), signText(" "), trafficLight(NA_COLOR) {}

SensorReading::~SensorReading() {}

void SensorReading::setType(ObjType Type) {
    type = Type;
}

void SensorReading::setDistance(int Distance) {
    distance = Distance;
}

void SensorReading::setPos(const Position& Pos) {
    pos = Pos;
}

void SensorReading::setObjectID(string ObjectID) {
    objectID = ObjectID;
}

void SensorReading::setHighConfidence(float HighConfidence) {
    Highconfidence = HighConfidence;
}

void SensorReading::setLowConfidence(float LowConfidence) {
    Lowconfidence = LowConfidence;
}

void SensorReading::setSpeed(int Speed) {
    speed = Speed;
}

void SensorReading::setDirection(Direction Direction) {
    direction = Direction;
}

void SensorReading::setSignText(string SignText) {
    signText = SignText;
}

void SensorReading::setTrafficLight(LightColor TrafficLight) {
    trafficLight = TrafficLight;
}

ObjType SensorReading::getType() const {
    return type;
}

int SensorReading::getDistance() const {
    return distance;
}

Position SensorReading::getPos() const {
    return pos;
}

string SensorReading::getObjectID() const {
    return objectID;
}

float SensorReading::getHighConfidence() const {
    return Highconfidence;
}

float SensorReading::getLowConfidence() const {
    return Lowconfidence;
}

int SensorReading::getSpeed() const {
    return speed;
}

Direction SensorReading::getDirection() const {
    return direction;
}

string SensorReading::getSignText() const {
    return signText;
}

LightColor SensorReading::getTrafficLight() const {
    return trafficLight;
}


//////////////// Sensor ////////////////

// Sensor Constructor
Sensor::Sensor(int s, float a) : scope(s), accuracy(a) {}

// Sensor Copy-Constructor
Sensor::Sensor(const Sensor& s) : scope(s.scope), accuracy(s.accuracy) {}

// Sensor Destructor
Sensor::~Sensor() {}

//////////////// Lidar Sensor ////////////////

// Lidar Sensor Constructor
LidarSensor::LidarSensor(float a) : Sensor(9, a) {}

// Lidar Sensor Copy-Constructor
LidarSensor::LidarSensor(const LidarSensor& ls) : Sensor(ls) {}

// Lidar Sensor Destructor
LidarSensor::~LidarSensor() {}

// Lidar Scan Object Function
SensorReading LidarSensor::scanObj(WorldObject* object, const Position& Pos, Direction) const {
    SensorReading result;
    float highconf, lowconf;

    // Current position of the object   
    Position cur = object->getPos();

    // Calculation of distance between self-driving car and object
    int x_diff = cur.difX(Pos);
    int y_diff = cur.difY(Pos);

    // Check if it is within the sensor's range
    if (x_diff <= scope/2 && y_diff <= scope/2) {
        int dist = cur.ManhattanDistance(Pos);
        result.setDistance(dist);
        result.setType(object->getType());

        // Accuracy: Excellent for sensor type, excellent for distance, moderate for classification, noise 0.05
        highconf = (accuracy + 99.0/100.0 + 87.0/100.0 + 5.0/100.0) / 4.0;
        lowconf = (accuracy + 99.0/100.0 + 87.0/100.0 - 5.0/100.0) / 4.0;
        result.setHighConfidence(highconf);
        result.setLowConfidence(lowconf);            
    }

    return result;
}

//////////////// Radar Sensor ////////////////

// Radar Sensor Constructor
RadarSensor::RadarSensor(float a) : Sensor(12, a) {}

// Radar Sensor Copy-Constructor
RadarSensor::RadarSensor(const RadarSensor& rs) : Sensor(rs) {}

// Radar Sensor Destructor
RadarSensor::~RadarSensor() {}

// Radar Scan Object Function
SensorReading RadarSensor::scanObj(WorldObject* object, const Position& Pos, Direction Dir) const {
    SensorReading result;
    float highconf, lowconf;
    Position cur = object->getPos();
    int curX = cur.getX();
    int curY = cur.getY();
    int carX = Pos.getX();
    int carY = Pos.getY();

    // Calculation of distance between self-driving car and object
    int x_diff = cur.difX(Pos);
    int y_diff = cur.difY(Pos);

    // Check if it is within the sensor's range
    if (x_diff <= scope && y_diff <= scope) {

        // This time we are also interested in the orientation of the autocar
        if ((curX < carX && Dir == LEFT) ||
            (curX > carX && Dir == RIGHT) ||
            (curY > carY && Dir == UP) ||
            (curY < carY && Dir == DOWN)) {

            // Accepts only cars and bikes
            if (object->getType() == CAR || object->getType() == BIKE) {
                int dist = cur.ManhattanDistance(Pos);
                result.setDistance(dist);
                result.setSpeed(object->getSpeed());
                result.setDirection(object->getDirection());

                // Accuracy: Excellent for sensor type, high for distance, high for classification, noise 0.05
                highconf = (accuracy + 95.0/100.0 + 95.0/100.0 + 5.0/100.0) / 4.0;
                lowconf = (accuracy + 95.0/100.0 + 95.0/100.0 - 5.0/100.0) / 4.0;
                result.setHighConfidence(highconf);
                result.setLowConfidence(lowconf);
            }
        }
    }

    return result;
}

//////////////// Camera Sensor ////////////////

// Camera Sensor Constructor
CameraSensor::CameraSensor(float a) : Sensor(7, a) {}

// Camera Sensor Copy-Constructor
CameraSensor::CameraSensor(const CameraSensor& cs) : Sensor(cs) {}

// Camera Destructor
CameraSensor::~CameraSensor() {}

// Camera Scan Object Function
SensorReading CameraSensor::scanObj(WorldObject* object, const Position& Pos, Direction Dir) const {
    SensorReading result;
    float highconf, lowconf;
    Position cur = object->getPos();

    // Calculation of distance between self-driving car and object
    int x_diff = cur.difX(Pos);
    int y_diff = cur.difY(Pos);

    // Check if it is within the sensor's range
    // Here we check an entire 7x7 square in the direction of the self-driving car
    if ((Dir == UP && y_diff >= 1 && y_diff <= scope+1 && x_diff <= scope/2) ||
        (Dir == DOWN && y_diff >= 1 && y_diff <= scope+1 && x_diff <= scope/2) ||
        (Dir == RIGHT && x_diff >= 1 && x_diff <= scope+1 && y_diff <= scope/2) ||
        (Dir == LEFT && x_diff >= 1 && x_diff <= scope+1 && y_diff <= scope/2) ) {  
        int dist = cur.ManhattanDistance(Pos);
        result.setDistance(dist);
        result.setPos(cur);
        result.setType(object->getType());
        result.setObjectID(object->getID());result.setDistance(dist);
        result.setSpeed(object->getSpeed());
        if (object->getType() == CAR || object->getType() == BIKE) {
            result.setDistance(dist);
            result.setSpeed(object->getSpeed());
        } else if (object->getType() == SIGN){
            result.setSignText(object->getText());
        } else if (object->getType() == LIGHT) {
            result.setTrafficLight(object->getColor());
        }
        
        // Accuracy: High for sensor type, moderate for distance, high for classification, noise 0.05
        highconf = (accuracy + 87.0/100.0 + 95.0/100.0 + 5.0/100.0) / 4.0;
        lowconf = (accuracy + 87.0/100.0 + 95.0/100.0 - 5.0/100.0) / 4.0;
        result.setHighConfidence(highconf);
        result.setLowConfidence(lowconf);          
    }

    return result;
}