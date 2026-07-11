#pragma once

using s32 = int32_t;
using u32 = uint32_t;
using f32 = float;
using u16 = uint16_t;
using u8 = uint8_t;

struct Wheels
{
    f32 FrontLeft;
    f32 FrontRight;
    f32 RearLeft;
    f32 RearRight;
};

typedef struct _HorizonTelemetry
{
    s32 IsRaceOn;    // 1 when race is on, 0 when in menus/race stopped
    u32 TimestampMS; // Current in-game timestamp. Overflows eventually

    // Engine values
    f32 EngineMaxRpm;     
    f32 EngineIdleRpm;    
    f32 EngineCurrentRpm; 

    // X/Y/Z acceleration values for vehicle
    f32 AccelerationX;    
    f32 AccelerationY;    
    f32 AccelerationZ;    
    
    // X/Y/Z velocity values for vehicle
    f32 VelocityX;        
    f32 VelocityY;        
    f32 VelocityZ;       

    // X/Y/Z angular velocity values for vehicle
    f32 AngularVelocityX;
    f32 AngularVelocityY;
    f32 AngularVelocityZ;

    // X/Y/Z rotation value for vehicle
    f32 RotationX;
    f32 RotationY;
    f32 RotationZ;

    Wheels NormalizedSuspensionTravel; // Spring extension/compression values
    Wheels TireSlipRatio;              // Tire normalized slip ratio  
    Wheels WheelRotationSpeed;         // Raw wheel rotation speed
    Wheels WheelOnRumbleStrip;         // Tire rumble values
    Wheels WheelInPuddleDepth;         // Water depth values
    Wheels SurfaceRumble;              // Full vehicle rumble values
    Wheels TireSlipAngle;              // Tire slip angle
    Wheels TireCombinedSlip;           // Tire combined slip
    Wheels SuspensionTravelMeters;     // How far the suspension is traveling. 0.0 means fully decompressed and 1.0 means fully compressed

    // Car specific info like specs and metadata
    s32 CarOrdinal;
    s32 CarClass;
    s32 CarPerformanceIndex;
    s32 CarDrivetrainType;
    s32 CarNumCylinders;
    s32 CarType;

    f32 SmashableVelDiff;  // Velocity loss from smashable object collision (m/s)
    f32 SmashableMass;     // Mass of recently hit smashable object (kg)
    
    // Vehicle postion in the world
    f32 PositionX;
    f32 PositionY;
    f32 PositionZ;

    f32 Speed;    // Speed in meters per second
    f32 Power;    // Power in watts
    f32 Torque;   // Power in newtons/meter

    // Tire temperature in F for all 4 tires
    f32 TireTempFrontLeft;
    f32 TireTempFrontRight;
    f32 TireTempRearLeft;
    f32 TireTempRearRight;

    f32 Boost; // Boost gauge in PSI
    f32 Fuel;  // % of much fuel you have left, only used in sim mode races
    
    // Information about the current race if you're in one
    f32 RaceDistanceTraveled;
    f32 RaceBestLap;
    f32 RaceLastLap;
    f32 RaceCurrentLap;
    f32 RaceCurrentTime;
    u16 RaceLapNumber;
    u8  RacePosition;

    // Inputs received from the controller mapped to vehicle actions
    u8 Accel;
    u8 Brake;
    u8 Clutch;
    u8 Handbrake;
    u8 Gear;
    u8 Steer;

    u8 NormalizedDrivingLine;        // Driving line follow accuracy
    u8 NormalizedAIBrakeDifference;  // AI brake difference from your driving line
} Telemetry;


/*
  CONVERSION REFERENCE

  ANGLES
  - Radians -> Degrees:
      degrees = radians * 180 / PI

  - Degrees -> Radians:
      radians = degrees * PI / 180

  - Wrap degrees to 0..360:
      wrapped = angle modulo 360
      if negative, add 360

  - Wrap degrees to -180..180:
      shift by 180, wrap to 0..360, then subtract 180


  SPEED
  - Meters/second -> Kilometers/hour:
      kph = mps * 3.6

  - Kilometers/hour -> Meters/second:
      mps = kph / 3.6

  - Meters/second -> Miles/hour:
      mph = mps * 2.23694

  - Miles/hour -> Meters/second:
      mps = mph * 0.44704

  - Kilometers/hour -> Miles/hour:
      mph = kph * 0.621371

  - Miles/hour -> Kilometers/hour:
      kph = mph * 1.609344

  - Meters/second -> Feet/second:
      fps = mps * 3.28084

  - Feet/second -> Meters/second:
      mps = fps * 0.3048


  DISTANCE
  - Meters -> Kilometers:
      km = meters / 1000

  - Kilometers -> Meters:
      meters = km * 1000

  - Meters -> Miles:
      miles = meters / 1609.344

  - Miles -> Meters:
      meters = miles * 1609.344

  - Kilometers -> Miles:
      miles = km * 0.621371

  - Miles -> Kilometers:
      km = miles * 1.609344

  - Meters -> Feet:
      feet = meters * 3.28084

  - Feet -> Meters:
      meters = feet * 0.3048

  - Meters -> Yards:
      yards = meters * 1.09361

  - Yards -> Meters:
      meters = yards * 0.9144


  ACCELERATION
  - Meters/second^2 -> G-force:
      g = acceleration / 9.80665

  - G-force -> Meters/second^2:
      acceleration = g * 9.80665

  - Meters/second^2 -> Feet/second^2:
      accelerationFPS = accelerationMPS * 3.28084


  TEMPERATURE
  - Celsius -> Fahrenheit:
      fahrenheit = celsius * 9 / 5 + 32

  - Fahrenheit -> Celsius:
      celsius = (fahrenheit - 32) * 5 / 9

  - Celsius -> Kelvin:
      kelvin = celsius + 273.15

  - Kelvin -> Celsius:
      celsius = kelvin - 273.15


  PRESSURE
  - PSI -> Kilopascals:
      kpa = psi * 6.89476

  - Kilopascals -> PSI:
      psi = kpa * 0.145038

  - Bar -> PSI:
      psi = bar * 14.5038

  - PSI -> Bar:
      bar = psi * 0.0689476

  - Kilopascals -> Bar:
      bar = kpa / 100

  - Bar -> Kilopascals:
      kpa = bar * 100


  POWER
  - Watts -> Kilowatts:
      kw = watts / 1000

  - Kilowatts -> Watts:
      watts = kw * 1000

  - Kilowatts -> Horsepower:
      hp = kw * 1.34102

  - Horsepower -> Kilowatts:
      kw = hp * 0.7457

  - Watts -> Horsepower:
      hp = watts / 745.7

  - Horsepower -> Watts:
      watts = hp * 745.7

  - Kilowatts -> Metric horsepower / PS:
      ps = kw * 1.35962

  - Metric horsepower / PS -> Kilowatts:
      kw = ps * 0.735499


  TORQUE
  - Newton-meters -> Pound-feet:
      lbft = nm * 0.737562

  - Pound-feet -> Newton-meters:
      nm = lbft * 1.35582

  - Newton-meters -> Kilogram-force meters:
      kgfm = nm * 0.101972

  - Kilogram-force meters -> Newton-meters:
      nm = kgfm * 9.80665

  - Torque and RPM -> Kilowatts:
      kw = nm * rpm / 9549.3

  - Torque and RPM -> Horsepower:
      hp = lbft * rpm / 5252


  ROTATIONAL SPEED
  - RPM -> Radians/second:
      radiansPerSecond = rpm * 2 * PI / 60

  - Radians/second -> RPM:
      rpm = radiansPerSecond * 60 / (2 * PI)

  - RPM -> Revolutions/second:
      rps = rpm / 60

  - Revolutions/second -> RPM:
      rpm = rps * 60

  FUEL / ECONOMY
  - Liters/100 km -> US MPG:
      mpg = 235.215 / litersPer100Km

  - US MPG -> Liters/100 km:
      litersPer100Km = 235.215 / mpg

  - Liters/100 km -> Imperial MPG:
      mpg = 282.481 / litersPer100Km

  - Liters -> US gallons:
      gallons = liters * 0.264172

  - US gallons -> Liters:
      liters = gallons * 3.78541

*/