#pragma once

#include <string>
#include <vector>
#include "general.h"

using namespace std;

class WorldObject {
  public:
    WorldObject(string i, char g, const Position& p);
    WorldObject(const WorldObject& wo);
    virtual ~WorldObject();

    void setGlyph(char g);          // "set" functions
    void setPos(const Position& p);

    string getID() const;           // "get" functions
    char getGlyph() const;
    Position getPos() const;
    ObjType getType() const;
    virtual int getSpeed() const;
    virtual Direction getDirection() const;
    virtual string getText() const;
    virtual LightColor getColor() const;

    virtual void update() = 0;

  protected:
    string ID;
    char glyph;   // useful for visualization
    Position pos;
};

class MovingObject : public WorldObject {
  public:
    MovingObject(char g, const Position& pos, int sp, Direction d);
    MovingObject(const MovingObject& mo);
    virtual ~MovingObject();

    int getSpeed() const override;  // "get" functions
    Direction getDirection() const override;

    virtual void update() = 0;

  protected:
    int speed;
    Direction direction;
};

class Car : public MovingObject {
  public:
    Car(const Position& pos, int sp, Direction d);
    Car(const Car& c);
    ~Car();

    void update() override;

    static const int C_SPEED = 2; // Car speed set to 2

  private:
    static int car_count;
};

class Bicycle : public MovingObject {
  public:
    Bicycle(const Position& pos, int sp, Direction d);
    Bicycle(const Bicycle& b);
    ~Bicycle();

    void update() override;

    static const int B_SPEED = 1; // Bicycle speed set to 1

  private:
    static int bicycle_count;
};

class StaticObject : public WorldObject {
  public:
    StaticObject(char g, const Position& pos);
    StaticObject(const StaticObject& so);
    virtual ~StaticObject();

    virtual void update() = 0;
};

class StationaryVehicle : public StaticObject {
  public:
    StationaryVehicle(const Position& pos);
    StationaryVehicle(const StationaryVehicle& sv);
    ~StationaryVehicle();

    void update() override;

  private:
    static int parked_count;
};

class TrafficSign : public StaticObject {
  public:
    TrafficSign(char g, const Position& pos, string i_t);
    TrafficSign(const TrafficSign& ts);
    ~TrafficSign();

    string getText() const override;  // "get" function

    void update() override;

  private:
    string informative_text;
    static int tr_sign_count;
};

class TrafficLight : public StaticObject {
  public:
    TrafficLight(char g, const Position& pos, LightColor col, int ticks);
    TrafficLight(const TrafficLight& tl);
    ~TrafficLight();
    
    LightColor getColor() const override; // "get" function

    void update() override;

  private:
    LightColor color;
    int number_of_ticks;  // internal traffic light "clock"
    static int tr_light_count;
};