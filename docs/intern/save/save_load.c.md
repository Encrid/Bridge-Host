# src/save/save_load.c

This file runs a load.

## The steps

1. Read the head, the hash and the types.
2. Take the room for the new ids and for the losses.
3. Meet each type with the world, then take the room for one value.
4. Walk the columns with no write.
5. Check the ids: each nonzero, rising, and free when the load keeps them.
6. Spawn each entity, then walk the columns again and attach each value.
7. Call `finish` of the target, which writes what it still holds.

Step 6 is the first write. `take_memory` runs 2 times: before the match for the lists, and after it for the value, whose size the match tells.

## Functions

| Function | Result |
| --- | --- |
| `check_ids(l)` | Copies the ids, and checks them. |
| `save_spawn(l)` | Spawns each entity, and keeps its new id. Refuses an id that differs from a kept one. |
| `take_memory(l)` | Takes the lists on the first call, and the value on the second. |
| `run(l)` | Runs the steps. |
| `save_load(t, c, r)` | Checks the mode of the ids, runs the load, and frees its memory. |
