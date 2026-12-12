# src/inspector/world/world_take_number.c

This file reads a scalar of JSON, and the integers of a value.

## Functions

| Function | Result |
| --- | --- |
| `take_flag(wd, kind, s, out)` | Reads a bool from `true` or `false`, or a char from a string of 1 byte. Tells if it read one. |
| `world_take_scalar(wd, kind, token, out)` | Reads a scalar of the kind: a bool, a char, an integer, a `float`, a `double`, or a reference that keeps. `world_take_field` gives it no other kind. |
| `world_take_int(wd, token, size, value)` | Reads a whole number of `size` bytes, with no fraction and no exponent. `WORLD_UNSIGNED` takes no sign, and `WORLD_EITHER` takes the range of either sign. |
| `world_take_u64(wd, token, out)` | Reads an unsigned integer of 8 bytes. |
