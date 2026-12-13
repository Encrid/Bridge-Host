# src/inspector/world/world_one.c

This file reads one component of one entity with `read_value` of the source, for `world.value` and `world.set`.

## Functions

| Function | Result |
| --- | --- |
| `world_read_one(wd, t, id, state)` | Copies the value with `read_value` into a room at the top of the descriptions. Points `wd->base` at the copy. `state` keeps the result of the source, which tells a toggle that is on from one that is off. A dead id, a type that the entity lacks, and a refusal each give their error. |
| `find_one(wd, id, t)` | Takes the id and the type that the params name. Refuses a message, which `world.messages` reads. |
| `put_one(wd, t, id, state)` | Writes the id, the head of the type, `on` for a toggle, and the value. |
| `world_run_value(call)` | Finds the type, reads the value, and writes it. Gives back the room of the value. |
