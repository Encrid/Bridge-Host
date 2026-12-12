# src/inspector/world/world_send.c

This file serves `world.send`. The value takes its room as the messages do: `docs/intern/inspector/world/world_messages.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `send(wd, t, value)` | Writes the value into zeros, then sends it in one edit, as the module of `identity`. |
| `world_run_send(call)` | Refuses a read-only inspector, then reads the name, and sends the value of the params. |
