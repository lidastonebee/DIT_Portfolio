#pragma once

class Position {
  public:
    Position(int x_val, int y_val);
    Position(const Position& pos);
    Position& operator=(const Position& other);
    ~Position();

    void setX(int val); // "set" functions
    void setY(int val);

    int getX() const;   // "get" functions
    int getY() const;

    int ManhattanDistance(Position other) const; // distance functions
    int difX(Position other) const;
    int difY(Position other) const;

  private:
    int x;  // horizontal coordinate
    int y;  // vertical coordinate
};

// Self-Driving Car speed states
enum CarSpeed {
    STOPPED,
    HALF_SPEED,
    FULL_SPEED,
    NA_SPEED
};

// Moving Object and Self-Driving Car direction states
enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT,
    NA_DIRECTION
};

// Traffic Light color states
enum LightColor {
    RED,
    YELLOW,
    GREEN,
    NA_COLOR
};

// Types of objects
enum ObjType {
    CAR,
    BIKE,
    PARKED,
    SIGN,
    LIGHT,
    UNKNOWN,
    NA_OBJECT
};

// Types of Navigation System decisions
enum Nav_Decision {
    STOP,
    SLOW_DOWN,
    GO_SLOW,
    GO,
    TURN_LEFT,
    TURN_RIGHT
};