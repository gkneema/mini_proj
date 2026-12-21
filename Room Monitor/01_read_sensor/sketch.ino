#include "DHTesp.h"

const int DHT_PIN = 15;   // the sensor's data pin is on GPIO 15
DHTesp dht;               // an object that talks to the sensor

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  Serial.println("Room monitor started");
}

void loop() {
  TempAndHumidity data = dht.getTempAndHumidity();

  if (isnan(data.temperature) || isnan(data.humidity)) {
    Serial.println("Failed to read from the sensor!");
  } else {
    Serial.print("Temperature: ");
    Serial.print(data.temperature, 1);
    Serial.print(" C   Humidity: ");
    Serial.print(data.humidity, 1);
    Serial.println(" %");
  }

  delay(2000);   // the DHT22 can only be read every 2 seconds
}
