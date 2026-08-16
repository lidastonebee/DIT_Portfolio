#pragma once

#include <string>
#include "general.h"
#include "object.h"

using namespace std;

class SensorReading {
  public:
    SensorReading();
    ~SensorReading();
    
    void setType(ObjType Type);     // "set" functions
    void setDistance(int Distance);
    void setPos(const Position& Pos);
    void setObjectID(string ObjectID);
    void setHighConfidence(float HighConfidence);
    void setLowConfidence(float LowConfidence);
    void setSpeed(int Speed);
    void setDirection(Direction Direction);
    void setSignText(string SignText);
    void setTrafficLight(LightColor TrafficLight);

    ObjType getType() const;        // "get" functions
    int getDistance() const;
    Position getPos() const;
    string getObjectID() const;
    float getHighConfidence() const;
    float getLowConfidence() const;
    int getSpeed() const;
    Direction getDirection() const;
    string getSignText() const;
    LightColor getTrafficLight() const;

  private:
    ObjType type;
    int distance;
    Position pos;
    string objectID;
    float Highconfidence;
    float Lowconfidence;
    int speed;
    Direction direction;
    string signText;
    LightColor trafficLight;
};

class Sensor {
  public:
    Sensor(int s, float a);
    Sensor(const Sensor& s);
    virtual ~Sensor();

    virtual SensorReading scanObj(WorldObject* object, const Position& Pos, Direction Dir) const = 0;

  protected:
    int scope;
    float accuracy;
};

class LidarSensor : public Sensor {
  public:
    LidarSensor(float a);
    LidarSensor(const LidarSensor& ls);
    ~LidarSensor();

    SensorReading scanObj(WorldObject* object, const Position& Pos, Direction) const override;
};

class RadarSensor : public Sensor {
  public:
    RadarSensor(float a);
    RadarSensor(const RadarSensor& rs);
    ~RadarSensor();

    SensorReading scanObj(WorldObject* object, const Position& Pos, Direction Dir) const override;
};

class CameraSensor : public Sensor {
  public:
    CameraSensor(float a);
    CameraSensor(const CameraSensor& cs);
    ~CameraSensor();

    SensorReading scanObj(WorldObject* object, const Position& Pos, Direction Dir) const override;
};