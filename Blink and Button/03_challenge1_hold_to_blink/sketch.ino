const int LED_PIN = 2;
const int BUTTON_PIN = 4;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);
  Serial.println("Hold the button to blink the LED");
}

void loop() {
  if (digitalRead(BUTTON_PIN) == LOW) {   // button is held down
    digitalWrite(LED_PIN, HIGH);          // one blink: on...
    delay(200);
    digitalWrite(LED_PIN, LOW);           // ...then off
    delay(200);
  } else {                                // button is not pressed
    digitalWrite(LED_PIN, LOW);           // keep the LED off
  }
}
