# src/deployment/content_watch.c

This file looks at one content path. It takes the changes that the system tells, and reads the path whole when it must.

## The watch

Each content path has a `watch_t` in `watches` of the `content_t`: the watch of mosl, or null, and `file`.
At the first look, `start_watch` starts the watch. `os_path_entry` tells if the path is a file.
A folder gets a watch of itself with `os_watch_start`, at `content.depth`.
A file gets a watch of the folder that holds it, at the depth 1, and `file` is true.

Then `look_path` reads the path whole. The watch starts first, so a change during that read is told after it.

At a later look, `take_names` takes the names of the watch with `os_watch_take` until none is left.
For a file, only a name that is the name of the file makes the look read it again.
The look skips each other name. The host writes its own folder `<file>.d` beside the deployment during a run, and that write is no change of the file.

For a folder, it joins each name to the path, and skips an ignored one with `is_ignored`, which writes its line.
It reads each other file with `walk_name`.
If a named entry does not read as a file, or its path finds no memory, the look reads the whole path.
Thus the look finds files that were removed or moved in, and files that another program holds.
If the watch lost changes or stopped, `look_path` stops it, starts a new watch, and reads the whole path.

A path with no watch is read whole at each look.
A path that gets no watch at the first look or at a new start gives the line `cannot watch '<path>': read at each round`.

`read` of the watch notes that the path read 1 time. `src/deployment/content_file.c` uses it.
When the path of a file is absent at a new start, `start_watch` keeps what `file` said, so it watches the folder of the file.
`missing` of the watch tells that a module of the path waits for its file. The next look then reads the path whole: `docs/intern/deployment/content_missing.c.md`.

A path whose read failed sets `unread` of its watch. The next look starts its watch again and reads the path whole, as the failed look took its notices.

`retry_unread` reads again each file whose last read failed, so a file that reads again is found when the system names nothing.
`stop_watches` stops each watch at the end of the run, and frees the slots.

## Functions

| Function | Result |
| --- | --- |
| `start_watch` | Starts the watch of one content path, as *The watch* tells. |
| `look_path` | Looks at one content path, as *The watch* tells. Gives what `read_path` gives, 0 when it reads nothing whole, or -1 when the path fails. |
| `retry_unread` | Reads again each file whose last read failed. |
| `stop_watches` | Stops each watch, and frees the slots of the watches. |
