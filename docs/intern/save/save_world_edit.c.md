# src/save/save_world_edit.c

This file writes a load into a world of Bridge, through the writes that `save_world_target` keeps.

## The list

`save_world_attach` copies each value into the room of the target, and queues an edit that points at the copy.
`set_on` of the target queues a toggle edit for a row that is off, after its attach.
When the list holds `changes` edits, `save_world_queue` writes the list before it queues one more. `finish` writes the last list.
Each write is one barrier of Bridge. `bridge_spawn` fills the reserve of ids itself, so a spawn needs no write.

## Functions

| Function | Result |
| --- | --- |
| `save_world_flush(ud)` | Writes the queued edits as one list, and empties the queue. Gives false when Bridge refuses the list. |
| `save_world_queue(w, e)` | Queues one edit. When the list is full, it writes the list first. Gives false when Bridge refuses that list. |
| `save_world_spawn(ud, ids, count, keep)` | With `keep`, makes all the entities at their ids in one `spawn_at`. Without it, takes one id of Bridge in each call. Gives how many it made. |
| `save_world_attach(ud, id, type, value)` | Queues the attach of a copy of the value. A tag has no value, so its edit points at none, as Bridge asks. |
| `save_world_put_text(ud, cell, text, len)` | Copies the bytes into the arena of the module, and writes their place into the cell. An empty text takes no copy, and its place is 0. |
