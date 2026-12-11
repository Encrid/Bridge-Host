# src/save/save_world_edit.c

This file writes a load into a world of Bridge, through the writes that `save_world_target` keeps.

## The list

`save_world_attach` copies each value into the room of the target, and queues an edit that points at the copy.
When the list holds `changes` edits, it writes the list before it queues one more. `finish` writes the last list.
Each write is one barrier of Bridge, and it fills the reserve of ids of the module again.

## Functions

| Function | Result |
| --- | --- |
| `save_world_flush(ud)` | Writes the queued edits as one list, and empties the queue. Gives false when Bridge refuses the list. |
| `save_world_spawn(ud, id)` | Takes one id of Bridge. When the reserve is empty, it writes the list, and asks again one time. It ignores `id`, as `is_free` refuses each kept id. |
| `save_world_attach(ud, id, type, value)` | Queues the attach of a copy of the value. A tag has no value, so its edit points at none, as Bridge asks. |
| `save_world_put_text(ud, cell, text, len)` | Copies the bytes into the arena of the module, and writes their place into the cell. An empty text takes no copy, and its place is 0. |
