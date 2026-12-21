#include "DHTesp.h"

const int DHT_PIN = 15;
const int RED_LED = 2;
const int GREEN_LED = 4;
const int BLUE_LED = 5;

const float HOT_LIMIT = 30.0;     // Challenge 2: change this (e.g. to 28.0) to move the boundary
const float COLD_LIMIT = 18.0;
const float HUMID_LIMIT = 70.0;

DHTesp dht;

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
    delay(2000);
    return;                           // skip the rest of loop() this time
  }

  Serial.print("Temperature: ");
  Serial.print(data.temperature, 1);
  Serial.print(" C   Humidity: ");
  Serial.print(data.humidity, 1);
  Serial.print(" %");

  // 1. Decide which LED shows the temperature, and remember it
  int comfortLed;
  if (data.temperature > HOT_LIMIT) {
    comfortLed = RED_LED;
    Serial.println("  -> Too hot!");
  } else if (data.temperature < COLD_LIMIT) {
    comfortLed = BLUE_LED;
    Serial.println("  -> Too cold!");
  } else {
    comfortLed = GREEN_LED;
    Serial.println("  -> Comfortable");
  }
  showComfort(comfortLed);

  // 2. Separate question: is it too humid?
  if (data.humidity > HUMID_LIMIT) {
    Serial.println("  !! Too humid!");
    for (int i = 0; i < 4; i++) {     // blink red 4 times (4 x 500 ms = 2 s)
      digitalWrite(RED_LED, HIGH);
      delay(250);
      digitalWrite(RED_LED, LOW);
      delay(250);
    }
    showComfort(comfortLed);          // put the temperature LED back
  } else {
    delay(2000);
  }
}
