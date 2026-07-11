#pragma once
#include "AsyncUDP.h"
#include "forza.h"
#include "DecodeOrdinal.h"

class ForzaDataOut
{
public:
    using TelemetryCallback = std::function<void()>;

    ForzaDataOut();     
    bool start(const uint16_t port = 5301);

    void set(TelemetryCallback OnConnected, TelemetryCallback OnDataReceived, TelemetryCallback OnCarChanged,
             TelemetryCallback OnGamePaused, TelemetryCallback OnGameUnpaused);

    const char* getCarClass();
    const char* getCarType();
    const char* getCarDrivetrainType();
    const char* getCarName();
    
    Telemetry telemetry;
    IPAddress remoteIP;
    uint16_t remotePort = 0;
    
private:
    void parse(AsyncUDPPacket packet);

    TelemetryCallback OnConnected;
    TelemetryCallback OnDataReceived;
    TelemetryCallback OnCarChanged;
    TelemetryCallback OnGamePaused;
    TelemetryCallback OnGameUnpaused;

    AsyncUDP UDP;
    bool isPaused = true;               
    int lastCarOrdinal = -1;            
    bool isFirstPacket = true;  
    char currentCarName[64];
    static const size_t HorizonPacketSize = 324;
};
