# src/deployment/deploy_files_find.c

This file finds a key in the files of a host.

`find_quiet` finds the key with `config_find`, so each file ranks above its presets.
Two presets that give the key 2 values make a refusal and its line, as in a deployment.
A key that no file states gives no value and no line, since a host gives its own default to a key of its files.

## Functions

| Function | Result |
| --- | --- |
| `find_quiet` | The found value, or an empty `said_t`. |
| `deploy_files_find` | The value of the key, or a null pointer. |
| `deploy_files_path` | The whole path of the text of the key, or a null pointer. |
