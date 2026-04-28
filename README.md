# Arduino Uno LED Strip Patterns

This project contains a simple Arduino sketch for a 3-wire addressable LED strip. The tested strip is a 5V addressable strip with 65 LEDs.

## Wiring

Do not plug the strip in until you have checked the strip voltage/current requirements.

Typical 3-wire addressable strip wiring:

| Strip wire | Connect to |
| --- | --- |
| Red | Positive output of the strip's rated power supply, often 5V for WS2812B or 12V for WS2811 |
| Black | GND |
| Green | Arduino Uno digital pin 6, preferably through a 330-470 ohm resistor |

Important:

- Use a regulated power supply that matches the LED strip's voltage rating. Do not connect a 12V strip to the Arduino 5V pin, and do not connect 12V to the Arduino 5V pin.
- If the strip has more than a few LEDs, use a separate regulated power supply for the strip. Do not power a long LED strip from the Arduino 5V pin.
- Connect Arduino GND to the LED power supply GND. The data signal will not work reliably without a shared ground.
- Put a 1000 uF capacitor across the strip power input if you have one: capacitor `+` to 5V, capacitor `-` to GND.
- Start with low brightness. The sketch defaults to `BRIGHTNESS = 32`.
- The data wire usually has a direction arrow on the strip. Connect Arduino pin 6 to the input end, often marked `DIN`.

## Running

1. Open `led_strip_patterns/led_strip_patterns.ino` in the Arduino IDE.
2. Install the `FastLED` library from Library Manager.
3. `LED_COUNT` is set to 65 for the tested strip. Change it if you use a different strip.
4. If your strip is WS2811 instead of WS2812B, change `LED_TYPE` in the sketch to `WS2811`.
5. Select board `Arduino Uno`.
6. Select the Arduino USB port.
7. Upload.

If the LEDs do not respond, unplug power and verify the strip type, data direction, common ground, and `LED_COUNT`.

## WSL Uploads

If you are using WSL, see `WSL_ARDUINO.md` for USB pass-through, permissions, compile, and upload commands.

For the short command reference, see `ARDUINO_CLI_COMMANDS.md`.

## Wiring Guide

See `WIRING.md` for the LED strip wiring table, resistor placement, and power safety checks.

## Codex Mood Lamp

See `MOOD_LAMP.md` for the serial-controlled expressive sketch.

See `CODEX_MOOD_BRIDGE.md` for the failsafe bridge that future Codex sessions can use without depending on the Arduino being connected.

The bridge is implemented by `scripts/codex-mood`, `scripts/codex-mood-daemon`, and `scripts/install-codex-mood`.
