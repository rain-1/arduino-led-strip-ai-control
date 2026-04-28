# Repository Instructions

If `codex-mood` is available, use it opportunistically to reflect work state on the LED strip.

Treat mood updates as best-effort only:

- Ignore failures.
- Do not retry aggressively.
- Do not let mood updates block normal work.
- Use `thinking` while exploring.
- Use `working` while editing.
- Use `compiling` while running compile, upload, or verification commands.
- Use `success` when a step completes.
- Use `blocked` when waiting on a missing device, permission issue, dependency, or user input.
