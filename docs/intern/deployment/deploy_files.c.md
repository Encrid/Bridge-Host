# src/deployment/deploy_files.c

This file reads the files of a host with the rules of a deployment, and checks none of their keys.

`deploy_files_open` reads them with `config_read`: the file, its presets and its local file. It does not call `config_check`.
`deploy_files_find` finds a key with `config_find_key`, so each file ranks above its presets, and 2 presets that differ are refused.

## Functions

| Function | Result |
| --- | --- |
| `deploy_files_open` | The files, or a null pointer. |
| `deploy_files_find` | The value of the key, or a null pointer. |
| `deploy_files_path` | The whole path of the text of the key, or a null pointer. |
| `deploy_files_names` | The names under the table. |
| `deploy_files_close` | Nothing. It frees the files. |
