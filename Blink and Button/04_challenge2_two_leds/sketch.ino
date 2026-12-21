const int RED_LED = 2;
const int YELLOW_LED = 5;
const int BUTTON_PIN = 4;

bool redActive = true;         // which LED is currently on
bool lastButtonState = HIGH;

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);

  digitalWrite(RED_LED, HIGH);   // start with red on
  digitalWrite(YELLOW_LED, LOW);
  Serial.println("Red LED on. Press the button to switch.");
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    redActive = !redActive;                              // switch sides
    digitalWrite(RED_LED, redActive ? HIGH : LOW);
    digitalWrite(YELLOW_LED, redActive ? LOW : HIGH);
    Serial.println(redActive ? "Red LED on" : "Yellow LED on");
    delay(50);
  }

  lastButtonState = buttonState;
}
