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
