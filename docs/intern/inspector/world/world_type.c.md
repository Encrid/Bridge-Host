# src/inspector/world/world_type.c

This file writes `world.type`: the head of a type, its fields and its constants.

## Functions

| Function | Result |
| --- | --- |
| `put_row(w, t, f)` | Writes the name, the kind, the offset, the count and the declared type of one field. A field of no declared type gives null. |
| `put_fields(wd, t)` | Checks the texts and the kind of each field, up to `list`, and writes it. |
| `put_constants(wd, t)` | Checks the name of each constant, and writes it with its value. Then it closes the result. |
| `world_run_type(call)` | Reads the name and the description. A name that the world does not hold gives `INSPECTOR_INVALID_PARAMS`. |
