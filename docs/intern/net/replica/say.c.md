# src/net/replica/say.c

This file writes the reason of a refusal.

## Functions

| Function | Result |
| --- | --- |
| `replica_say(why, fault, ...)` | Writes the line into `why`, of `NET_WHY_MOST` bytes, and gives false. |
| `replica_room(why, held, skip, names)` | Gives true when each room of `held` is there, or is skipped by `skip`, which can be null. `names` ends with null. Else writes `no memory for` and the name of the first missing room, and gives false. |
| `replica_fail(why, fault, ...)` | Writes the line, and gives `NET_REFUSED`. |
