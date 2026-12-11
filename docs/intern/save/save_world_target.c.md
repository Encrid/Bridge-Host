# src/save/save_world_target.c

This file gives a `save_target_t` over a world that `save_world_open` read, and the writes of Bridge.

## Functions

| Function | Result |
| --- | --- |
| `find_type(ud, name, len)` | Gives the index of the type of that name, or `SAVE_NONE`. The index is the one of `bridge_describe`. |
| `relay(ud, r)` | Hands the relay to `relay` of the writes. |
| `is_free(ud, id)` | Refuses, with the reason: Bridge picks the id of each spawn. |
| `set_on(ud, id, type, on)` | Takes a row that is on, as an attach of Bridge turns it on. Queues a toggle edit with no value for a row that is off, so Bridge turns it off. |
| `save_world_target(w, wr, t)` | Keeps the writes, and takes the room of `changes` edits and their values, each of the largest size. Gives the target, or false with the reason. |

A second call frees the room of the first one. The world frees the last one when it closes.
