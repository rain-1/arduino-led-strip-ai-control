#include <FastLED.h>

#define DATA_PIN 6
#define LED_TYPE WS2812B
#define COLOR_ORDER GRB

const uint16_t LED_COUNT = 65;
const uint8_t BRIGHTNESS = 40;
const uint16_t FRAME_MS = 25;

CRGB leds[LED_COUNT];

enum MoodMode {
  MODE_IDLE,
  MODE_THINKING,
  MODE_WORKING,
  MODE_COMPILING,
  MODE_SUCCESS,
  MODE_BLOCKED,
  MODE_REVIEW,
  MODE_PROGRESS
};

MoodMode mode = MODE_IDLE;
uint8_t progressPercent = 0;
uint32_t lastFrameAt = 0;
uint32_t modeStartedAt = 0;
uint16_t frame = 0;
String inputLine;

void setup() {
  delay(1000);
  Serial.begin(115200);
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(BRIGHTNESS);
  FastLED.clear(true);
  setMode(MODE_IDLE);
  Serial.println(F("Codex mood lamp ready. Try: idle, thinking, working, compiling, success, blocked, review, progress 42"));
}

void loop() {
  readSerialCommands();

  if (millis() - lastFrameAt < FRAME_MS) {
    return;
  }

  lastFrameAt = millis();
  frame++;

  switch (mode) {
    case MODE_IDLE:
      idleCuttlefish();
      break;
    case MODE_THINKING:
      thinkingChromatophores();
      break;
    case MODE_WORKING:
      workingCurrent();
      break;
    case MODE_COMPILING:
      compilingChase();
      break;
    case MODE_SUCCESS:
      successBloom();
      break;
    case MODE_BLOCKED:
      blockedSignal();
      break;
    case MODE_REVIEW:
      reviewScanner();
      break;
    case MODE_PROGRESS:
      progressReef();
      break;
  }

  FastLED.show();
}

void readSerialCommands() {
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      if (inputLine.length() > 0) {
        handleCommand(inputLine);
        inputLine = "";
      }
      continue;
    }

    if (inputLine.length() < 48) {
      inputLine += c;
    }
  }
}

void handleCommand(String command) {
  command.trim();
  command.toLowerCase();

  if (command == "idle") {
    setMode(MODE_IDLE);
  } else if (command == "thinking" || command == "think") {
    setMode(MODE_THINKING);
  } else if (command == "working" || command == "work") {
    setMode(MODE_WORKING);
  } else if (command == "compiling" || command == "compile") {
    setMode(MODE_COMPILING);
  } else if (command == "success" || command == "done") {
    setMode(MODE_SUCCESS);
  } else if (command == "blocked" || command == "error") {
    setMode(MODE_BLOCKED);
  } else if (command == "review") {
    setMode(MODE_REVIEW);
  } else if (command.startsWith("progress")) {
    progressPercent = constrain(command.substring(8).toInt(), 0, 100);
    setMode(MODE_PROGRESS);
  } else {
    Serial.print(F("Unknown command: "));
    Serial.println(command);
    return;
  }

  Serial.print(F("Mode: "));
  Serial.println(command);
}

void setMode(MoodMode newMode) {
  mode = newMode;
  modeStartedAt = millis();
  frame = 0;
  FastLED.setBrightness(BRIGHTNESS);
}

void idleCuttlefish() {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    uint8_t wave = sin8((i * 9) + (frame * 2));
    uint8_t sparkle = inoise8(i * 28, frame * 6);
    uint8_t hue = 124 + scale8(wave, 28);
    uint8_t value = 22 + scale8(sparkle, 75);
    leds[i] = CHSV(hue, 185, value);
  }
}

void thinkingChromatophores() {
  fadeToBlackBy(leds, LED_COUNT, 28);

  for (uint8_t dot = 0; dot < 4; dot++) {
    uint16_t pos = beatsin16(8 + dot, 0, LED_COUNT - 1, 0, dot * 16000);
    uint8_t hue = 145 + dot * 14;
    leds[pos] += CHSV(hue, 210, 180);
  }

  addSoftPulse(CHSV(190, 120, 55));
}

void workingCurrent() {
  for (uint16_t i = 0; i < LED_COUNT; i++) {
    uint8_t wave = sin8((i * 13) - (frame * 5));
    uint8_t hue = 105 + scale8(wave, 55);
    leds[i] = CHSV(hue, 220, 35 + scale8(wave, 145));
  }

  uint16_t head = frame % LED_COUNT;
  leds[head] = CHSV(170, 95, 255);
  leds[(head + LED_COUNT - 1) % LED_COUNT] += CHSV(155, 140, 170);
}

void compilingChase() {
  fadeToBlackBy(leds, LED_COUNT, 38);

  for (uint8_t k = 0; k < 5; k++) {
    uint16_t pos = ((frame * 2) + (k * 13)) % LED_COUNT;
    leds[pos] = CHSV(32 + k * 5, 245, 230);
  }
}

void successBloom() {
  uint32_t age = millis() - modeStartedAt;
  uint8_t pulse = beatsin8(22, 80, 255);

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    uint8_t wave = sin8((i * 10) + (frame * 7));
    leds[i] = CHSV(92 + scale8(wave, 24), 205, scale8(pulse, 190));
  }

  if (age > 7000) {
    setMode(MODE_IDLE);
  }
}

void blockedSignal() {
  uint8_t blink = (frame / 10) % 2 ? 170 : 45;

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    uint8_t stripe = ((i + frame / 3) % 8) < 3 ? blink : 18;
    leds[i] = CHSV(0, 235, stripe);
  }
}

void reviewScanner() {
  fill_solid(leds, LED_COUNT, CHSV(178, 130, 24));

  uint16_t scan = beatsin16(18, 0, LED_COUNT - 1);
  for (int8_t offset = -3; offset <= 3; offset++) {
    int16_t pos = scan + offset;
    if (pos >= 0 && pos < LED_COUNT) {
      uint8_t value = 255 - abs(offset) * 45;
      leds[pos] = CHSV(205, 70, value);
    }
  }
}

void progressReef() {
  uint16_t litCount = map(progressPercent, 0, 100, 0, LED_COUNT);

  for (uint16_t i = 0; i < LED_COUNT; i++) {
    if (i < litCount) {
      uint8_t wave = sin8((i * 11) + (frame * 4));
      leds[i] = CHSV(112 + scale8(wave, 45), 210, 90 + scale8(wave, 120));
    } else {
      leds[i] = CHSV(160, 120, 14);
    }
  }

  if (litCount > 0 && litCount < LED_COUNT) {
    leds[litCount - 1] = CHSV(48, 180, 255);
  }
}

void addSoftPulse(const CHSV& color) {
  uint8_t pulse = beatsin8(10, 0, 90);

  for (uint16_t i = 0; i < LED_COUNT; i += 2) {
    leds[i] += CHSV(color.hue, color.sat, scale8(color.val, pulse));
  }
}
