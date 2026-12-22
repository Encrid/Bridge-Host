# src/net/room/room.c

This file names the room that an open could not take.

An open takes each of its rooms, then gives `net_room` the rooms in the order that it took them, with a name for each.
The refusal `no memory for <part>` then names the first missing room. So a test that refuses one allocation can claim which room it refused.

## Functions

| Function | Result |
| --- | --- |
| `net_room(why, held, skip, names)` | Gives true when each room of `held` is there, or is skipped by `skip`, which can be null. `names` ends with null. Else writes `no memory for` and the name of the first missing room into `why`, and gives false. |
