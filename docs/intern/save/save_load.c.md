# src/save/save_load.c

This file runs a load.

## The steps

1. Read the head, the hash and the types. Take the room for the ids, the losses, the lists and one saved value.
2. Walk the columns with no write, to check them and count the rows.
3. Find each type with rows in the world. Then take the room for one value of the world, its lists, and the items of a row.
4. Relay a zero value of each found type, to take its losses. Refuse each unused name of the list.
5. Check the ids: each nonzero, rising, and free when the load keeps them.
6. Spawn each entity, then walk the columns again, and relay and attach each value.
7. Call `finish` of the target, which writes what it still holds.

Step 6 is the first write. The memory is in `docs/intern/save/save_load_memory.c.md`.

## The refusal rule

In `tests/cases/save/save.toml`, a seed list makes damaged saves for the load.
A refused load writes its reason, and writes nothing to the world.
Each seed gives 4 saves: random bytes, a cut, flipped bytes, and a wrong size or count in the head.
Each change of a size, and half of the other saves, get a correct hash. Thus the load reads past the hash.
For each refusal, the rows compare an image of the world before and after the load.

## Functions

| Function | Result |
| --- | --- |
| `check_ids(l)` | Copies the ids, and checks them. |
| `save_spawn(l)` | Asks the target for every entity in one call, and keeps the id of each. Refuses when the target makes fewer, and counts those that it made. |
| `run(l)` | Runs the steps. |
| `save_load(t, c, r)` | Checks the mode of the ids, runs the load, and frees its memory with `save_free_load`. |
