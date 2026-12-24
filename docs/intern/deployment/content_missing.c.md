# src/deployment/content_missing.c

This file decides if a file that a look did not find is missing for a short time, or gone.

`docs/usage/host.md`, *The content and the backends* tells what a deployment sees of this. On Windows, mosl measured up to 113 milliseconds without a file that a rename replaced.
So the module of a missing file stays loaded for `content.gone` milliseconds. The default of 250 is about 2 times the measured time.

`content_is_missing` takes the time from `os_get_now`. At the first look with no file, it notes in `until` of the slot when the time ends.
Only this look writes the line of the missing file.
A file is gone at the first look at which that time passed. With `content.gone` at 0, this is the look that did not find it.
The time decides, not the count of the looks, because 2 looks can be less than a millisecond apart.

A file that comes back clears `until` in `src/deployment/content_look.c`. Its module then goes on, and changed bytes go to a reload.
A file whose module is not loaded has nothing to lose, so it is gone at once.

The note `missing` of the watch forces a whole read at the next look, also when the system names no change.
Each missing file counts as work of the look, like a held change: `docs/intern/deployment/content_held.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `content_is_missing` | Gives true while the module of a file that was not found must stay loaded. |
