#include "DHTesp.h"

const int DHT_PIN = 15;
DHTesp dht;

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
    float tempF = data.temperature * 9.0 / 5.0 + 32.0;   // Challenge 1: Fahrenheit

    Serial.print("Temperature: ");
    Serial.print(data.temperature, 1);
    Serial.print(" C / ");
    Serial.print(tempF, 1);
    Serial.print(" F   Humidity: ");
    Serial.print(data.humidity, 1);
    Serial.println(" %");

    if (data.temperature > 30) {                          // Challenge 2: comfort message
      Serial.println("  -> Too hot!");
    } else if (data.temperature < 18) {
      Serial.println("  -> Too cold!");
    } else {
      Serial.println("  -> Comfortable");
    }
  }

  delay(2000);
}
