# src/inspector/world/world_take_field.c

This file reads one field of a struct from JSON, and the reals of a value.

## A field

1. A kind past the known ones is a bad description. The walk of the struct skips a null, which leaves zeros.
2. `TAKES` tells which kinds take a value. Texts, lists, and references that clear or cascade take none.
3. An enum, a bitmask or a struct finds its type by name. All its items must fit in the struct.
4. An array takes a JSON array, up to its count. An array of `char` also takes a string, up to its count, and refuses an escape.
5. The array is cleared first, so each item that the value does not give is 0. An item that is null is 0 too.

## Functions

| Function | Result |
| --- | --- |
| `world_is_field(wd, t, f, key)` | Tells if a key of JSON is the name of the field. |
| `take_item(wd, item, token, out)` | Reads one item: a scalar, or a value of the next level. Skips a null. |
| `take_items(wd, item, token, out)` | Clears an array, then reads its items. |
| `world_take_field(wd, t, f, token)` | Reads the field into the struct at `wd->out`. |
| `world_take_real(wd, kind, token, out)` | Reads a `float` or a `double`. A number that is not finite in its kind does not fit. |
