# src/inspector/world/world_take.c

This file reads a value of JSON into the bytes of a type: the reverse of `world_value.c`.

## Functions

| Function | Result |
| --- | --- |
| `world_misfit(wd)` | Refuses the params: `value does not fit the type`. |
| `take_constant(wd, t, token, value)` | Reads a constant by its name, or a whole number of the size of the type, of either sign. A name that no constant has does not fit. |
| `take_bits(wd, t, token, out)` | Joins the bits of an array of constants. |
| `take_struct(wd, t, token, out)` | Reads each key of an object into the field of that name, and skips a null. A key that is no field does not fit. |
| `world_take_value(wd, t, token, out)` | Reads a value of a struct, an enum or a bitmask. Null and an absent value leave zeros. Any other kind, such as a tag, is a bad description. An enum or a bitmask has a size from 1 to 8, else it is bad too. Refuses a value past 8 types deep. |
