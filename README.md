# ESP-12E CNC Edge Node Hardware Test

This repository contains the first hardware validation step of an IoT-based CNC monitoring project. The goal is to test a single **ESP-12E / NodeMCU V3 edge node** with a push button and a WS2812 RGB LED before moving to the full CNC monitoring architecture.

In the final project, ESP-12E devices will represent CNC edge nodes, an ESP32 will act as a gateway, and a macOS computer will run the MQTT broker, database, and web dashboard.

---

## Project Context

Planned CNC IoT architecture:

```text
ESP-12E edge nodes
        ↓
ESP32 gateway
        ↓
MQTT
        ↓
macOS central computer
        ↓
HTTP / WebSocket dashboard
```

This repository currently focuses only on the first hardware test:

```text
ESP-12E + Push Button + WS2812 RGB LED
```

This test verifies that the ESP-12E can:

- read a physical button input
- control an RGB status LED
- switch between simulated CNC node states
- provide a clean pin mapping for future CNC data simulation logic

---

## Current Test Purpose

This hardware test simulates a basic CNC node state.

| State | Meaning |
|---|---|
| `STOPPED` | CNC node is idle / data transmission is stopped |
| `RUNNING` | CNC node is active / data transmission would be running |

The push button toggles the state. The WS2812 RGB LED shows the current state visually.

---

## Features

- ESP-12E / NodeMCU V3 hardware test
- Push button input using the internal pull-up resistor
- WS2812 RGB LED status indicator
- Button debounce handling
- Serial Monitor status output
- Clean pin mapping for future MQTT / ESP32 gateway integration

---

## Hardware Components

| Component | Quantity | Description |
|---|---:|---|
| NodeMCU V3 / ESP-12E / ESP8266 board | 1 | Main microcontroller board |
| WS2812 RGB LED | 1 | Status indicator LED |
| 4-pin push button | 1 | State toggle input |
| 220Ω or 330Ω resistor | 1 | Used on the WS2812 data line |
| Breadboard | 1 | Circuit prototyping |
| Jumper wires | Several | Circuit connections |
| MicroUSB cable | 1 | Power and programming |

Optional for later stages:

| Component | Purpose |
|---|---|
| 100 µF capacitor | Power stabilization for WS2812 LED |
| External 5V supply | Useful when multiple LEDs or modules are added |

For this single-LED test, the capacitor is not mandatory.

---

## Software Requirements

| Software / Package | Purpose |
|---|---|
| Arduino IDE 2.x | Writing and uploading firmware |
| ESP8266 board package | NodeMCU / ESP-12E board support |
| Adafruit NeoPixel library | WS2812 RGB LED control |
| Serial Monitor | Debugging and state observation |

---

## Arduino IDE Setup

### 1. Install ESP8266 Board Package

In Arduino IDE, open:

```text
Arduino IDE → Settings / Preferences
```

Add the following URL to **Additional Boards Manager URLs**:

```text
https://arduino.esp8266.com/stable/package_esp8266com_index.json
```

Then open Boards Manager and install:

```text
esp8266 by ESP8266 Community
```

### 2. Install Required Library

Open Library Manager and install:

```text
Adafruit NeoPixel by Adafruit
```

The sketch uses:

```cpp
#include <Adafruit_NeoPixel.h>
```

### 3. Select Board

Use the following board configuration in Arduino IDE:

```text
Board: NodeMCU 1.0 (ESP-12E Module)
Upload Speed: 115200
Port: USB serial port detected by macOS
```

The port name may look similar to:

```text
/dev/cu.usbserial-xxxx
/dev/cu.wchusbserial-xxxx
```

---

## Pin Mapping

The firmware is written according to the following pin assignment.

| Function | NodeMCU Pin | ESP8266 GPIO | Used In Code |
|---|---|---:|---|
| Push button input | D5 | GPIO14 | `BUTTON_PIN 14` |
| WS2812 data input | D2 | GPIO4 | `LED_PIN 4` |
| LED power | 3V | - | - |
| Ground | G / GND | - | - |

---

## Wiring Table

| Component | Component Pin | Connect To | Notes |
|---|---|---|---|
| Push button | One side | D5 | Button input |
| Push button | Opposite side | GND | Internal pull-up is used |
| WS2812 LED | DIN / IN | D2 through 220Ω or 330Ω resistor | Data input |
| WS2812 LED | VCC / + | 3V | LED power |
| WS2812 LED | GND / - | GND | Common ground |

Important notes:

- Connect the WS2812 data wire to **DIN / IN**.
- Do not connect the ESP-12E data wire to **DOUT / OUT**.
- The button must be connected between **D5** and **GND**.
- The sketch uses `INPUT_PULLUP`, so no external pull-up resistor is required.

---

## Text-Based Wiring Diagram

```text
NodeMCU / ESP-12E

D5 / GPIO14  -------------------- Push Button -------------------- GND

D2 / GPIO4   ---- 220Ω or 330Ω ---- WS2812 DIN / IN

3V           ---------------------- WS2812 VCC / +

GND          ---------------------- WS2812 GND / -
```

---

## Circuit Diagram

The final visual circuit diagram should be placed here:

```text
docs/images/esp12e_wiring_diagram.png
```

Recommended Markdown usage:

```md
![ESP-12E Wiring Diagram](docs/images/esp12e_wiring_diagram.png)
```

Additional wiring notes can be stored here:

```text
docs/schematics/esp12e_wiring_notes.md
```

---

## Firmware Location

The Arduino sketch is located at:

```text
src/esp12e_button_ws2812_test/esp12e_button_ws2812_test.ino
```

---

## Firmware Code

```cpp
#include <Adafruit_NeoPixel.h>

#define BUTTON_PIN 14   // NodeMCU D5 = GPIO14
#define LED_PIN 4       // NodeMCU D2 = GPIO4
#define NUM_LEDS 1

Adafruit_NeoPixel led(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

bool running = false;

bool lastReading = HIGH;
bool stableButtonState = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setColor(uint8_t r, uint8_t g, uint8_t b) {
  led.setPixelColor(0, led.Color(r, g, b));
  led.show();
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  led.begin();
  led.setBrightness(40);
  led.show();

  Serial.println("ESP-12E Button + WS2812 Test Started");
  Serial.println("Initial state: STOPPED");

  setColor(0, 0, 40);     // Blue: startup
  delay(1000);

  setColor(40, 10, 0);    // Orange-red: stopped
}

void loop() {
  bool reading = digitalRead(BUTTON_PIN);

  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != stableButtonState) {
      stableButtonState = reading;

      if (stableButtonState == LOW) {
        running = !running;

        if (running) {
          Serial.println("Button pressed: RUNNING");
          setColor(0, 40, 0);    // Green
        } else {
          Serial.println("Button pressed: STOPPED");
          setColor(40, 10, 0);   // Orange-red
        }
      }
    }
  }

  lastReading = reading;
}
```

---

## LED Behavior

| LED Color | Meaning |
|---|---|
| Blue | Startup / boot state |
| Orange-red | Stopped / idle |
| Green | Running |

Expected behavior after upload:

1. The LED turns blue briefly after startup.
2. The LED changes to orange-red.
3. Pressing the button changes the LED to green.
4. Pressing the button again changes the LED back to orange-red.

---

## Button Behavior

The button toggles the node state.

| Button Action | Result |
|---|---|
| First press | `STOPPED` → `RUNNING` |
| Second press | `RUNNING` → `STOPPED` |
| Next presses | State keeps toggling |

Because the button pin uses `INPUT_PULLUP`:

| Physical State | Digital Reading |
|---|---|
| Not pressed | `HIGH` |
| Pressed | `LOW` |

---

## Serial Monitor

Open Serial Monitor at:

```text
115200 baud
```

Example output:

```text
ESP-12E Button + WS2812 Test Started
Initial state: STOPPED
Button pressed: RUNNING
Button pressed: STOPPED
```

---

## Repository Structure

```text
esp12e-cnc-node-test/
├── README.md
├── .gitignore
├── docs/
│   ├── images/
│   │   ├── .gitkeep
│   │   └── esp12e_wiring_diagram.png
│   └── schematics/
│       └── esp12e_wiring_notes.md
└── src/
    └── esp12e_button_ws2812_test/
        └── esp12e_button_ws2812_test.ino
```

---

## Upload Instructions

1. Connect the NodeMCU / ESP-12E board to the computer using a MicroUSB cable.
2. Open Arduino IDE.
3. Select `NodeMCU 1.0 (ESP-12E Module)`.
4. Select the correct USB serial port.
5. Install the ESP8266 board package.
6. Install the Adafruit NeoPixel library.
7. Open the `.ino` file.
8. Upload the sketch.
9. Open Serial Monitor at `115200`.
10. Press the button and observe the LED color change.

---

## Troubleshooting

### LED does not turn on

Check the following:

- WS2812 `VCC` is connected to `3V`
- WS2812 `GND` is connected to `GND`
- WS2812 `DIN / IN` is connected to `D2`
- The resistor is placed between `D2` and `DIN`
- The wire is not connected to `DOUT / OUT` by mistake

### Button does not work

Check the following:

- One side of the button is connected to `D5`
- The opposite side is connected to `GND`
- The button is placed correctly on the breadboard
- If using a 4-pin tactile button, rotate it by 90 degrees and test again

### Board is not detected by macOS

Possible causes:

- USB cable only supports charging
- CH340 / CP210x driver may be required
- Wrong USB port selected in Arduino IDE

---

## Notes

- The WS2812 LED is powered from the `3V` pin for this single-LED test.
- Brightness is intentionally kept low in the firmware.
- External power is not required for this basic test.
- A capacitor is recommended for larger LED setups, but it is not required for this minimal test.
- This repository does not yet include MQTT, ESP-NOW, or ESP32 gateway communication.

---

## Future Work

This test will be extended in later stages to support:

- CNC node state simulation
- ESP-12E to ESP32 gateway communication
- MQTT publishing from ESP32 to macOS
- Local dashboard integration
- Real-time CNC telemetry visualization
- Button-controlled data transmission start / stop logic

The planned full project repository will be versioned separately as:

```text
cnc-iot-monitoring-system
```

---

## Project Status

Current status:

```text
v0.1 - ESP-12E button and WS2812 LED hardware test
```

Completed:

- Basic ESP-12E wiring
- Button input test
- WS2812 LED output test
- Local firmware upload with Arduino IDE

Next step:

- Add visual circuit diagram
- Push this test repository to GitHub
- Continue with ESP32 gateway testing in the main project repository

---

## License

This project can be released under the MIT License.
