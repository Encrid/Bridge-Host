# src/deployment/content_walk.c

This file walks a content path, and offers each file to a callback.

## The walk

`walk_path` opens a content path as a folder with `os_folder_open` of mosl, and gives the folder to `walk_folder`.
A path that is no folder goes to `walk_file`: `docs/intern/deployment/content_file.c.md`.

`walk_folder` takes the entries of a folder from `list_folder`, sorted by name: `docs/intern/deployment/content_list.c.md`.
It skips the ignored ones, with `is_ignored` of `src/deployment/content_path.c`, which writes the line of each one.
It offers each file to the callback, with the open folder and the name of the file.

It opens a folder in it only if more than one level is left, so `content.depth` bounds the walk.
A subfolder that does not open is left out, and `content_keep` keeps its loaded modules: `docs/intern/deployment/content_file.c.md`.

A list of a folder or a path of an entry that finds no memory stops the walk.
Then `walk_path` prints its line of no memory, which `docs/usage/host.md`, *Messages* quotes, and gives -1, so the look stops.
Thus no file is left out of a look with no word.

## Functions

| Function | Result |
| --- | --- |
| `open_sub` | Opens a folder of the walk if more than one level is left. Gives the folder, or null. |
| `walk_folder` | Offers each file of a folder and of its folders to the callback, by name. Gives false when no memory is left. |
| `walk_path` | Offers each file of one content path to the callback. Gives 1 for a folder, 0 for a file, or -1 when the path fails. |
