# src/save/limits.c

This file holds the limits of what a source, a saved description or a target states.
Without them, a sum wraps, or a walk does not end.

## Functions

| Function | Result |
| --- | --- |
| `save_add_rows(total, rows)` | Adds the rows of a type to a sum of 32 bits. Gives false, and adds nothing, when the sum would wrap. |
| `save_add_items(need, count, size)` | Adds the bytes of the items of a list, from a multiple of 8. Gives false when the sum passes 32 bits. |
| `save_fits(x, d, f, bytes)` | Tells if the `bytes` of a field end inside its struct, and if the struct is not larger than the value. |
| `save_is_full(x)` | Tells if the walk has 1 place for each 8 bytes of the value. No place overlaps another, so no more places fit. |
| `save_goes_on(x, found)` | Tells if the struct item just walked added a place. If not, each other item of its array adds none too. |

A saved description can come from a damaged or a forged file, with any count and any size.
Each place takes 8 bytes of the value, and `limit_steps.c` limits the time of the walk.
