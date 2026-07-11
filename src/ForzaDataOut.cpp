#include "ForzaDataOut.h"
// TireSlipAngle * 180 / M_PI = radians -> degrees 

ForzaDataOut::ForzaDataOut(){}

void ForzaDataOut::set(TelemetryCallback OnConnected, TelemetryCallback OnDataReceived, TelemetryCallback OnCarChanged,
                   TelemetryCallback OnGamePaused, TelemetryCallback OnGameUnpaused)
{
  this->OnConnected = OnConnected;
  this->OnDataReceived = OnDataReceived;
  this->OnCarChanged = OnCarChanged;
  this->OnGamePaused = OnGamePaused;
  this->OnGameUnpaused = OnGameUnpaused;
}

bool ForzaDataOut::start(const uint16_t port)
{
  if (UDP.listen(port))
  {
    UDP.onPacket([this](AsyncUDPPacket packet) {
      if(packet.length() == HorizonPacketSize)
        this->parse(packet);
      });
    return true;
  }
  return false;
}

void ForzaDataOut::parse(AsyncUDPPacket packet)
{
  memcpy(&telemetry, packet.data(), sizeof(Telemetry));

  if (isFirstPacket)
  { 
    remoteIP = packet.remoteIP();
    remotePort = packet.remotePort();

    if (OnConnected) OnConnected();
    isFirstPacket = false;
  }

  if (!telemetry.IsRaceOn && !isPaused)
  {
    if (OnGamePaused) OnGamePaused(); 
    isPaused = true;
  }
  else if (telemetry.IsRaceOn && isPaused)
  { 
    if (OnGameUnpaused) OnGameUnpaused();
    isPaused = false;
  }

  if (telemetry.CarOrdinal != lastCarOrdinal && telemetry.CarOrdinal != 0)
  {
    decodeCarOrdinal(
      telemetry.CarOrdinal, 
      currentCarName, 
      sizeof(currentCarName)
    );
    
    if (OnCarChanged) OnCarChanged();
    lastCarOrdinal = telemetry.CarOrdinal;
  }

  if (OnDataReceived) OnDataReceived();
}


const char* ForzaDataOut::getCarClass()
{
  switch (telemetry.CarClass)
  {
  case 0: return "D"; break;
  case 1: return "C"; break;
  case 2: return "B"; break;
  case 3: return "A"; break;
  case 4: return "S1"; break;
  case 5: return "S2"; break;
  case 6: return "R"; break;
  case 7: return "X"; break;
  default: return "-"; break;
  }
}


const char* ForzaDataOut::getCarType()
{
  switch (telemetry.CarType) // Duplicates from previous games
  {
    case 1: return "Cult Cars";
    case 2: return "GT Cars";
    case 3: return "Hot Hatch";
    case 4: return "Iconic Rally";
    case 5: return "Muscle";
    case 6: return "Offroad";
    case 7: return "Saloon Cars";
    case 8: return "Sports Cars";
    case 9: return "Supercars";
    case 10: return "World Classics";
    case 11: return "Modern Supercars";
    case 12: return "Retro Supercars";
    case 13: return "Hypercars";
    case 14: return "Retro Super Saloons";
    case 16: return "Utility Heroes";
    case 17: return "Retro Sports Cars";
    case 18: return "Modern Sports Cars";
    case 19: return "Modern Super Saloons";
    case 20: return "Classic Racers";
    case 21: return "Cult Cars";
    case 22: return "Rare Classics";
    case 23: return "Hot Hatch";
    case 24: return "Retro Hot Hatch";
    case 25: return "Super Hot Hatch";
    case 26: return "Extreme Track Toys";
    case 28: return "Classic Muscle";
    case 29: return "Rods and Customs";
    case 30: return "Retro Muscle";
    case 31: return "Modern Muscle";
    case 32: return "Retro Rally";
    case 33: return "Classic Rally";
    case 34: return "Rally Monsters";
    case 35: return "Modern Rally";
    case 36: return "GT Cars";
    case 37: return "Super GT";
    case 38: return "Unlimited Offroad";
    case 39: return "Sports Utility Heroes";
    case 40: return "Offroad";
    case 41: return "Unlimited Buggies";
    case 42: return "Classic Sports Cars";
    case 43: return "Track Toys";
    case 44: return "Vintage Racers";
    case 45: return "Trucks";
    case 46: return "Buggies";
    case 47: return "Drift Cars";
    case 48: return "Pickups & 4x4's";
    case 49: return "UTV's";
    case 50: return "Eclectic Domestics";
    case 51: return "Retro Racers";
    default: return "Unknown";
  }
}

const char* ForzaDataOut::getCarDrivetrainType()
{
  switch (telemetry.CarDrivetrainType)
  {
    case 0: return "FWD"; break;
    case 1: return "RWD"; break;
    case 2: return "AWD"; break;
    default: return "-"; break;
  }
}

const char* ForzaDataOut::getCarName()
{
  return currentCarName;
}
