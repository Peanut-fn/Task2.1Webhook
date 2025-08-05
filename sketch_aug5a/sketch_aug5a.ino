#include <WiFiNINA.h>
#include "thingProperties.h"  // Cloud variables & ArduinoCloud object

const int moisturePin = A1;           // Pin connected to moisture sensor
const char* server = "api.thingspeak.com";
String apiKey = "UNHH8TZ1GV2AWP38";   // Replace with your ThingSpeak Write API Key

unsigned long previousThingSpeakMillis = 0;
const long thingSpeakInterval = 30000; // 30 seconds interval

void setup() {
  Serial.begin(9600);
  delay(1500);

  initProperties();                  // Initialize cloud properties
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);

  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();

  pinMode(moisturePin, INPUT);
}

void loop() {
  ArduinoCloud.update();

  int sensorValue = analogRead(moisturePin);
  int percent = map(sensorValue, 4095, 1400, 0, 100);

  // Update cloud variables
  moisturevalue = sensorValue;
  moisturepercent = percent;

  // Print sensor values to Serial monitor every loop
  Serial.print("Raw sensor value: ");
  Serial.print(sensorValue);
  Serial.print("  Moisture percent: ");
  Serial.println(percent);

  // Send data to ThingSpeak every 30 seconds
  unsigned long currentMillis = millis();
  if (currentMillis - previousThingSpeakMillis >= thingSpeakInterval) {
    previousThingSpeakMillis = currentMillis;
    
    WiFiClient client;
    if (client.connect(server, 80)) {
      String postStr = String("api_key=") + apiKey + "&field1=" + String(percent);
      
      client.println("POST /update HTTP/1.1");
      client.println("Host: api.thingspeak.com");
      client.println("Connection: close");
      client.println("Content-Type: application/x-www-form-urlencoded");
      client.print("Content-Length: ");
      client.println(postStr.length());
      client.println();
      client.print(postStr);

      Serial.println("Posted data to ThingSpeak.");
      client.stop();
    } else {
      Serial.println("ThingSpeak connection failed.");
    }
  }

  delay(2000); // 2 seconds delay for sensor reading and serial print
}
