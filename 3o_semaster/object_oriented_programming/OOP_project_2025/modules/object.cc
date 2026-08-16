///////////////////////////////////////
///                                 ///
///   Implementation of object.h    ///
///                                 ///
///////////////////////////////////////


#include <iostream>
#include <string>
#include <vector>
#include "../include/general.h"

#include "../include/object.h"

using namespace std;

//////////////// World Object ////////////////

// World Object Constructor
WorldObject::WorldObject(string i, char g, const Position& p) : ID(i), glyph(g), pos(p) {}

// World Object Copy-Constructor
WorldObject::WorldObject(const WorldObject& wo) : ID(wo.ID), glyph(wo.glyph), pos(wo.pos) {}

// World Object Destructor
WorldObject::~WorldObject() {}

void WorldObject::setGlyph(char g) {
    glyph = g;
}

void WorldObject::setPos(const Position& p) {
    pos = p;
}

string WorldObject::getID() const {
    return ID;
}

char WorldObject::getGlyph() const {
    return glyph;
}

Position WorldObject::getPos() const {
    return pos;
}

ObjType WorldObject::getType() const {

    // Identifying an object
    // using its glyph
    if (glyph == 'C') {
        return CAR;
    } else if (glyph == 'B') {
        return BIKE;
    } else if (glyph == 'P') {
        return PARKED;
    } else if (glyph == 'S') {
        return SIGN;
    } else if (glyph == 'R' || glyph == 'Y' || glyph == 'G') {
        return LIGHT;
    } else {
        return UNKNOWN;
    }  
}

// Base case of speed
int WorldObject::getSpeed() const {
    return -1;
}

// Base case of direction
Direction WorldObject::getDirection() const {
    return NA_DIRECTION;
}

// Base case of sign text
string WorldObject::getText() const {
    return " ";
}

// Base case of traffic light color
LightColor WorldObject::getColor() const {
    return NA_COLOR;
}

//////////////// Moving Object ////////////////

// Moving Object Constructor
MovingObject::MovingObject(char g, const Position& pos, int sp, Direction d) : WorldObject(" ", g, pos), speed(sp), direction(d) {}

// Moving Object Copy-Constructor
MovingObject::MovingObject(const MovingObject& mo) : WorldObject(mo), speed(mo.speed), direction(mo.direction) {}

// Moving Object Destructor
MovingObject::~MovingObject() {}

int MovingObject::getSpeed() const {
    return speed;
}

Direction MovingObject::getDirection() const {
    return direction;
}

//////////////// Car ////////////////

int Car::car_count = 0;

// Car Constructor
Car::Car(const Position& pos, int sp, Direction d) : MovingObject('C', pos, sp, d) {

    // Constructing ID
    car_count++;
    ID = "CAR:" + to_string(car_count);
}

// Car Copy-Constructor
Car::Car(const Car& c) : MovingObject(c) {}

// Car Destructor
Car::~Car() {}

void Car::update() {

    // According to the direction of the vehicle,
    // we calculate the new position
    if (direction == UP) {
        pos.setY(pos.getY() + speed);
    } else if (direction == DOWN) {
        pos.setY(pos.getY() - speed);
    } else if (direction == RIGHT) {
        pos.setX(pos.getX() + speed);
    } else {
        pos.setX(pos.getX() - speed);
    }
}

//////////////// Bicycle ////////////////

int Bicycle::bicycle_count = 0;

// Bicycle Constructor
Bicycle::Bicycle(const Position& pos, int sp, Direction d) : MovingObject('B', pos, sp, d) {

    // Constructing ID
    bicycle_count++;
    ID = "BIKE:" + to_string(bicycle_count);
}

// Bicycle Copy-Constructor
Bicycle::Bicycle(const Bicycle& b) : MovingObject(b) {}

// Bicycle Destructor
Bicycle::~Bicycle() {}

void Bicycle::update() {

    // According to the direction of the vehicle,
    // we calculate the new position
    if (direction == UP) {
        pos.setY(pos.getY() + speed);
    } else if (direction == DOWN) {
        pos.setY(pos.getY() - speed);
    } else if (direction == RIGHT) {
        pos.setX(pos.getX() + speed);
    } else {
        pos.setX(pos.getX() - speed);
    }
}

//////////////// Static Object ////////////////

// Static Object Constructor
StaticObject::StaticObject(char g, const Position& pos) : WorldObject(" ", g, pos) {}

// Static Object Copy-Constructor
StaticObject::StaticObject(const StaticObject& so) : WorldObject(so) {}

// Static Object Destructor
StaticObject::~StaticObject() {}

//////////////// Stationary Vehicle ////////////////

int StationaryVehicle::parked_count = 0;

// Stationary Vehicle Constructor
StationaryVehicle::StationaryVehicle(const Position& pos) : StaticObject('P', pos) {

    // Constructing ID
    parked_count++;
    ID = "PARKED:" + to_string(parked_count);
}

// Stationary Vehicle Copy-Constructor
StationaryVehicle::StationaryVehicle(const StationaryVehicle& sv) : StaticObject(sv) {}

// Stationary Vehicle Destructor
StationaryVehicle::~StationaryVehicle() {}

// There is nothing to update here
void StationaryVehicle::update() {}

//////////////// Traffic Sign ////////////////

int TrafficSign::tr_sign_count = 0;

// Traffic Sign Constructor
TrafficSign::TrafficSign(char g, const Position& pos, string i_t) : StaticObject(g, pos), informative_text(i_t) {

    // Constructing ID
    tr_sign_count++;
    ID = "TRAFFIC_SIGN:" + to_string(tr_sign_count);
}

// Traffic Sign Copy-Constructor
TrafficSign::TrafficSign(const TrafficSign& ts) : StaticObject(ts) {}

// Traffic Sign Destructor
TrafficSign::~TrafficSign() {}

string TrafficSign::getText() const {
    return informative_text;
}

// There is nothing to update here
void TrafficSign::update() {}

//////////////// Traffic Light ////////////////

int TrafficLight::tr_light_count = 0;

// Traffic Light Constructor
TrafficLight::TrafficLight(char g, const Position& pos, LightColor col, int ticks) : StaticObject(g, pos), color(col), number_of_ticks(ticks) {

    // Constructing ID
    tr_light_count++;
    ID = "TRAFFIC_LIGHT:" + to_string(tr_light_count);
}

// Traffic Light Copy-Constructor
TrafficLight::TrafficLight(const TrafficLight& tl) : StaticObject(tl) {}

// Traffic Light Destructor
TrafficLight::~TrafficLight() {}

LightColor TrafficLight::getColor() const {
    return color;
}

void TrafficLight::update() {

    // According to the internal "clock",
    // we calculate the correct light color
    number_of_ticks++;
    if (number_of_ticks >= 4 && color == RED) {      // stays red for 4 ticks,
        color = GREEN;
        glyph = 'G';
        number_of_ticks = 0;
    } else if (number_of_ticks >= 8 && color == GREEN) {    // green for 8 ticks
        color = YELLOW;
        glyph = 'Y';
        number_of_ticks = 0;
    } else if (number_of_ticks >= 2 && color == YELLOW) {   // and yellow for 2 ticks
        color = RED;
        glyph = 'R';
        number_of_ticks = 0;
    }
}