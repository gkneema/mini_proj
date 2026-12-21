# Room Monitor

My second ESP32 project: reading temperature and humidity from a DHT22 sensor, then showing the room's status with LEDs. Built and tested in the [Wokwi](https://wokwi.com) online simulator.

Each step has its own folder with:
- `sketch.ino`: the Arduino code
- `diagram.json`: the Wokwi circuit (parts and wiring)
- `libraries.txt`: the libraries the project needs (Wokwi installs them automatically)
- `screenshot.png`: the circuit running in the simulator

## How to run any step

1. Open a new ESP32 project: https://wokwi.com/projects/new/esp32
2. Paste the step's `diagram.json` into the **diagram.json** tab.
3. Paste the step's `sketch.ino` into the **sketch.ino** tab.
4. Add the library: **Library Manager** tab → **+** → search **DHT sensor** → pick **DHT sensor library for ESPx**. (This creates the same `libraries.txt` as in the folder.)
5. Press the green **▶** button.
6. While it runs, **click the DHT22** to get temperature and humidity sliders, and drag them to test different conditions.

## Parts

| Part | Quantity | Notes |
|---|---|---|
| ESP32 DevKit C v4 | 1 | The microcontroller |
| DHT22 sensor | 1 | Temperature and humidity |
| LEDs (red, green, blue) | 3 | Steps 3–4 |
| 220 Ω resistor | 3 | One per LED, limits the current |

## Wiring

| From | To | Purpose |
|---|---|---|
| DHT22 VCC | 3V3 | Sensor power (3.3 V) |
| DHT22 SDA (data) | GPIO 15 | Sensor readings |
| DHT22 GND | GND | Ground |
| GPIO 2 | 220 Ω resistor → red LED → GND | Too hot / humidity alarm |
| GPIO 4 | 220 Ω resistor → green LED → GND | Comfortable |
| GPIO 5 | 220 Ω resistor → blue LED → GND | Too cold |

---

## Step 1: Read the sensor

**Folder:** [`01_read_sensor`](01_read_sensor)

Reads the DHT22 every 2 seconds and prints the temperature and humidity.

![Read sensor](01_read_sensor/screenshot.png)

**What I learned**
- A **library** is ready-made code for talking to a device. `#include "DHTesp.h"` loads it.
- An **object** (`DHTesp dht;`) is a named helper; `dht.getTempAndHumidity()` asks it for both readings.
- `isnan()` checks whether a reading failed. Real sensors sometimes fail, so good code always checks.
- The DHT22 can only give a new reading every 2 seconds.

---

## Step 2: Challenges, Fahrenheit and comfort message

**Folder:** [`02_challenge_fahrenheit_and_comfort`](02_challenge_fahrenheit_and_comfort)

Also prints the temperature in °F and a comfort message: "Too hot!" above 30 °C, "Too cold!" below 18 °C, otherwise "Comfortable". The screenshot shows the slider set to 35 °C.

![Fahrenheit and comfort](02_challenge_fahrenheit_and_comfort/screenshot.png)

**What I learned**
- `float` stores decimal numbers. Writing `9.0 / 5.0` instead of `9 / 5` avoids whole-number division (`9 / 5` is `1` in C++).
- `if / else if / else` chooses between more than two outcomes; the checks run top to bottom and stop at the first true one.
- Boundary values matter: exactly 30 °C and exactly 18 °C both count as "Comfortable", because `>` and `<` don't include the limit itself.

---

## Step 3: LED alerts

**Folder:** [`03_led_alerts`](03_led_alerts)

Three LEDs show the room's status like a traffic light: red = too hot, green = comfortable, blue = too cold.

![LED alerts](03_led_alerts/screenshot.png)

**What I learned**
- Writing my own **function**: `showComfort(int ledToTurnOn)` turns all LEDs off, then turns on the one passed in. The value passed in is a **parameter**.
- **Named constants** (`HOT_LIMIT`, `COLD_LIMIT`) instead of "magic numbers" buried in the code, so a limit can be changed in one place.
- Several LEDs can share one GND pin.

---

## Step 4: Challenges, humidity alert and new limits

**Folder:** [`04_challenge_humidity_alert`](04_challenge_humidity_alert)

When humidity goes above 70 %, the red LED blinks four times, whatever the temperature, then the temperature LED comes back. The screenshot shows 80 % humidity: green steady (comfortable) with red caught mid-blink.

![Humidity alert](04_challenge_humidity_alert/screenshot.png)

**What I learned**
- Humidity is a **separate question** from temperature, so it gets its own `if` rather than another `else if`.
- The `for` loop repeats code a set number of times: `for (int i = 0; i < 4; i++)` runs 4 times.
- Separating **deciding** (store the chosen LED in `comfortLed`) from **acting** makes it easy to restore the LED after blinking.
- The blinking (4 × 500 ms) replaces the 2-second wait, so the sensor is still read every 2 seconds.
- An **early `return`** exits `loop()` when the reading fails.
- Changing `HOT_LIMIT` to `28.0` moves the "too hot" boundary everywhere at once.

---

## Next step

Project 3: a Wi-Fi weather station. The ESP32 serves a web page with the readings, so they can be checked from a phone.
