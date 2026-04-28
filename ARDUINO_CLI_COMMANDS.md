# Arduino CLI Commands

Use these commands from the repo directory:

```bash
cd /home/ubuntu/code/arduino-led-strip-ai-control
export PATH="$PATH:/home/ubuntu/code/arduino-led-strip-ai-control/bin"
```

## Check The Board

```bash
arduino-cli board list
```

Expected when the Uno is attached:

```text
Port         Protocol Type              Board Name  FQBN            Core
/dev/ttyACM0 serial   Serial Port (USB) Arduino UNO arduino:avr:uno arduino:avr
```

If no board appears, reattach it from Windows PowerShell:

```powershell
usbipd list
usbipd attach --wsl --busid <BUSID>
```

Then check again in WSL:

```bash
arduino-cli board list
```

## Compile

```bash
arduino-cli compile --fqbn arduino:avr:uno led_strip_patterns
```

## Upload

Use the port shown by `arduino-cli board list`.

For `/dev/ttyACM0`:

```bash
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno led_strip_patterns
```

If the board appears as `/dev/ttyUSB0`, use:

```bash
arduino-cli upload -p /dev/ttyUSB0 --fqbn arduino:avr:uno led_strip_patterns
```

## One-Line Compile And Upload

```bash
arduino-cli compile --fqbn arduino:avr:uno led_strip_patterns && arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno led_strip_patterns
```

## If Upload Says Permission Denied

Check your groups:

```bash
id
ls -l /dev/ttyACM0
```

Your user should be in the `dialout` group. If not:

```bash
sudo usermod -a -G dialout "$USER"
```

Then restart WSL from Windows PowerShell:

```powershell
wsl --shutdown
```

Reopen WSL and reattach the Arduino with `usbipd attach --wsl --busid <BUSID>`.
