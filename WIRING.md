# LED Strip Wiring

This guide assumes a 3-wire addressable LED strip with red, black, and green wires.

## Parts

- Arduino Uno
- LED strip
- External regulated power supply matching the LED strip voltage
- 470 ohm resistor for the data line
- Optional 1000 uF capacitor for the strip power input

Your resistor measured about 475 ohms, which is correct for a nominal 470 ohm resistor. The color code yellow-purple-brown means `47 x 10 = 470 ohms`.

## Connections

| LED strip wire | Connect to |
| --- | --- |
| Red | Positive output of the strip's rated power supply |
| Black | Power supply GND and Arduino GND |
| Green | Arduino Uno pin 6 through the 470 ohm resistor |

Data line:

```text
Arduino pin 6 -> 470 ohm resistor -> LED strip green/data input
```

Power/common ground:

```text
Power supply + -> LED strip red
Power supply - -> LED strip black
Arduino GND    -> LED strip black / power supply -
```

## Important Safety Notes

- Do not connect a 12V strip to the Arduino 5V pin.
- Do not connect 12V to any Arduino signal or power pin.
- Do not power a long LED strip from the Arduino 5V pin.
- Use a power supply that matches the strip's voltage rating.
- The Arduino data signal and the LED strip power supply must share GND.
- Keep brightness low until the strip is confirmed working.

## Resistor Placement

Put the 470 ohm resistor in series with the data wire. Either side is electrically fine, but placing it near the LED strip data input is preferred.

The resistor does not go between 5V and GND. It only goes in the data path.

## Data Direction

Most addressable strips have direction arrows or labels:

- `DIN` means data input
- `DOUT` means data output

Connect Arduino pin 6 to the `DIN` end. The strip will not work if data is connected to the wrong end.

## Optional Capacitor

If you have a large electrolytic capacitor, connect it across the strip power input:

```text
Capacitor + -> strip red / power supply +
Capacitor - -> strip black / power supply -
```

A common value is 1000 uF. Make sure the capacitor voltage rating is higher than the strip supply voltage.

## Before Powering On

Check these before applying power:

- Red wire is connected to the correct strip supply voltage.
- Black wire is connected to power supply GND.
- Arduino GND is connected to the same GND.
- Green wire goes through the resistor to Arduino pin 6.
- Data is connected to `DIN`, not `DOUT`.
- The sketch `LED_COUNT` matches your strip closely enough for testing.
