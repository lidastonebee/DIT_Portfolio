///////////////////////////////////////
///                                 ///
///   Implementation of general.h   ///
///                                 ///
///////////////////////////////////////


#include <iostream>

#include "../include/general.h"

using namespace std;

// Position Constructor
Position::Position(int x_val, int y_val) : x(x_val), y(y_val) {}

// Position Copy-Constructor
Position::Position(const Position& pos) : x(pos.x), y(pos.y) {}

// Position assignment operator
Position& Position::operator=(const Position& other) {
    if (this != &other) {
        x = other.x;
        y = other.y;
    }
    return *this;
}

// Position Destructor
Position::~Position() {}

void Position::setX(int val) {
    x = val;
}

void Position::setY(int val) {
    y = val;
}

int Position::getX() const {
    return x;
}

int Position::getY() const {
    return y;
}

// Returns the Manhattan Distance between two positions
int Position::ManhattanDistance(Position other) const {
    int x, y;
    x = other.x - this->x;
    y = other.y - this->y;
    return abs(x) + abs(y);
}

// Returns the horizontal distance of two positions
int Position::difX(Position other) const {
    int x;
    x = other.x - this->x;
    return abs(x);
}

// Returns the vertical distance of two positions
int Position::difY(Position other) const {
    int y;
    y = other.y - this->y;
    return abs(y);
}