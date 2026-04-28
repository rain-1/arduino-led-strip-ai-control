#include <FastLED.h>

#define DATA_PIN 6
#define LED_TYPE WS2812B
#define COLOR_ORDER GRB

const uint16_t LED_COUNT = 30;
const uint8_t BRIGHTNESS = 32;
const uint16_t FRAME_MS = 20;

CRGB leds[LED_COUNT];

void setup() {
  delay(1000);
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear(true);
}

void loop() {
  rainbowCycle(7000);
  colorWipe(CRGB::Red, 35);
  colorWipe(CRGB::Green, 35);
  colorWipe(CRGB::Blue, 35);
  comet(CRGB::White, 4500);
  breathing(CRGB::Purple, 4500);
  sparkle(CRGB::Aqua, 4500);
}

void rainbowCycle(uint32_t durationMs) {
  uint32_t started = millis();
  uint8_t hue = 0;

  while (millis() - started < durationMs) {
    fill_rainbow(leds, LED_COUNT, hue, 7);
    FastLED.show();
    hue++;
    delay(FRAME_MS);
  }
}

void colorWipe(const CRGB& color, uint16_t stepDelayMs) {
  FastLED.clear();

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    leds[i] = color;
    FastLED.show();
    delay(stepDelayMs);
  }

  delay(400);

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    leds[i] = CRGB::Black;
    FastLED.show();
    delay(stepDelayMs);
  }
}

void comet(const CRGB& color, uint32_t durationMs) {
  uint32_t started = millis();
  int16_t position = 0;

  while (millis() - started < durationMs) {
    fadeToBlackBy(leds, LED_COUNT, 45);
    leds[position] = color;
    FastLED.show();

    position = (position + 1) % LED_COUNT;
    delay(35);
  }
}

void breathing(const CRGB& color, uint32_t durationMs) {
  uint32_t started = millis();
  uint8_t phase = 0;

  while (millis() - started < durationMs) {
    uint8_t level = beatsin8(18, 8, 255, 0, phase);
    fill_solid(leds, LED_COUNT, color);
    FastLED.setBrightness(scale8(BRIGHTNESS, level));
    FastLED.show();
    delay(FRAME_MS);
  }

  FastLED.setBrightness(BRIGHTNESS);
}

void sparkle(const CRGB& color, uint32_t durationMs) {
  uint32_t started = millis();

  while (millis() - started < durationMs) {
    fadeToBlackBy(leds, LED_COUNT, 40);
    leds[random16(LED_COUNT)] = color;
    FastLED.show();
    delay(35);
  }

  FastLED.clear(true);
}
