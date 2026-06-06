# ESP-12E Wiring Notes

## Main Connections

| Function | NodeMCU Pin | GPIO |
|----------|-------------|------|
| Button input | D5 | GPIO14 |
| WS2812 data | D2 | GPIO4 |
| LED power | 3V | - |
| Ground | G | - |

## Wiring Table

| Component | Component Pin | Connect To | Notes |
|----------|---------------|------------|-------|
| Push button | one side | D5 | button input |
| Push button | opposite side | GND | uses internal pull-up |
| WS2812 LED | DIN / IN | D2 through 220Ω or 330Ω resistor | data input |
| WS2812 LED | VCC / + | 3V | power |
| WS2812 LED | GND / - | GND | common ground |

## Text-Based Wiring Diagram

```text
NodeMCU / ESP-12E

D5 (GPIO14) -------------------- Button -------------------- GND

D2 (GPIO4) ---- 220Ω/330Ω ---- WS2812 DIN / IN
3V -------------------------------- WS2812 VCC / +
GND ------------------------------- WS2812 GND / -
Button Logic
pinMode(BUTTON_PIN, INPUT_PULLUP);
not pressed = HIGH
pressed     = LOW

LED Notes
DIN / IN  → data input
VCC / +   → 3V
GND / -   → GND

Diagram Image Location
The final visual wiring diagram should be placed here:
docs/images/esp12e_wiring_diagram.png

