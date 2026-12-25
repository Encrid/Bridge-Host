# src/deployment/content_look.c

This file does one look: it reads the content paths, meets the changed files, and loads them.

## The look

`look` gives each content path to `look_path` of `src/deployment/content_watch.c`, with the kind of the look:

| Kind | When | What |
| --- | --- | --- |
| `LOOK_FIRST` | At the first round. | It starts a watch of each folder, then reads each path whole. |
| `LOOK_NOTICES` | At each later round. | It reads the files that a watch names, and a path whole only when it must. |
| `LOOK_ALL` | At the end of a run with `live = false`. | It reads each path whole. |

Then `look` reads again each file that did not read, with `retry_unread`.
It writes the line of a full room, and reloads the held changes with `reload_held`: `docs/intern/deployment/content_held.c.md`.
Then it takes the found files with `content_take_found`, and loads them.
At its end, it asks again for the unloads that the host refused, with `content_unload_gone`: `docs/intern/deployment/content_end.c.md`.

When a path fails, the look gives -1 and loads nothing. The files that it met keep the note `found`, and `content_left.c` counts them as work of the next look.

`read_path` reads one path whole. It first clears the seen marks of the files of that path.
Then it walks the path with `see_file`, and `drop_gone` drops the files of that path that the walk did not see.
A loaded one can be only missing: `docs/intern/deployment/content_missing.c.md`.
Thus a file of another path is not taken for gone.

`see_file` finds the slot of a path first. A path with no slot is not read, and the look notes that the room is full.
Then it reads the file by its name in its folder, with `os_folder_read_file` of mosl.
It notes in `at` of the slot the content path that holds the file. It also clears `gone` and `until`, as the file is there again. `content_note_seen` does this.

The bytes belong to the folder, so `read_file` copies them when it meets a file whose hash mark changed.
It allocates one block for the `handed_t` and its bytes, so one `free` gives both back. An unchanged file costs no allocation.
A file that is a module sets the note `found` of its slot. A file that is no module any more clears it.

## A file that the system does not open

When mosl does not read a file, `see_file` writes `cannot read '<file>'`, and the work of the look grows by one.
The slot keeps the path with `keep_path`, and `unread` of the slot notes the failure, so the next look writes no line for it.
The slot stays seen, so a loaded module stays loaded. A read that works again clears `unread`.

## The full room

The room is `content.files` slots. `look_t` notes whether a path of this look found no slot, and the `content_t` keeps that note.

`look` writes `too many files: <files> are looked at` when the room is full now and was not full before.
Thus the line comes each time the room becomes full, and not at each round of a full room.
When the note of the `content_t` goes from full to not full, `look` tells that the room ends: `docs/usage/host.md`, *The content and the backends*.
A look that reads each path whole replaces the note of the `content_t`. A look that reads only named files can only set it, because it does not see each file.
Each of the 2 lines counts as work of the look, so the run does not end on that round.

## Functions

| Function | Result |
| --- | --- |
| `content_note_seen` | Notes that the walk of a path saw the file of a slot. |
| `see_file` | Reads one file that a walk offers, and meets it. |
| `read_path` | Reads one content path whole, and gives what `walk_path` gives. |
| `look` | Does one look of a kind, and gives its work count, or -1 when a path fails. |
