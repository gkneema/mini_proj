const int LED_PIN = 2;
const int BUTTON_PIN = 4;

bool ledOn = false;            // remembers whether the LED is on
bool lastButtonState = HIGH;   // HIGH = not pressed

void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);  // reads HIGH normally, LOW when pressed
  Serial.begin(115200);
  Serial.println("Press the button to toggle the LED");
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  // act only at the moment the button goes from not pressed to pressed
  if (lastButtonState == HIGH && buttonState == LOW) {
    ledOn = !ledOn;                     // flip: on becomes off, off becomes on
    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);
    Serial.println(ledOn ? "LED ON" : "LED OFF");
    delay(50);                          // ignore the button's tiny bounces
  }

  lastButtonState = buttonState;
}
