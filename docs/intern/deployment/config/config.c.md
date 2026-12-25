# src/deployment/config/config.c

This file opens a configuration: it reads the main file and then the local file.

`config_read` starts an empty `config_t` and takes the main file through `config_take_file`.
`take_local` asks `os_path_entry` of mosl for `<name>.d/local.toml` beside the main file.
Only when nothing is there does the local file count as absent, and `take_local` frees its path.
In each other case `take_local` adds the file. If the file does not open, `config_add_file` tells the path, and the read is refused.
The local file sits last and overrides the other files.

## Functions

| Function | Result |
| --- | --- |
| `config_read` | Reads the main file and the local file. Gives true on success. |
