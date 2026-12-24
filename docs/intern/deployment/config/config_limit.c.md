# src/deployment/config/config_limit.c

This file limits the files that the presets of a deployment name.

`CONFIG_FILES` is the limit, 256, with the deployment itself. The local file is not counted.
`config_take_file` calls it only for a file that it does not have.
Each file reads its presets before the next one, so the limit also bounds the depth of these calls.

## Functions

| Function | Result |
| --- | --- |
| `config_add_named` | Adds a file as `config_add_file` does. At the limit, it prints the file and the line that name one more, frees the path, and gives -1. |
