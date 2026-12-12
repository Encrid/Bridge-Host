# src/save/save_world_edit.c

This file writes a load into a world of Bridge, through the writes that `save_world_target` keeps.

## The list

`save_world_attach` puts a copy of the value and its lists in the room of the target. It queues an edit that points at the copy.
The copies follow each other from multiples of 8. A list writes before a copy that does not fit, and a copy larger than the whole room grows it.

`set_on` of the target queues a toggle edit for a row that is off, after its attach.
When the list holds `changes` edits, `save_world_queue` writes the list before it queues one more. `finish` writes the last list.
Each write is one barrier of Bridge. `bridge_spawn` fills the reserve of ids itself, so a spawn needs no write.

## Functions

| Function | Result |
| --- | --- |
| `save_world_flush(ud)` | Writes the queued edits as one list, and empties the queue and its room. Gives false when Bridge refuses the list. |
| `save_world_queue(w, e)` | Queues one edit. When the list is full, it writes the list first. Gives false when Bridge refuses that list. |
| `save_world_spawn(ud, ids, count, keep)` | With `keep`, makes all the entities at their ids in one `spawn_at`. Without it, takes one id of Bridge in each call. Gives how many it made. |
| `take_room(w, len)` | Takes room for a copy of `len` bytes. Writes the list first when the room is short, and grows it for a copy past it. Gives null when Bridge refuses the list, or no memory is left. |
| `save_world_attach(ud, id, type, value)` | Queues the attach of a copy of the value and its lists. A tag has no value, so its edit points at none, as Bridge asks. |
