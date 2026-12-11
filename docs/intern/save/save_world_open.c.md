# src/save/save_world_open.c

This file opens and closes a world over the reads.

## Functions

| Function | Result |
| --- | --- |
| `save_world_fail(w, why)` | Writes the reason, and gives false. |
| `save_world_open(r, why)` | Reads the types, the rows and the texts. Gives the world, or null with the reason. |
| `save_world_close(w)` | Frees the world and the room of its target. It takes null. |
