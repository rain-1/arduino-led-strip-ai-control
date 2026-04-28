# Codex Mood Bridge

This document describes how to connect future Codex sessions to the LED strip in a failsafe way.

The goal is for Codex to express work state through the Arduino without making normal development depend on the Arduino being connected.

## Principle

LED updates must be best-effort only.

If the Arduino is unplugged, WSL loses USB access, the serial port changes, or the daemon is not running, Codex work should continue normally. Mood updates should never block commands, tests, edits, commits, or final responses.

## Recommended Architecture

Use a small local bridge instead of having every Codex command write directly to `/dev/ttyACM0`.

```text
Codex session -> codex-mood helper -> local daemon -> Arduino serial port -> LED strip
```

Implemented pieces:

```text
scripts/codex-mood
scripts/codex-mood-daemon
scripts/install-codex-mood
```

The install script symlinks the commands into:

```text
~/.local/bin/codex-mood
~/.local/bin/codex-mood-daemon
```

If WSL user systemd is available, it also installs and starts a user service named `codex-mood.service`.

## Why Use A Daemon

The daemon should own the Arduino serial connection because:

- Opening the Uno serial port can reset the Arduino.
- Only one process can usually use the serial port at a time.
- Direct writes can fail when WSL loses the USB device.
- Reconnect logic belongs in one place.
- Codex calls should be fast and disposable.

## Helper Behavior

`codex-mood` should be a tiny command used by Codex sessions:

```bash
codex-mood thinking
codex-mood working
codex-mood compiling
codex-mood success
codex-mood blocked
codex-mood progress 65
```

Required behavior:

- Exit `0` even if the Arduino is missing.
- Use a short timeout, around 100 ms.
- Avoid stderr noise unless debug mode is enabled.
- Never prompt for input.
- Never run `sudo`.
- Never start long blocking work in the foreground.

## Daemon Behavior

`codex-mood-daemon` should:

- Open the Arduino port at `115200` baud.
- Keep the port open while running.
- Accept commands from a Unix socket, FIFO, or local loopback socket.
- Send one newline-terminated command to the Arduino.
- Reconnect if `/dev/ttyACM0` disappears and later returns.
- Optionally try `/dev/ttyUSB0` if `/dev/ttyACM0` is absent.
- Log quietly to a file, not to Codex command output.

The daemon supports an explicit port override:

```bash
codex-mood-daemon --port /dev/ttyACM0
```

By default it tries `/dev/ttyACM0`, then `/dev/ttyUSB0`.

## Install

From this repo:

```bash
./scripts/install-codex-mood
```

When systemd user services are available, check the daemon with:

```bash
systemctl --user status codex-mood.service
tail -n 50 /tmp/codex-mood.log
```

Restart it with:

```bash
systemctl --user restart codex-mood.service
```

If systemd user services are not available, start the daemon manually:

```bash
nohup ~/.local/bin/codex-mood-daemon >/tmp/codex-mood-daemon.out 2>&1 &
```

## Use

After install:

```bash
codex-mood thinking
codex-mood working
codex-mood compiling
codex-mood progress 65
codex-mood success
```

The helper returns success even when the daemon or Arduino is unavailable.

## Mood States

These states are currently implemented by `codex_mood_lamp/codex_mood_lamp.ino`:

| Command | Intended use |
| --- | --- |
| `idle` | Calm standby, between tasks |
| `thinking` | Reading, reasoning, planning, searching |
| `working` | Editing files or integrating changes |
| `compiling` | Running compile, test, upload, or verification commands |
| `success` | A step completed successfully |
| `blocked` | Waiting on missing device, permission issue, failing dependency, or user input |
| `review` | Inspecting code, checking diffs, reviewing details |
| `progress N` | Show approximate progress from 0 to 100 |

## Future Codex Session Guidance

Future Codex sessions can be told:

```text
When useful, call `codex-mood <state>` to update the LED strip.
This command is best-effort. Never let mood updates block, fail, or slow down the main task.
Use `thinking` while exploring, `working` while editing, `compiling` while running verification, `success` when a step completes, and `blocked` when waiting on something external.
```

For a repo-local instruction, add this to `AGENTS.md`:

```text
If `codex-mood` is available, use it opportunistically to reflect work state on the LED strip.
Treat it as best-effort only: ignore failures, do not retry aggressively, and never let it block normal work.
```

## Minimal Fallback Helper

This is not the preferred long-term approach, but it is useful as a quick fallback when no daemon exists:

```bash
#!/usr/bin/env bash
set +e

command="${*:-idle}"
port="${CODEX_MOOD_PORT:-/dev/ttyACM0}"

if [ -e "$port" ]; then
  timeout 0.1s sh -c "printf '%s\n' \"\$0\" > \"\$1\"" "$command" "$port" >/dev/null 2>&1 || true
fi

exit 0
```

This helper intentionally ignores all errors. It may reset the Arduino when the port is opened, so the daemon approach is still preferred.

## WSL Notes

The daemon can start automatically inside WSL, but Windows USB passthrough is separate.

In WSL, USB access still depends on Windows `usbipd` attaching the Arduino:

```powershell
usbipd list
usbipd attach --wsl --busid <BUSID>
```

That means automatic startup has two layers:

- WSL layer: `codex-mood.service` can start automatically when the WSL user systemd session starts.
- Windows layer: the Arduino must still be attached to WSL with `usbipd`.

The daemon is designed to wait quietly when the Arduino is not attached. After Windows attaches the device, the daemon should reconnect on its own.

For fully automatic USB passthrough, create a Windows Scheduled Task that runs at login and calls:

```powershell
usbipd attach --wsl --busid <BUSID>
```

The `BUSID` can change if the Arduino is moved to a different USB port, so keep `usbipd list` handy.

The WSL user must be in `dialout`:

```bash
id
sudo usermod -a -G dialout "$USER"
```

After changing groups, restart WSL:

```powershell
wsl --shutdown
```

The bridge must tolerate the Arduino disappearing whenever WSL shuts down, Windows sleeps, the USB cable is unplugged, or `usbipd` detaches the device.

## Done Criteria For A Real Bridge

A production-ready bridge is done when:

- `codex-mood thinking` returns immediately with or without the Arduino connected.
- The daemon reconnects after unplug/replug.
- The daemon does not spam terminal output.
- The helper never exits nonzero during normal missing-device cases.
- The Arduino does not reset on every mood update.
- Future Codex sessions can use the helper without knowing the serial port details.
