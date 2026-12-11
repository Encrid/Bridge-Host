# src/save/save_describe.c

This file reads one description of the source, by index, and checks it.

## Functions

| Function | Result |
| --- | --- |
| `save_describe(w, index)` | Asks the size, takes the memory, reads the description, and checks it with `save_view`. Keeps it in `described`, and the largest size. |

A second read that gives another size refuses the open, as the type changed between the 2 reads.
