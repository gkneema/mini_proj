const int LED_PIN = 2;   // the LED is connected to GPIO 2

void setup() {
  pinMode(LED_PIN, OUTPUT);   // pin 2 sends power out
  Serial.begin(115200);       // lets us print messages
  Serial.println("Blink started!");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);  // LED on
  delay(500);                   // wait half a second
  digitalWrite(LED_PIN, LOW);   // LED off
  delay(500);
}
