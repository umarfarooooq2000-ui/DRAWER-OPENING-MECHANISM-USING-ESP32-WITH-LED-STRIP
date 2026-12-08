#include "soc/gpio_reg.h"

#define CMD_OPEN        "*A#"
#define CMD_CLOSE       "*V#"

#define SENSOR_PIN      4     // Magnet Sensor -> D4 & GND
#define LED_DATA_PIN    13    // WS2811 DIN    -> D13 (G13)
#define ONBOARD_LED     2     // ESP32 Blue LED
#define NUM_LEDS        30    // Strip ICs

// Warm Orange (BRG Order for 12V WS2811)
#define WARM_R          255
#define WARM_G          80
#define WARM_B          0

uint8_t pixelBytes[NUM_LEDS * 3];
portMUX_TYPE wsMux = portMUX_INITIALIZER_UNLOCKED;

bool drawerOpen = false;
bool lastReading = false;
unsigned long lastDebounceTime = 0;

static inline uint32_t IRAM_ATTR getCycleCount() {
  uint32_t ccount;
  __asm__ __volatile__("rsr %0,ccount" : "=a" (ccount));
  return ccount;
}

void IRAM_ATTR sendWS2811(const uint8_t* data, int numBytes, uint32_t cpuMhz) {
  uint32_t pinMask = (1UL << LED_DATA_PIN);
  uint32_t t0h     = (cpuMhz * 35) / 100;
  uint32_t t1h     = (cpuMhz * 75) / 100;
  uint32_t period  = (cpuMhz * 125) / 100;

  portENTER_CRITICAL(&wsMux);
  uint32_t start = getCycleCount() - period;
  for (int i = 0; i < numBytes; i++) {
    uint8_t b = data[i];
    for (int bit = 7; bit >= 0; bit--) {
      uint32_t highTime = (b & (1 << bit)) ? t1h : t0h;
      while ((getCycleCount() - start) < period) {}
      start = getCycleCount();
      REG_WRITE(GPIO_OUT_W1TS_REG, pinMask);
      while ((getCycleCount() - start) < highTime) {}
      REG_WRITE(GPIO_OUT_W1TC_REG, pinMask);
    }
  }
  while ((getCycleCount() - start) < period) {}
  portEXIT_CRITICAL(&wsMux);
}

void setStripWarmOrange(bool turnOn) {
  for (int i = 0; i < NUM_LEDS; i++) {
    int idx = i * 3;
    if (turnOn) {
      // BRG order for 12V WS2811
      pixelBytes[idx + 0] = WARM_B;
      pixelBytes[idx + 1] = WARM_R;
      pixelBytes[idx + 2] = WARM_G;
    } else {
      pixelBytes[idx + 0] = 0;
      pixelBytes[idx + 1] = 0;
      pixelBytes[idx + 2] = 0;
    }
  }
  sendWS2811(pixelBytes, NUM_LEDS * 3, getCpuFrequencyMhz());
}

void setup() {
  Serial.begin(9600);
  pinMode(SENSOR_PIN, INPUT_PULLUP);
  pinMode(ONBOARD_LED, OUTPUT);
  pinMode(LED_DATA_PIN, OUTPUT);
  digitalWrite(LED_DATA_PIN, LOW);
  delay(50);

  // STARTUP TEST: Upload hote hi 2 second LED ON hogi!
  digitalWrite(ONBOARD_LED, HIGH);
  setStripWarmOrange(true);
  delay(2000);

  drawerOpen = (digitalRead(SENSOR_PIN) == HIGH);
  lastReading = drawerOpen;
  digitalWrite(ONBOARD_LED, drawerOpen ? HIGH : LOW);
  setStripWarmOrange(drawerOpen);
}

void loop() {
  unsigned long now = millis();
  bool reading = (digitalRead(SENSOR_PIN) == HIGH);

  if (reading != lastReading) {
    lastDebounceTime = now;
    lastReading = reading;
      // Har 100ms mein color lock rakhega (wire hilne par bhi color nahi badlega)
  static unsigned long lastRefresh = 0;
  if (drawerOpen && (now - lastRefresh > 100)) {
    lastRefresh = now;
    setStripWarmOrange(true);
  }
  }

  if ((now - lastDebounceTime) > 25) {
    if (reading != drawerOpen) {
      drawerOpen = reading;
      digitalWrite(ONBOARD_LED, drawerOpen ? HIGH : LOW);

      if (drawerOpen) {
        Serial.println(CMD_OPEN);      // **A#
        setStripWarmOrange(true);      // Instant Warm Orange ON
      } else {
        Serial.println(CMD_CLOSE);     // **V#
        setStripWarmOrange(false);     // Instant OFF
      }
    }
  }
}