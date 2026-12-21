const int RED_LED = 2;
const int YELLOW_LED = 5;
const int BUTTON_PIN = 4;

bool redActive = true;
bool lastButtonState = HIGH;
int pressCount = 0;            // how many times the button was pressed

void setup() {
  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  Serial.begin(115200);

  digitalWrite(RED_LED, HIGH);
  digitalWrite(YELLOW_LED, LOW);
  Serial.println("Ready. Press the button!");
}

void loop() {
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    pressCount++;                                   // add 1

    Serial.print("Pressed ");                       // print the count
    Serial.print(pressCount);
    Serial.println(" times");

    redActive = !redActive;
    digitalWrite(RED_LED, redActive ? HIGH : LOW);
    digitalWrite(YELLOW_LED, redActive ? LOW : HIGH);
    delay(50);
  }

  lastButtonState = buttonState;
}
