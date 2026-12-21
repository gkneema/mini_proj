# Blink and Button

My first ESP32 project: controlling LEDs with code and reading a push button. Everything was built and tested in the [Wokwi](https://wokwi.com) online simulator, so no physical hardware was needed.

Each step has its own folder with:
- `sketch.ino`: the Arduino code
- `diagram.json`: the Wokwi circuit (parts and wiring)
- `screenshot.png`: the circuit running in the simulator

## How to run any step

1. Open a new ESP32 project: https://wokwi.com/projects/new/esp32
2. Paste the step's `diagram.json` into the **diagram.json** tab.
3. Paste the step's `sketch.ino` into the **sketch.ino** tab.
4. Press the green **▶** button to start the simulation.

## Parts

| Part | Quantity | Notes |
|---|---|---|
| ESP32 DevKit C v4 | 1 | The microcontroller |
| LED (red) | 1 | Steps 1–5 |
| LED (yellow) | 1 | Steps 4–5 |
| 220 Ω resistor | 1–2 | One per LED, limits the current |
| Push button | 1 | Input |

## Wiring

| From | To | Purpose |
|---|---|---|
| GPIO 2 | 220 Ω resistor → red LED anode (A) | Red LED output |
| Red LED cathode (C) | GND | Completes the red LED circuit |
| GPIO 4 | Push button | Button input (uses the internal pull-up) |
| Push button (other side) | GND | Pressing the button pulls GPIO 4 LOW |
| GPIO 5 | 220 Ω resistor → yellow LED anode (A) | Yellow LED output (steps 4–5) |
| Yellow LED cathode (C) | GND | Completes the yellow LED circuit |

---

## Step 1: Blink

**Folder:** [`01_blink`](01_blink)

The LED turns on for half a second, then off for half a second, forever.

![Blink](01_blink/screenshot.png)

**What I learned**
- `setup()` runs once at start-up; `loop()` runs over and over.
- `pinMode(pin, OUTPUT)` sets a pin to send power out.
- `digitalWrite(pin, HIGH/LOW)` turns the pin on or off.
- `delay(ms)` pauses the program for that many milliseconds.

---

## Step 2: Button toggle

**Folder:** [`02_button_toggle`](02_button_toggle)

Each press of the button switches the LED on or off and prints `LED ON` or `LED OFF`.

![Button toggle](02_button_toggle/screenshot.png)

**What I learned**
- `INPUT_PULLUP` makes the pin read HIGH normally and LOW when the button connects it to GND.
- `digitalRead(pin)` checks whether a pin is HIGH or LOW.
- Remembering the last button state (`lastButtonState`) lets the code react once per press, instead of the whole time the button is held.
- A short `delay(50)` ignores button "bounce", the rapid flickering of a real button's contacts.

---

## Step 3: Challenge 1, hold to blink

**Folder:** [`03_challenge1_hold_to_blink`](03_challenge1_hold_to_blink)

The LED blinks while the button is held down and stays off when it's released.

![Hold to blink](03_challenge1_hold_to_blink/screenshot.png)

**What I learned**
- Using `if ... else` to choose between two actions.
- The difference between reacting to the *moment* of a press (step 2) and to whether the button is pressed *right now* (this step).
- `delay()` blocks the program: if the button is released mid-blink, the blink finishes before the LED stops.

---

## Step 4: Challenge 2, two LEDs

**Folder:** [`04_challenge2_two_leds`](04_challenge2_two_leds)

A second (yellow) LED on GPIO 5. Each press switches which LED is on.

![Two LEDs](04_challenge2_two_leds/screenshot.png)

**What I learned**
- Adding parts and wires to a circuit in Wokwi.
- An LED's anode (A) goes towards the pin and its cathode (C) goes to GND.
- The ternary operator: `condition ? valueIfTrue : valueIfFalse` is a short if/else.
- One `bool` variable can keep two outputs in opposite states.

---

## Step 5: Challenge 3, press counter

**Folder:** [`05_challenge3_press_counter`](05_challenge3_press_counter)

Same circuit as step 4. The program also counts every press and prints `Pressed 1 times`, `Pressed 2 times`, and so on.

![Press counter](05_challenge3_press_counter/screenshot.png)

**What I learned**
- `int` stores whole numbers, and `pressCount++` adds 1.
- `Serial.print()` stays on the same line; `Serial.println()` ends the line.
- A **global variable** (declared outside `loop()`) keeps its value for as long as the board runs. One declared inside `loop()` would reset every time.

---

## Next steps

- Fix the grammar so one press prints "Pressed 1 time".
- Blink both LEDs together on every 5th press (`pressCount % 5 == 0`).
- Add a second button to reset the counter.
- Project 2: read a temperature and humidity sensor (DHT22).
