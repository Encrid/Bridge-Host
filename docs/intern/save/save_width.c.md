# src/save/save_width.c

This file gives the bytes of one item of a field, and checks a saved width.

## Functions

| Function | Result |
| --- | --- |
| `is_declared(kind)` | Tells if a kind is an enum or a bitmask, whose width comes from its type. |
| `save_get_width(f)` | Gives `width` of an enum or a bitmask, or 4 when it is 0. Else the bytes of the kind: 0 for a text and a struct. |
| `save_check_width(l, t, wf, f)` | Refuses a saved width that differs from the width of the field of the world. |
| `save_is_width(kind, width)` | Tells if a saved width fits its kind: 1, 2 or 4 for an enum or a bitmask, else the bytes of the kind. |
