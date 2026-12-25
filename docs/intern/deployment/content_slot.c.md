# src/deployment/content_slot.c

This file finds the slot of a path, and keeps a path in its slot.

`find_file` gives the slot that holds the path, else the first free slot, else null.
`keep_path` copies the path into a free slot, and keeps the path of a slot that holds one.
A slot with a path counts as taken, also when the host could not read its file.

`drop_gone` drops each file of one content path that the read of this path did not see.
It keeps a loaded module while `content_is_missing` gives true, and counts that as work.
`content_drop` ends the module of a slot: `docs/intern/deployment/content_end.c.md`. Then the slot gives back its path, its `handed_t` and its held change, so it is free again.
If the host refuses the unload, the slot stays loaded, and `content_undo` frees its held change. `drop_gone` skips such a slot, since `content_unload_gone` asks again.

## Functions

| Function | Result |
| --- | --- |
| `find_file` | Gives the slot of a path, or a free slot, or null. |
| `keep_path` | Gives true when the slot holds the path. |
| `content_drop` | Ends the module of a slot, and frees the slot. Gives true if it unloaded a module. |
| `drop_gone` | Drops the slots whose files are gone. |
