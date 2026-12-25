# src/deployment/config/config_path.c

This file builds and splits the paths of a configuration.

`is_whole` treats a path as whole when it opens with a slash or a backslash, or when its second character is a colon.
`config_path` prepends the folder of a file to a path that is not whole.
`config_folder_size` gives the length of the folder part of a path, up to and including the last separator.
On Windows, a drive with no separator after it, as in `C:x.toml`, is a folder too: the current folder of that drive.
`config_get_folder` returns the folder part of a path.

## Functions

| Function | Result |
| --- | --- |
| `config_path` | Joins a folder and a path into fresh memory. |
| `config_get_folder` | Gives the folder prefix of a path. |
| `config_folder_size` | Gives the length of the folder prefix of a path, or 0. |
