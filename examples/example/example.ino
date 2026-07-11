#include <WiFi.h>
#include <ForzaDataOut.h>

const char *SSID = "";
const char *PASSWORD = "";

ForzaDataOut forza;
void setup()
{
  Serial.begin(115200);

  // This is the device IP for your board, make sure you use the same address in-game (or use the broadcast address to send data to multiple devices).
  Serial.print("Connecting to ");
  Serial.println(String(SSID));

  WiFi.begin(SSID, PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(1000);
    Serial.print(".");
  }

  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println("Waiting for data stream...");

  forza.set(OnConnected, OnDataReceived, OnCarChanged, OnGamePaused, OnGameUnpaused);
  forza.start(5301); // Begin UDP connection
}

void OnConnected()
{
  Serial.print("Data stream received from ");
  Serial.print(forza.remoteIP);
  Serial.print(":");
  Serial.println(forza.remotePort);
}

void OnDataReceived()
{
  Serial.print("Speed (meters/s): ");
  Serial.print(forza.telemetry.Speed);
  Serial.print(", ");
  Serial.print("Current RPM: ");
  Serial.println(forza.telemetry.EngineCurrentRpm);
}

void OnCarChanged()
{
  Serial.println("---- New car ---- ");
  Serial.print("Ordinal: ");
  Serial.println(forza.telemetry.CarOrdinal);

  Serial.print("Name: ");
  Serial.println(forza.getCarName());

  Serial.print("Class: ");
  Serial.println(forza.getCarClass());

  Serial.print("Drivetrain type: ");
  Serial.println(forza.getCarDrivetrainType());

  Serial.print("# of cyclinders: ");
  Serial.println(forza.telemetry.CarNumCylinders);

  Serial.print("Performance Index (PI): ");
  Serial.println(forza.telemetry.CarPerformanceIndex);
}

void OnGamePaused()
{
  Serial.print("Game paused at ");
  Serial.println(forza.telemetry.TimestampMS);
}

void OnGameUnpaused()
{
  Serial.print("Game unpaused at ");
  Serial.println(forza.telemetry.TimestampMS);
}

void loop()
{
}
