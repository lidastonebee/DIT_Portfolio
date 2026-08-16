[//]: <> (Note: VSCode and text formatting were used when writting this README.md file. For better experience, please use the preview feature of VSCode)

# Self-Driving Car Simulation

This project simulates a self-driving car that tries to drive to different GPS targets located inside a grid world. The self-driving car safely drives to those targets, while also following the traffic rules and also avoiding various hazards, such as other moving cars and bicycles.

This project is written in C++ and demonstrates the core principles of an Object-Oriented Programming language, such as <u>Encapsulation</u>, <u>Data Abstraction</u>, <u>Inheritance</u> and <u>Polymorphism</u>.

## 0. Chapters

0. [Chapters](#0-chapters)
1. [Personal Information](#1-personal-information)
2. [Compilation](#2-compilation)
3. [Usage](#3-usage)
4. [Documentation - Technical Details](#4-documentation---technical-details)
    
    I. [Architecture](#i-architecture) \
    II. [The Logic](#ii-the-logic) \
    III. [Printing on the Command Line](#iii-printing-on-the-command-line) \
    IV. [The Simulation](#iv-the-simulation)

## 1. Personal Information

<u>Full Name (AM):</u> \
Iasonas Baltas (sdi2400135) \
Amaryllis Papoutsa (sdi2400159)

## 2. Compilation

Run this command to compile the program:

```echo
g++ -Wall -Wextra -Wpedantic -O2 modules/general.cc modules/object.cc modules/world.cc modules/sensor.cc modules/autocar.cc project.cc -o oopproj_2025
```

## 3. Usage

Run the program as:

```echo
./oopproj_2025 --gps 0 1 3 3 20 29
```

This is the simplest way to run the program, by only giving the GPS target-positions. However, you can play around with the different parameters of the simulation, such as the number of cars, traffic lights, even ticks and the seed! For more info, run the following command:

```echo
./oopproj_2025 --help
```

## 4. Documentation - Technical Details

### <u>I. Architecture</u>

This project is split into 11 files, 5 header files, 5 implementation files and 1 with the main simulation.

The 5 header files, namely `general.h`, `object.h`, `world.h`, `sensor.h` and `autocar.h` along with the 5 implementation files, `general.cc`, `object.cc`, `world.cc`, `sensor.cc` and `autocar.cc` include all the different classes and the methods that can be applied to them which are used during the main simulation, `project.cc`. Let's take a look at all the new classes that were implemented for this project.

### i) `general.h`

Starting with the `general.h` header file, we have the class that is mostly used throughout the entire project, that being the `Position`:

```cc
class Position {
  public:
    Position(int x_val, int y_val);
    Position(const Position& pos);
    Position& operator=(const Position& other);
    ~Position();

    void setX(int val);
    void setY(int val);

    int getX() const;
    int getY() const;

    int ManhattanDistance(Position other) const;
    int difX(Position other) const;
    int difY(Position other) const;

  private:
    int x;
    int y;
};
```

This class is used everywhere since it is the way all objects' positions are represented in the grid world. Also, using these positions, we calculate distances for scanning various objects and it is essential for this project.

Also, in this header file, you can find various `enum`s that were implemented for representing data:

```cc
// Two examples of enums inside the general.h file

enum CarSpeed {
    STOPPED,
    HALF_SPEED,
    FULL_SPEED,
    NA_SPEED
};

enum Direction {
    UP,
    RIGHT,
    DOWN,
    LEFT,
    NA_DIRECTION
};

...
```

Directions, traffic light colors, navigation system decisions and more are represented using these enums.

### ii) `object.h`

The `object.h` file consists of all the other objects except for the self-driving car that co-exist inside the grid world.

Starting with the `abstract` classes, we have the super-class `WorldObject` and sub-classes `MovingObject` and `StaticObject`:

```cc
class WorldObject {
  public:
    WorldObject(string i, char g, const Position& p);
    WorldObject(const WorldObject& wo);
    virtual ~WorldObject();

    void setGlyph(char g);
    void setPos(const Position& p);

    string getID() const;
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
    char glyph;
    Position pos;
};

class MovingObject : public WorldObject {
  public:
    MovingObject(char g, const Position& pos, int sp, Direction d);
    MovingObject(const MovingObject& mo);
    virtual ~MovingObject();

    int getSpeed() const override;
    Direction getDirection() const override;

    virtual void update() = 0;

  protected:
    int speed;
    Direction direction;
};

class StaticObject : public WorldObject {
  public:
    StaticObject(char g, const Position& pos);
    StaticObject(const StaticObject& so);
    virtual ~StaticObject();

    virtual void update() = 0;
};
```

Every object has an ID (for sensor scanning), a glyph (for visualization) and a position. The moving objects have an additional speed and direction.

All these classes are <u>abstract</u> since they are generalized categories of actual objects that can be found in the grid world. Also, being abstract means that we can handle these objects via pointers! (More on that later)

Now, there are two moving objects that can be found, `Car`s and `Bicycle`s:

```cc
class Car : public MovingObject {
  public:
    Car(const Position& pos, int sp, Direction d);
    Car(const Car& c);
    ~Car();

    void update() override;

    static const int C_SPEED = 2;

  private:
    static int car_count;
};

class Bicycle : public MovingObject {
  public:
    Bicycle(const Position& pos, int sp, Direction d);
    Bicycle(const Bicycle& b);
    ~Bicycle();

    void update() override;

    static const int B_SPEED = 1;

  private:
    static int bicycle_count;
};
```

Now, here you may notice there are `static const` speeds for each of the two vehicles. For this project, we have set the car speed to 2 and the bike speed to 1. These objects, as their type suggest, move around the map and the self-driving car needs to avoid these hazards.

On the other hand, we have three types of static objects, `StationaryVehicle`s, `TrafficSign`s and `TrafficLight`s:

```cc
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

    string getText() const override;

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
    
    LightColor getColor() const override;

    void update() override;

  private:
    LightColor color;
    int number_of_ticks;
    static int tr_light_count;
};
```

Now, each of these classes have their own special data (text for the signs, light color for the traffic lights etc.) and the self-driving car needs to follow the rules of traffic, meaning stopping on STOP signs or at a red light. These objects do not change position.

You may notice that all objects also have a `static` counter. This counter is used while constructing the ID of an object, which is later used from the sensors while scanning the grid world.

### iii) `world.h`

Having introduced all the various objects, it is time to introduce the `GridWorld` class that holds all of the objects:

```cc
class GridWorld {
  public:
    GridWorld(int x, int y, int car, int bike, int p_car, int stop, int lights);
    ~GridWorld();

    vector <WorldObject*> getObjs() const;
    int getObjCount() const;

    void update();
    void addObject(ObjType type);

    void visualization_full(const Position& car_pos) const;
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
```

The grid world, consists of the dimensions of the world, all the numbers of each type of object we have inside the world as well as the objects themselves. And as previously mentioned, we can handle these objects via `WorldObject` pointers, since the class is abstract!

The grid world is also helpful when it comes to updating the position and state of all the objects as well as visualizing the world at the start and finish of the simulation as well as the world around the self-driving car on every tick.

You may notice that there is a `static const` radius for the grid world. This radius is used in the partial visualization. For this project, we set the partial visualization as a centered visualization around the self-driving car with a radius of 3.

### iv) `sensor.h`

Now that we have fully discussed how the objects are represented and held inside the grid world, it's time to see how the self-driving car is represented, starting with its sensors!

Once again, we have an `abstract` `Sensor` class, as well as three types of sensors, namely the `LidarSensor`, the `RadarSensor` and the `CameraSensor`:

```cc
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
```

Each sensor has a scope and accuracy. These three sensors are pretty different from each other. The Lidar sensor has a 9x9 square scope around the self-driving car, the Radar sensor has a 12 line scope with the direction of the self-driving car is facing and the Camera sensor has a 7x7 square scope again, according to the self-driving car's direction.

Once again, the `Sensor` class is <u>abstract</u> in order to handle the sensors of the self-driving car via pointers!

However, all three have the same functionality and that is scanning for objects in their represented scope. The objects that have been scanned are identified using the `SensorReading` class:

```cc
class SensorReading {
  public:
    SensorReading();
    ~SensorReading();
    
    void setType(ObjType Type);
    void setDistance(int Distance);
    void setPos(const Position& Pos);
    ... // "set" for all data

    ObjType getType() const;
    int getDistance() const;
    Position getPos() const;
    ... // "get" for all data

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
```

These sensor readings are what the sensors return to the self-driving car and the navigation system uses to decide what to do in case of a hazard nearby (More on that later on)

### v) `autocar.h`

Finally, we have the `autocar.h` file where the representation of the self-driving car can be found.

Before that, however, we need to talk about the other main component of the self-driving car, that being the `NavigationSystem` and its `SensorFuseEngine`:

```cc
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

    Position getTarget(int index) const;
    int getTargetCount() const;

    void setReadings(const vector <vector <SensorReading>>& readings);
    Nav_Decision makeDecision(int sensors, int objects, const Position& car_pos, Direction carDir);

  private:
    vector <Position> targets;
    vector <vector <SensorReading>> readings;
    SensorFusionEngine engine;
};
```

The navigation system has a sensor fusing engine and that is responsible for fusing all the data the sensors provide about the different hazards the self-driving car may be facing. The sensor fusion engine also has a minimum confidence threshold in order to filter out the data with very low confidence level.

The navigation system itself, according to the fused data, decides what the self-driving car needs to do. The decisions that the navigation system can make are found in the `general.h` file:

```cc
enum Nav_Decision {
    STOP,
    SLOW_DOWN,
    GO_SLOW,
    GO,
    TURN_LEFT,
    TURN_RIGHT
};
```

Finally, the `SelfDrivingCar` is represented like so:

```cc
class SelfDrivingCar {
  public:
    SelfDrivingCar(int x, int y, Direction d, CarSpeed s, const vector<Position>& targets, float minConf);
    ~SelfDrivingCar();

    Position getPos() const;
    Direction getDir() const;
    int getSensorCount() const;

    void accelerate();
    void decelerate();
    void turn(Direction dir);
    void move();

    void printTargets() const;
    void printInfo() const;
    void printSummary(int total_targets) const;

    bool isOutOfBounds(int maxX, int maxY) const;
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
```

The self-driving car has a position, a direction and a speed of course, as well as its main components, the navigation system and a vector with `Sensor` pointers!

The self-driving car can execute the decision the navigation system made, as well as move itself. Also, there are printing methods for the simulation as well as functions that check different conditions that may end the simulation sooner.

Now that all classes have been introduced, we can move on into the logic behind each step of the self-driving car's movement during the simulation!

---

### <u>II. The Logic</u>

Now, on the `project.cc` file where the main simulation can be found, there is a main loop that does all the work for our simulation:

```cc
    ...
    // Constructing the Self-Driving Car and Grid World
    SelfDrivingCar autocar(rand_autocar_x, rand_autocar_y, Direction(rand_autocar_direction), STOPPED, targets, minConf);
    GridWorld world(dimX, dimY, cars, bikes, parked, stops, lights);

    // Main loop of simulation
    int main(int argc, char* argv[]) {
        ...
        for (int i = 0; i < ticks; i++) {
            ... 
            world.update();
            vector <vector <SensorReading> > data = autocar.collectSensorData(world);
            Nav_Decision decision = autocar.syncNavigationSystem(data, autocar.getSensorCount(), world.getObjCount(), autocar.getPos(), autocar.getDir());
            autocar.executeMovement(decision);
        }
        ...
    }
```

This is all the logic that is being used. The steps of the simulation are:

- Update all objects inside the world
- Collect the data of the world using the sensors
- Using the navigation system, fuse the data and decide how to act
- Execute the decision (change speed/direction and move)

Let's walk through each step to understand what is happening behind the scenes!

### i) Updating all objects

The first step is to update all the objects of the grid world.

We use the `update()` method that looks like this:

```cc
void GridWorld::update() {
    for (int i = 0; i < getObjCount(); i++) {

        objects[i]->update();

        Position pos = objects[i]->getPos();
        if (pos.getX() < 0 || pos.getX() >= dimX || pos.getY() < 0 || pos.getY() >= dimY) {
            ObjType type = objects[i]->getType();
            delete objects[i];
            objects.erase(objects.begin() + i);
            i--;
            addObject(type);
        }        
    }
}
```

For every object, we update it using its own unique `update()` method (that is why we made the `WorldObject` class abstract). We update the cars and bicycles by moving them and we update the traffic lights' colors if needed. (stationary vehicles and traffic signs are not updated)

The traffic light cycle is as follows:

- Red for 4 ticks
- Green for 8 ticks
- Yellow for 2 ticks

Now, you may notice that we check the position of the objects afterwards. Updating cars or bicycles, might lead into them going outside of the grid world dimensions. If so, we must immediately delete them and add a new one. This is done via the `addObject()` method.

### ii) Collecting data using the sensors - `scanObj()`

After we update the objects, the self-driving car needs to collect the new updated data of the grid world environment.

We use the `collectSensorData()` method:

```cc
vector <vector <SensorReading>> SelfDrivingCar::collectSensorData(const GridWorld& world) {
    vector <vector <SensorReading>> s_readings(sensors.size());
    vector <WorldObject*> objects = world.getObjs();

    for (int i = 0; i < getSensorCount(); i++) {
        for (int j = 0; j < world.getObjCount(); j++) {
            SensorReading reading = sensors[i]->scanObj(objects[j], pos, dir);
            s_readings[i].push_back(reading);
        }  
    }
    return s_readings;
}
```

We scan every single object with all three sensors and add the results into a 2D vector. As you can see, we use the method `scanObj()` which is unique for each type of sensor (this is why we made the `Sensor` class abstract).

As an example, let's see the `scanObj()` method for the `LidarSensor`:

```cc
SensorReading LidarSensor::scanObj(WorldObject* object, const Position& Pos, Direction) const {
    SensorReading result;
    float highconf, lowconf;
  
    Position cur = object->getPos();

    int x_diff = cur.difX(Pos);
    int y_diff = cur.difY(Pos);

    if (x_diff <= scope/2 && y_diff <= scope/2) {
        int dist = cur.ManhattanDistance(Pos);
        result.setDistance(dist);
        result.setType(object->getType());

        highconf = (accuracy + 99.0/100.0 + 87.0/100.0 + 5.0/100.0) / 4.0;
        lowconf = (accuracy + 99.0/100.0 + 87.0/100.0 - 5.0/100.0) / 4.0;
        result.setHighConfidence(highconf);
        result.setLowConfidence(lowconf);            
    }

    return result;
}
```

We create a `SensorReading` and in case an object is within the sensor's scope, we add all the data the sensor can identify.

---

It is important to note here that when a `SensorReading` is created, it receives <b>hard coded base case</b> values:

```cc
SensorReading::SensorReading() : type(NA_OBJECT), distance(-1), pos(-1, -1), objectID(" "), Highconfidence(-1.0), Lowconfidence(-1.0), speed(-1), direction(NA_DIRECTION), signText(" "), trafficLight(NA_COLOR) {}
```

These values can never be calculated if the object is properly scanned. This is done to identify objects that are not being scanned (objects that are outside of the sensor's scope).

---

Afterwards, we add all the data the sensor can identify. Here is the data each sensor can identify:

- <b>Lidar Sensor</b>: object type and distance
- <b>Radar Sensor</b>: distance, speed, direction
- <b>Camera Sensor</b>: object type, distance, position, objectID, speed, direction, sign text (for traffic signs), traffic light color (for traffic lights)

We do this procedure for all objects and this way, we collect all the updated data.

### iii) Fusing the data and Making a decision - `fuseSensorData()`, `makeDecision()`

Now that we have data for all objects, from all three sensors, we must synchronize the `NavigationSystem`:

```cc
Nav_Decision SelfDrivingCar::syncNavigationSystem(const vector <vector <SensorReading>>& readings, int sensors, int objects, const Position& car_pos, Direction carDir) {
    nav.setReadings(readings);
    return nav.makeDecision(sensors, objects, car_pos, carDir);
}
```

The problem now is that we have multiple readings for each object (one from each sensor). We must somehow fuse them into a single `SensorReading` for each object.

This is where the navigation system's `SensorFusionEngine` comes into the process and its `fuseSensorData()` method:

```cc
vector<SensorReading> SensorFusionEngine::fuseSensorData(const vector<vector<SensorReading>>& ReasultOfSenRead, int size_sensors, int size_objects) {
    vector<SensorReading> finalresult;

    for (int j = 0; j < size_objects; j++) {

        float sumWeightedDistance = 0.0;
        float sumWeightedSpeed = 0.0;
        float sumWeightsDist = 0.0;
        float sumWeightsSpeed = 0.0;
        
        float totalHighConf = 0.0;
        float totalLowConf = 0.0;
        int validSensorsCount = 0;

        SensorReading fusedObject;

        bool objectDetected = false;

        for (int i = 0; i < size_sensors; i++) {
            SensorReading currentReading = ReasultOfSenRead[i][j];

            if (currentReading.getType() == NA_OBJECT) {
                continue; 
            }

            float weight = (currentReading.getHighConfidence() + currentReading.getLowConfidence()) / 2.0;

            if (weight < minConfidenceThreshold && currentReading.getType() != BIKE) {
                continue; 
            }

            objectDetected = true;
            validSensorsCount++;

            sumWeightedDistance += currentReading.getDistance() * weight;
            sumWeightsDist += weight;

            float speed = currentReading.getSpeed();

            if (speed != NA_SPEED) { 
                 sumWeightedSpeed += speed * weight;
                 sumWeightsSpeed += weight;
            }

            fusedObject.setType(currentReading.getType());
            fusedObject.setObjectID(currentReading.getObjectID());
            fusedObject.setPos(currentReading.getPos());

            if (currentReading.getType() == SIGN && !currentReading.getSignText().empty()) {
                fusedObject.setSignText(currentReading.getSignText());
            }
            if (currentReading.getType() == LIGHT) {
                fusedObject.setTrafficLight(currentReading.getTrafficLight());
            }

            totalHighConf += currentReading.getHighConfidence();
            totalLowConf += currentReading.getLowConfidence();
        }

        if (objectDetected) {

            if (sumWeightsDist > 0) {
                fusedObject.setDistance(sumWeightedDistance / sumWeightsDist);
            }

            if (sumWeightsSpeed > 0) {
                fusedObject.setSpeed(sumWeightedSpeed / sumWeightsSpeed);
            }

            fusedObject.setHighConfidence(totalHighConf / validSensorsCount);
            fusedObject.setLowConfidence(totalLowConf / validSensorsCount);

            finalresult.push_back(fusedObject);
        }
    }
    
    return finalresult;
}
```
We check for every object and for every sensor of the self-driving car, if the sensor detected the object. (if not, we move on to the next sensor)

After that we calculate the average of the current confidence and we check if this value is below the `minConfidenceThreshold` of the sensor fusion engine. (if so, we ignore the sensor reading)

If the object was detected and the confidence level is high enough, we include the data of the `SensorReading` into the <b>weighted average</b> calculation.

As all the sensors include the result `distance`, we calculate the weighted average for the distance. Here is the <u>formula of the weighted average</u>:

$$
\text{Weighted Average} = \frac{(\text{Value}_1 \cdot \text{Weight}_1) + (\text{Value}_2 \cdot \text{Weight}_2) + \dots}{\text{Total of Weights}}
$$

In the numerator we multiply the distance with the current average accuracy and we add it in the total sum. As for the denominator, we add the current average accuracy in the respective total sum as well.

Next, we calculate the weighted average for the `speed`, but only the Radar and Camera readings are included in the calculations since the Lidar sensor does not detect speed.

We add the rest of data (if they exist) and we calculate the weighted average using the formula above. In order to fuse the <u>high and low confidence levels</u> we use the <b>simple average</b>.

---

After all data is fused, we are ready to send them into the navigation system itself to decide what to do.

This is done with the `makeDecision()`method:

```cc
Nav_Decision NavigationSystem::makeDecision(int sensors, int objects, const Position& car_pos, Direction car_dir) {

    //////// Checks for hazards ////////

    vector <SensorReading> fused = engine.fuseSensorData(readings, sensors, objects);

    for (int i = 0; i < (int)fused.size(); i++) {

        if (fused[i].getType() == NA_OBJECT) {
            continue;
        }

        if ((fused[i].getType() == CAR || fused[i].getType() == BIKE) && fused[i].getDistance() <= 2) {
            return SLOW_DOWN;
        }

        if (fused[i].getType() == LIGHT && fused[i].getDistance() <= 3) {
            if (fused[i].getTrafficLight() == RED) {
                return STOP;
            } else if (fused[i].getTrafficLight() == YELLOW) {
                return SLOW_DOWN;
            }
        }

        if (fused[i].getType() == SIGN && fused[i].getSignText() == "STOP") {
            return STOP;
        }        
    }

    //////// Driving towards the targets ////////

    if (targets.empty()) {
        return STOP;
    }

    Position cur_target = targets.front();
    int dx = cur_target.getX() - car_pos.getX();
    int dy = cur_target.getY() - car_pos.getY();

    if (dx == 0 && dy == 0) {
        targets.erase(targets.begin());
        return STOP;
    }

    if (dx > 0) {
        if (car_dir == UP || car_dir == LEFT) {
            return TURN_RIGHT;
        } else if (car_dir == DOWN) {
            return TURN_LEFT;
        }
    } else if (dx < 0) {
        if (car_dir == UP || car_dir == RIGHT) {
            return TURN_LEFT;
        } else if (car_dir == DOWN) {
            return TURN_RIGHT;
        }
    } else if (dy > 0) {
        if (car_dir == RIGHT || car_dir == DOWN) {
            return TURN_LEFT;
        } else if (car_dir == LEFT) {
            return TURN_RIGHT;
        }            
    } else if (dy < 0) {
        if (car_dir == RIGHT || car_dir == UP) {
            return TURN_RIGHT;
        } else if (car_dir == LEFT) {
            return TURN_LEFT;
        }            
    }

    if (abs(dx) <= 2 && dx != 0) {
        return GO_SLOW;
    }

    if (abs(dy) <= 2) {
        return GO_SLOW;
    }

    return GO;
}
```

The function is broken into two sections: <b>checking for hazards</b> and <b>driving towards the targets</b>.

In order to check for any hazards, we use the fused data. We collect it and in case a hazard is nearby, we act accordingly:

- If a Car or Bicycle is 2 spaces away from the self-driving car, we decelerate
- If a Traffic light is 3 spaces away from the self-driving car, we decelerate for a yellow light and stop for a red light
- If a STOP sign is scanned, we stop immediately

If there are no objects nearby, there is nothing to check.

Now, if we do not have any hazards nearby, we can follow the GPS and drive towards the current target. This is how it works:

- First we drive to the correct horizontal coordinate, and then to the correct vertical coordinate
- While deciding how to move, first we turn to the correct direction and then we move forwards
- If we are 2 spaces away from reaching the correct coordinate (horizontal or vertical), we move with a slower speed
- Once we make it to a target, we delete it and tackle the next one. Once all targets have been achieved, we stop the self-driving car and the simulation ends. (more on that later on)

And this is how a decision is made. Let's now take a look at the final step, that being how we execute the decision!

### iv) Executing the decision - `executeMovement()`

After all this work, we can finally update the self-driving car safely, according to the navigation system's decision.

Here is how we do it:

```cc
void SelfDrivingCar::executeMovement(Nav_Decision decision) {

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
```

There are 6 different decisions the `NavigationSystem` can make:

- `STOP`: The car stops immediately
- `SLOW_DOWN`: The car decreases speed and moves accordingly (0 spaces for no speed, 1 space for `HALF_SPEED`)
- `GO_SLOW`: The car moves at `HALF_SPEED`
- `GO`: The car increases speed and moves accordingly (1 space for `HALF_SPEED`, 2 spaces for `FULL_SPEED`)
- `TURN_LEFT`: The car turns left (no movement)
- `TURN_RIGHT`: The car turns right (no movement)

As you can see, we use the helper methods `accelerate()` and `decelerate()` to change the speed, `turn()` to change the direction and `move()` to change the position of the self-driving car.

---

And that's basically it! This is what happens on every iteration of the main simulation loop. We walked through how all objects are updates, how the self-driving car collects the data and decides what to do as well as how it moves around the grid world.

Let's now take a look at how everything is visualized!

## <u>III. Printing on the Command Line</u>

The simulation is printed in 3 different sections:

1. The initial grid world state and the GPS targets
2. A partial grid world state around the self-driving car as well as its position
3. The final grid world state and the simulation summary

Let's walk through all sections.

### i) Initial grid world state & GPS targets

When the simulation is run, we see the entire world as well as the targets the self-driving car needs to drive at:

```echo
~$ ./oopproj_2025 --seed 1 --dimX 21 --dimY 30 --gps 0 1 3 3 20 29

##### STARTING SELF-DRIVING CAR SIMULATION #####

Loading world...
X X X X X X X X X X X X X X X X X X X X X X X
X . . . . . . . . . . . . R . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . B . . S . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . P . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . C . X
X . . . . . . . . . . . . . . . . Y . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . P . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . B X
X . . . P . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . @ . . . . . . . . . . . . . . B . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . P . . . . . . . . . . . . . . . X
X . . . . . P . . . . C . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . C . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . B . . . . . . . . . . . . . X
X X X X X X X X X X X X X X X X X X X X X X X

Total targets: 3
Target 1: (0,1)
Target 2: (3,3)
Target 3: (20,29)

...
```

The grid world is printed using the `visualization_full()` method:

```cc
void GridWorld::visualization_full(const Position& car_pos) const {

    vector<vector<char>> map(dimX, vector<char>(dimY, '.'));

    for (int i = 0; i < dimX + 2; i++) {
        cout << "X ";
    }
    cout << endl;

    for (int i = 0; i < getObjCount(); i++) {
        int x = objects[i]->getPos().getX();
        int y = objects[i]->getPos().getY();

        if (x >= 0 && x < dimX && y >= 0 && y < dimY) {
            map[x][y] = objects[i]->getGlyph();
        }
    }

    map[car_pos.getX()][car_pos.getY()] = '@';

    for (int j = dimY - 1; j >= 0; j--) {
        cout << "X ";
        for (int i = 0; i < dimX; i++) {
            cout << map[i][j] << " ";
        }
        cout << "X ";
        cout << endl;
    }

    for (int i = 0; i < dimX + 2; i++) {
        cout << "X ";
    }
    cout << endl;
}
```

We start with an empty map (full of `.`) and we add all of the objects. Then we add the self-driving car and we print out the map. We also add a border of '`X`'s around.

For each object, we use its `glyph` to represent it in the command line. Here are all the glyphs and what they represent:

- `@`: Self-Driving Car
- `.`: Empty Cell
- `X`: Outside of the Grid World
- `C`: Car
- `B`: Bicycle
- `P`: Stationary Vehicle
- `S`: STOP Traffic Sign
- `R`: Red Traffic Light
- `Y`: Yellow Traffic Light
- `G`: Green Traffic Light

Now, for the targets, the `printTargets()` method is used by the self-driving car. It is pretty self-explanatory so we will not be elaborating further.

### ii) Partial visualization & Car Info

On every tick, a mini map is printed out as well as some information about the self-driving car's position:

```echo
...

# --- Tick 1 --- #

X X . . . . .
X X . . . P .
X X . . . . .
X X . @ . . .
X X . . . . .
X X . . . . .
X X . . . . .
Driving to: (0,1)
Current Location: (1,16)


# --- Tick 2 --- #

X X . . . . .
X X . . . P .
X X . . . . .
X X . @ . . .
X X . . . . .
X X . . . . .
X X . . . . .
Driving to: (0,1)
Current Location: (1,16)


# --- Tick 3 --- #

X X X . . . .
X X X . . . P
X X X . . . .
X X X @ S . .
X X X . . . .
X X X . . . .
X X X . . . .
Driving to: (0,1)
Current Location: (0,16)

...
```

The mini map is printed using the `visualization_pov()` method:

```cc
void GridWorld::visualization_pov(const Position& car_pos) const {

    int radius = GridWorld::RADIUS;
    int diameter = 2*GridWorld::RADIUS + 1;

    vector<vector<char>> mini_map(diameter, vector<char>(diameter, '.'));

    int x0 = car_pos.getX();
    int y0 = car_pos.getY();

    for (int i = 0; i < diameter; i++) {
        for (int j = 0; j < diameter; j++) {
            int map_x = x0 - radius + i;
            int map_y = y0 - radius + j;

            if (map_x < 0 || map_x >= dimX || map_y < 0 || map_y >= dimY) {
                mini_map[i][j] = 'X';
            }
        }
    }

    for (int i = 0; i < getObjCount(); i++) {
        int dx = objects[i]->getPos().getX() - x0;
        int dy = objects[i]->getPos().getY() - y0;
        
        if (abs(dx) <= radius && abs(dy) <= radius) {
            int map_x = dx + radius;
            int map_y = dy + radius;
            mini_map[map_x][map_y] = objects[i]->getGlyph();
        }
    }

    mini_map[radius][radius] = '@';

    for (int j = diameter - 1; j >= 0; j--) {
        for (int i= 0; i < diameter; i++) {
            cout << mini_map[i][j] << " ";
        }
        cout << endl;
    }
}
```

We set the position of the self-driving car and print out the objects around it. In case of areas outside the grid world, we print '`X`'s once again.

For the current car position, once again the `printInfo()` method is used by the self-driving car. On each tick, the current target and current position of the car is printed.

In case the car arrives to a target, a message is printed and then we move on to the next target:

```echo
...

# --- Tick 12 --- #

X X X . . . .
X X X . . . .
X X X . . . .
X X X @ . . .
X X X . . . .
X X X X X X X
X X X X X X X
Driving to: (0,1)
Current Location: (0,1)
Target 1 has been achieved!

# --- Tick 13 --- #

X X X . . . .
X X X . . . .
X X X . . . .
X X X @ . . .
X X X . . . .
X X X X X X X
X X X X X X X
Driving to: (3,3)
Current Location: (0,1)

...
```

### iii) Final grid world & Simulation summary

In the end of the simulation, the final state of the grid world will be printed once again using the `visualization_full()` method as well as a summary of the simulation:

```echo
...

Loading world...
X X X X X X X X X X X X X X X X X X X X X X X
X . . . . . . . . . . C . G . . . . . . . @ X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . S . . . X
X . . . . . . . . . . . . . . . . B . . . . X
X . P . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . C . . . . . . . . . X
X . . . . . . . . . . . . . . . . B . . . . X
X . . . . . . . . . . . . . . . . G . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . P . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . P . . . . . . . . . . . . . . . . . X
X . . C . . . . . . . . . . . . . . . . . . X
X . S . . . . . . . . . B . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . P . . . . . . . . . . . . . . . X
X . . . . . P . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X . . . . B . . . . . . . . . . . . . . . . X
X . . . . . . . . . . . . . . . . . . . . . X
X X X X X X X X X X X X X X X X X X X X X X X

Simulation Summary:
Targets achieved: 3/3
Simulation finished due to all targets being achieved.

##### END OF SIMULATION #####
```

There are three different ways a simulation can finish:
- Successfully by achieving all targets
- By completing all ticks given
- Unsuccessfully by the self-driving car leaving the grid world

These conditions are checked by the methods `isFinished()` and `isOutOfBounds()`:

```cc
bool SelfDrivingCar::isFinished() const {
    if (nav.getTargetCount() == 0) {
        return true;
    } else {
        return false;
    }
}

bool SelfDrivingCar::isOutOfBounds(int maxX, int maxY) const {
    if (pos.getX() < 0 || pos.getX() >= maxX || pos.getY() < 0 || pos.getY() >= maxY) {
        return true;
    } else {
        return false;
    }
}
```

And inside the main loop of the simulation, before we do anything we check these two conditions:

```cc
int main(int argc, char* argv[]) {
    ...


    for (int i = 0; i < ticks; i++) {

        if (autocar.isFinished()) {
            break;
        }

        if (autocar.isOutOfBounds(dimX, dimY)) {
            cout << "\nSELF-DRIVING CAR HAS LEFT THE WORLD. SIMULATION TERMINATED" << endl;
            return 1;
        }

        // main loop explained in The Logic section
    }   
}
```

This is how we can escape the main loop <b>early</b> in case we either achieve all targets before the ticks or the self-driving car goes outside the grid world.

If the car achieves all targets, we see:

```echo
~$ ./oopproj_2025 --seed 1 --dimX 21 --dimY 30 --gps 0 1 3 3 20 29

...

Simulation Summary:
Targets achieved: 3/3
Simulation finished due to all targets being achieved.
```

If all ticks are completed, we see:

```echo
~$ ./oopproj_2025 --seed 1 --dimX 21 --dimY 30 --simulationTicks 20 --gps 0 1 3 3 20 29

...

Simulation Summary:
Targets achieved: 1/3
Simulation finished due to all ticks being done.
```

And if the car leaves the grid world, we see:

```echo
~$ ./oopproj_2025 --seed 1 --dimX 21 --dimY 30 --simulationTicks 50 --gps 0 1 3 3 50 29

...

SELF-DRIVING CAR HAS LEFT THE WORLD. SIMULATION TERMINATED
```

The only way the car can leave the grid world is if a target is outside of the grid world map.

---

And that is how the simulation is printed on the Command Line! Let's finally take a look at how the main simulation is built and how all classes work together into this project!

## <u>IV. The Simulation</u>

As previously mentioned, the main simulation is located in the `project.cc` file.

We start by giving the default values for all parameters of the simulation and then collect the custom parameters the user may have input:

```cc
int main(int argc, char* argv[]) {
    int seed = 0;
    int dimX = 40;
    int dimY = 40;
    int cars = 3;
    int bikes = 4;
    int parked = 5;
    int stops = 2;
    int lights = 2;
    int ticks = 100;
    int minConf = 40;

    vector <Position> targets;

    for (int i = 1; i < argc; i++) {
        string arg = argv[i];

        if (string(argv[i]) == "--seed") {
            seed = stoi(argv[i+1]);
        } else if (arg == "--dimX") {
            dimX = stoi(argv[i+1]);
        } else if (arg == "--dimY") {
            dimY = stoi(argv[i+1]);
        } else if (arg == "--numMovingCars") {
            cars = stoi(argv[i+1]);
        } else if (arg == "--numMovingBikes") {
            bikes = stoi(argv[i+1]);
        } else if (arg == "--numParkedCars") {
            parked = stoi(argv[i+1]);
        } else if (arg == "--numStopSigns") {
            stops = stoi(argv[i+1]);
        } else if (arg == "--numTrafficLights") {
            lights = stoi(argv[i+1]);
        } else if (arg == "--simulationTicks") {
            ticks = stoi(argv[i+1]);
        } else if (arg == "--minConfidenceThreshold") {
            minConf = stoi(argv[i+1]);
        } else if (arg == "--gps") {
            int j = i + 1;
            while (j + 1 < argc) {
                int x = stoi(argv[j]);
                int y = stoi(argv[j+1]);
                targets.push_back(Position(x, y));
                j = j + 2;
            }
        }
    }
}
```

We iterate through all the arguments and find pairs of flag + number (if they exist). Also, once we find the `--gps` flag, we build up the vector of targets we need to add on the self-driving car.

Then we set up the `seed` randomizer:

```cc
int main(int argc, char* argv[]) {
    ...

    if (seed == 0) {
        srand(time(nullptr));
    } else {
        srand(seed);
    }

    ...
}
```

If the seed was not specified by the user, we use the current time. If not, we randomize according to the user's seed.

Using the seed inside the `srand()` function is essential, because this way we can generate the same grid world format over and over again. If we want a pure randomized simulation, then we don't specify the seed at all!

After we set up the randomizer, we create the `GridWorld` as well as the `SelfDrivingCar`:

```cc
int main(int argc, char* argv[]) {
    ...

    int rand_autocar_x = rand() % dimX;
    int rand_autocar_y = rand() % dimY;
    int rand_autocar_direction = rand() % 4;
    SelfDrivingCar autocar(rand_autocar_x, rand_autocar_y, Direction(rand_autocar_direction), STOPPED, targets, minConf);
    GridWorld world(dimX, dimY, cars, bikes, parked, stops, lights);

    ...
}
```

And we go through the <b>Main Loop of the Simulation</b>:

```cc
int main(int argc, char* argv[]) {
    ...

    for (int i = 0; i < ticks; i++) {
        if (autocar.isFinished()) {
            break;
        }

        if (autocar.isOutOfBounds(dimX, dimY)) {
            cout << "\nSELF-DRIVING CAR HAS LEFT THE WORLD. SIMULATION TERMINATED" << endl;
            return 1;
        }

        vector <vector <SensorReading> > data = autocar.collectSensorData(world);
        Nav_Decision decision = autocar.syncNavigationSystem(data, autocar.getSensorCount(), world.getObjCount(), autocar.getPos(), autocar.getDir());
        autocar.executeMovement(decision);

        cout << "\n\n# --- Tick " << i+1 << " --- #\n" << endl; 
        world.visualization_pov(autocar.getPos());
        autocar.printInfo();
    }

    ...
}
```

Finally we print out the summary and we end the program:

```cc
int main(int argc, char* argv[]) {
    ...

    cout << "\n\nLoading world..." << endl;
    world.visualization_full(autocar.getPos());
    autocar.printSummary(total_targets);
    cout << "\n##### END OF SIMULATION #####\n" << endl;

    return 0;
}
```