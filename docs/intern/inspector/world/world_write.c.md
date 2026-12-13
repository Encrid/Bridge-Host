# src/inspector/world/world_write.c

This file holds the steps that each method that changes the world shares. Each change goes to the source in one edit, as the module of `identity`.

## Functions

| Function | Result |
| --- | --- |
| `world_check_writer(call)` | Refuses a read-only inspector: one whose host names no module. |
| `world_build(wd, t, value, out)` | Takes the room of one value from the top. It copies `wd->base` into it, or zeros when there is no base, and writes the JSON over it. |
| `world_write(wd, e, refused, done)` | Gives the edit to the source. `BRIDGE_WRITE_SKIPPED` gives `INSPECTOR_SKIPPED`. Another result that is not 0 refuses with `refused`. Else it writes `{"done":true}`. |
