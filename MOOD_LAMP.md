# Codex Mood Lamp

`codex_mood_lamp/codex_mood_lamp.ino` is a serial-controlled sketch for letting Codex, or a person at the terminal, signal what is happening during work.

The visual language is inspired by cephalopod and cuttlefish chromatophores: ripples, pulses, scanning bands, sudden blooms, and warning stripes.

## Upload

```bash
cd /home/ubuntu/code/arduino-led-strip-ai-control
export PATH="$PATH:/home/ubuntu/code/arduino-led-strip-ai-control/bin"
arduino-cli compile --fqbn arduino:avr:uno codex_mood_lamp
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno codex_mood_lamp
```

Use the port shown by:

```bash
arduino-cli board list
```

## Commands

Open the serial monitor at 115200 baud:

```bash
arduino-cli monitor -p /dev/ttyACM0 --config baudrate=115200
```

Then type one of these commands and press Enter:

| Command | Meaning | Pattern |
| --- | --- | --- |
| `idle` | Calm standby | dim teal cuttlefish shimmer |
| `thinking` | Reasoning or exploring | soft wandering chromatophore dots |
| `working` | Actively editing or integrating | flowing green-blue current |
| `compiling` | Running build or tests | amber chase lights |
| `success` | Completed step | bright green reef bloom, then back to idle |
| `blocked` | Waiting, missing device, or error | red warning stripes |
| `review` | Inspecting code or checking details | cool scanner sweep |
| `progress 42` | Progress estimate | fills 42 percent of the strip |

## Send Commands Without Monitor

If the monitor is not open, you can send a command directly:

```bash
printf 'thinking\n' > /dev/ttyACM0
printf 'progress 65\n' > /dev/ttyACM0
printf 'success\n' > /dev/ttyACM0
```

If that does not work, close any open serial monitor and try again. Only one process can usually use the serial port at a time.

## First Demo Sequence

```bash
printf 'thinking\n' > /dev/ttyACM0
sleep 5
printf 'working\n' > /dev/ttyACM0
sleep 5
printf 'compiling\n' > /dev/ttyACM0
sleep 4
printf 'progress 65\n' > /dev/ttyACM0
sleep 4
printf 'success\n' > /dev/ttyACM0
```
