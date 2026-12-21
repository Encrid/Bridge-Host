# src/inspector/world/world_watch.c

This file serves `world.watch`: the tick of the world, and what changed since a tick.

## Functions

| Function | Result |
| --- | --- |
| `get_since(call, since)` | Reads `since`, a whole number of 32 bits. |
| `take_changes(call, since, tick)` | Reads the tick, then the changes into the rows. Gives the count of the changes. A refused read, or more changes than the rows, gives the code of its error. |
| `put_change(wd, c, first)` | Writes the table of a change, and the name of its type, or null for the rows of the table. |
| `take_since(call, page, tick)` | Reads the page, `since`, the tick and the changes. Gives the count of the changes, or the code of the first error. |
| `world_run_watch(call)` | Writes the tick, then each change of the page. |

The tick comes first. A request runs between 2 phases, so no change comes between the read of the tick and the read of the changes.
