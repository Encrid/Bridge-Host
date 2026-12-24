# src/deployment/content_give.c

This file gives a module to `load` of the host, and finds the files that waited for its name.

`content_give` first ends each refused module of the same name, with `content_forget_name`.
Then it calls `load`. The slot is `loaded` if the call gives 0, and `refused` else.

A name has 1 loaded module. The load of a second file with that name stops at `is_left`, which notes `left` in its slot.
`content_wake` notes these files as found when the module of the name is unloaded. So the next look gives them to `load`.

## Functions

| Function | Result |
| --- | --- |
| `content_give` | Gives a module to `load`, and writes the line of its result. |
| `content_wake` | Finds the files that a loaded module of the same name kept out. |
