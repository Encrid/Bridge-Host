# src/deployment/config/config_content.c

This file gathers the content paths and reads `content.load`.

`collect` reads `content.paths` or `content.ignore` from every file and merges the lists.

`collect` gives false when a path finds no memory, so the key is not taken as not stated.
`add_path` drops a path whose whole form is already present.
`add_path` frees each path that it does not keep.
`config_content` fills the path and ignore arrays, and prints `not stated: content.paths` when none exist.
The host allocates its slots after it: `docs/intern/host/host_go.c.md`.

`find_wait` takes a time in milliseconds of `content`, and keeps the given value if no file states it.
`config_say_found` refuses 2 values of 2 presets. `content.settle` is 0 if it is not stated, and `content.gone` is `GONE_WAIT`.

`config_load` reads `content.load.<identity>`, and falls back to `content.load.all`.

## Functions

| Function | Result |
| --- | --- |
| `config_content` | Fills the content paths. Gives true when a path exists and the memory is there. |
| `config_load` | Gives 1 to load, 0 to leave, or -1 on a problem. |
