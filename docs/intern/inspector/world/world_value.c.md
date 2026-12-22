# src/inspector/world/world_value.c

This file writes a value of a type, by its kind.

## Functions

| Function | Result |
| --- | --- |
| `put_enum(wd, t, value)` | Writes the name of the constant that equals the value, read signed or unsigned, else the signed number. |
| `put_bitmask(wd, t, value)` | Writes the names of the constants whose bits the value holds, then the bits that no name took, if any. A constant of 0 is never written. |
| `put_struct(wd, t, value)` | Writes an object with each field, by name. |
| `world_put_value(wd, t, value)` | Refuses a value deeper than 8 types as a fault of the source, as the take does. An enum or a bitmask of 0 or more than 8 bytes is a bad description. A tag, or a kind that is not known, gives `true`. |
