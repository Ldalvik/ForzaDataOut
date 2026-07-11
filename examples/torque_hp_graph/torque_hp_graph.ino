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

  forza.set(OnConnected, onDataReceived, nullptr, nullptr, nullptr);
  forza.start(5301); // Begin UDP connection
}

void OnConnected()
{
  Serial.print("Data stream received from ");
  Serial.print(forza.remoteIP);
  Serial.print(":");
  Serial.println(forza.remotePort);
}

void onDataReceived() {
  // Open serial plotter to see real-time graphing
  Serial.print("Horsepower:");
  Serial.print(forza.telemetry.Power * 0.00134102);
  Serial.print(",");
  Serial.print("Torque:");
  Serial.print(forza.telemetry.Torque);
  Serial.print(",");
  // Static variables to keep the graph from resizing
  Serial.print("MaxHorsepower:");
  Serial.println(1250);
  Serial.print(",");
  Serial.print("TorqueDip:");
  Serial.println(-100);
}

void loop(){}
