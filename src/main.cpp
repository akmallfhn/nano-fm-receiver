#include <Arduino.h>
#include <Wire.h>
#include <RDA5807.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_WIDTH   128
#define OLED_HEIGHT  64
#define OLED_ADDR    0x3C

#define PIN_SEEK_UP   2
#define PIN_SEEK_DOWN 3
#define PIN_VOL_UP    4
#define PIN_VOL_DOWN  5

#define FM_START_FREQ 10390  // 103.90 MHz, dalam satuan 10 kHz
#define VOLUME_MAX    15
#define DEBOUNCE_MS   200

RDA5807 rx;
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);

uint8_t volume = 6;
unsigned long lastDisplayUpdate = 0;

void showStatus();
bool buttonPressed(uint8_t pin);

void setup() {
  Wire.begin();

  pinMode(PIN_SEEK_UP, INPUT_PULLUP);
  pinMode(PIN_SEEK_DOWN, INPUT_PULLUP);
  pinMode(PIN_VOL_UP, INPUT_PULLUP);
  pinMode(PIN_VOL_DOWN, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    // OLED gagal init, tetap lanjut karena radio masih bisa jalan tanpa display
    for (;;) {
      digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
      delay(300);
    }
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  rx.setup();
  rx.setVolume(volume);
  rx.setFrequency(FM_START_FREQ);
  rx.setMono(false);

  showStatus();
}

void loop() {
  if (buttonPressed(PIN_SEEK_UP)) {
    rx.seek(RDA_SEEK_WRAP, RDA_SEEK_UP, showStatus);
    showStatus();
  }
  if (buttonPressed(PIN_SEEK_DOWN)) {
    rx.seek(RDA_SEEK_WRAP, RDA_SEEK_DOWN, showStatus);
    showStatus();
  }
  if (buttonPressed(PIN_VOL_UP)) {
    if (volume < VOLUME_MAX) volume++;
    rx.setVolume(volume);
    showStatus();
  }
  if (buttonPressed(PIN_VOL_DOWN)) {
    if (volume > 0) volume--;
    rx.setVolume(volume);
    showStatus();
  }

  if (millis() - lastDisplayUpdate > 1000) {
    showStatus();
    lastDisplayUpdate = millis();
  }
}

bool buttonPressed(uint8_t pin) {
  if (digitalRead(pin) == LOW) {
    delay(DEBOUNCE_MS);
    return digitalRead(pin) == LOW;
  }
  return false;
}

void showStatus() {
  uint16_t freq = rx.getFrequency();

  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print(freq / 100.0, 2);
  display.print(" MHz");

  display.setTextSize(1);
  display.setCursor(0, 24);
  display.print(rx.isStereo() ? "Stereo" : "Mono");

  display.setCursor(70, 24);
  display.print("RSSI:");
  display.print(rx.getRssi());

  display.setCursor(0, 40);
  display.print("Vol: ");
  display.print(volume);
  display.print("/");
  display.print(VOLUME_MAX);

  display.display();
}
