# src/inspector/world/world_send.c

This file serves `world.send`. The value takes its room as the messages do: `docs/intern/inspector/world/world_messages.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `world_run_send(call)` | Refuses a read-only inspector, then reads the name, builds the value of the params into zeros, and sends it in one edit. |
