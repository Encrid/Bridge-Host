# src/save/save_load.c

This file runs a load.

## The steps

1. Read the head, the hash and the types. Take the room for the ids, the losses, the texts and one saved value.
2. Walk the columns with no write, to check them and count the rows.
3. Find each type with rows in the world, then take the room for one value of the world.
4. Relay a zero value of each found type, to take its losses. Refuse each unused name of the list.
5. Check the ids: each nonzero, rising, and free when the load keeps them.
6. Spawn each entity, then walk the columns again, and relay and attach each value.
7. Call `finish` of the target, which writes what it still holds.

Step 6 is the first write. `take_memory` runs 2 times: the size of a value of the world is known only after step 3.

## Functions

| Function | Result |
| --- | --- |
| `check_ids(l)` | Copies the ids, and checks them. |
| `save_spawn(l)` | Asks the target for every entity in one call, and keeps the id of each. Refuses when the target makes fewer, and counts those that it made. |
| `take_memory(l)` | Takes the lists and the saved value on the first call, and the value of the world on the second. |
| `run(l)` | Runs the steps. |
| `save_load(t, c, r)` | Checks the mode of the ids, runs the load, and frees its memory. |
