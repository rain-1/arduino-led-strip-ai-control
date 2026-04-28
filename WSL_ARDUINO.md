# Arduino Access From WSL

WSL does not receive USB serial devices automatically. Use `usbipd-win` on Windows to attach the Arduino to WSL, then make sure the WSL user can open the serial port.

## Windows Setup

Run PowerShell as Administrator:

```powershell
winget install usbipd
usbipd list
```

Find the Arduino `BUSID`, then bind and attach it:

```powershell
usbipd bind --busid <BUSID>
usbipd attach --wsl --busid <BUSID>
```

If the Arduino is unplugged or Windows is restarted, run the `attach` command again.

## WSL Permissions

In WSL, check that the board appears:

```bash
ls -l /dev/ttyACM* /dev/ttyUSB*
arduino-cli board list
```

For this Arduino Uno, the port showed up as:

```text
/dev/ttyACM0
```

The device is usually owned by `root:dialout`. Add your WSL user to `dialout`:

```bash
sudo usermod -a -G dialout "$USER"
```

Then fully restart WSL from Windows PowerShell:

```powershell
wsl --shutdown
```

Reopen WSL, reattach the Arduino with `usbipd attach --wsl --busid <BUSID>`, and verify that `id` includes `dialout`.

## Compile And Upload

From this repo:

```bash
export PATH="$PATH:/home/ubuntu/code/arduino-led-strip-ai-control/bin"
arduino-cli compile --fqbn arduino:avr:uno led_strip_patterns
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:avr:uno led_strip_patterns
```

If your board appears as `/dev/ttyUSB0`, use that port instead.

## Current Troubleshooting Note

The board was detected correctly:

```text
Port         Protocol Type              Board Name  FQBN            Core
/dev/ttyACM0 serial   Serial Port (USB) Arduino UNO arduino:avr:uno arduino:avr
```

Upload failed from this shell because the active user session did not include `dialout`:

```text
OS error: cannot open port /dev/ttyACM0: Permission denied
```

After adding the user to `dialout`, WSL must be restarted before the new group membership applies.
