# src/deployment/deploy_files.c

This file reads the files of a host with the rules of a deployment, and checks none of their keys.

`deploy_files_open` reads them with `config_read`: the file, its presets and its local file. It does not call `config_check`.
`docs/intern/deployment/deploy_files_find.c.md` finds a key in them.

## Functions

| Function | Result |
| --- | --- |
| `deploy_files_open` | The files, or a null pointer. |
| `deploy_files_names` | The names under the table. |
| `deploy_files_close` | Nothing. It frees the files. |
