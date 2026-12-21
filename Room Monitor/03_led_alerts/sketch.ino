#include "DHTesp.h"

const int DHT_PIN = 15;
const int RED_LED = 2;     // too hot
const int GREEN_LED = 4;   // comfortable
const int BLUE_LED = 5;    // too cold

const float HOT_LIMIT = 30.0;
const float COLD_LIMIT = 18.0;

DHTesp dht;

// Turns all LEDs off, then turns on just the one we ask for
void showComfort(int ledToTurnOn) {
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BLUE_LED, LOW);
  digitalWrite(ledToTurnOn, HIGH);
}

void setup() {
  Serial.begin(115200);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BLUE_LED, OUTPUT);
  Serial.println("Room monitor with alerts started");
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
    Serial.print(" %");

    if (data.temperature > HOT_LIMIT) {
      showComfort(RED_LED);
      Serial.println("  -> Too hot!");
    } else if (data.temperature < COLD_LIMIT) {
      showComfort(BLUE_LED);
      Serial.println("  -> Too cold!");
    } else {
      showComfort(GREEN_LED);
      Serial.println("  -> Comfortable");
    }
  }

  delay(2000);
}
