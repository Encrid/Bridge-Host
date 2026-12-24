# src/inspector/world/world_limits.c

This file holds 2 limits of a value that a request gives.

The test program `inspector-change-rules-cut` holds the same 2 functions with no effect, in place of this file.

## Functions

| Function | Result |
| --- | --- |
| `world_clear(out, count, size)` | Clears the items of an array, so no item of the old value stays. |
| `world_is_whole(size)` | Tells if an enum or a bitmask of `size` bytes fits in a whole number of 64 bits. |
