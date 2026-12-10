# src/deployment/content_path.c

This file joins the path of an entry, and tells whether the host ignores a path.

`join_path` joins the path of a folder and the name of an entry in fresh memory, at the length of the two.
It puts a separator between them, but not after a path that ends with a separator.
The host opens a folder by this path, and reads each file of the folder by its name. Thus a file can be at each depth.
mosl opens a long path of a folder in parts, as the document of its `os.h` tells.

If no memory is left for a path, a walk stops: `docs/intern/deployment/content_walk.c.md`. A take then reads the whole folder, so it loses no change.

`is_ignored` tests a path against `content.ignore` by its whole form, from `os_path_whole` of mosl.
A path is ignored if an ignored path is equal to it, or holds it.
For an ignored path, it writes `ignored: <path>` as a record of the level `BRIDGE_DEBUG`, with the rule of `[records]`.
Both paths of a file test it: the walk of a folder (`src/deployment/content_walk.c`), and a name that a watch tells (`src/deployment/content_watch.c`).
Thus the case of `tests/cases/host/look.toml` with the ignored name holds on each system. It waits for that line, and both paths write it, also when the watch loses the notice and the host reads the whole folder.

`is_ignored` first tests the path against the folder `<file>.d` of the deployment file, by the whole path of the first file of the `config_t`.
Its local file, its lock and its copies of native modules are no content. So no walk and no watch takes them, and it writes no line.
`is_below` compares the whole forms with no new memory: the root, then `.d` for that folder, then the end of the path or a separator.

## Functions

| Function | Result |
| --- | --- |
| `is_below` | Tells whether a whole path is a root with a tail, or below it. |
| `is_ignored` | Tells whether a path is that folder or below it, or `content.ignore` holds it. It writes the line of a path that `content.ignore` holds. |
| `join_path` | Gives the path of an entry of a folder, which the caller frees, or null. |
