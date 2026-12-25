# src/deployment/config/config.h

This private header describes a parsed configuration and the keys that the host reads from it.
It defines the structs of the reader, the enums of the checks, and declares the `config_` functions.

## The data

`config_t` owns the array of `cfile_t`, the index of the local file, and a count of refusals.
A `cfile_t` keeps one file: its path, its folder, its whole path, its parsed `toml_t`, and the files that it names.
A `cfile_t` owns each of them, and `config_free` frees them.
A `said_t` points at one value together with its file and line.
A `found_t` holds the chosen value beside a peer that clashes with it.

A `finding_t` is 1 search over the files: the statements that it found, and the files that it read. It has a place for each file, so it needs no memory.

A `keyed_t` and a `module_key_t` name a key to search for.
A list of names is a `manifest_names_t` of the library.
`enum check` names the kind of a key. Its first names are those of `manifest_check` of the library of the part `manifest`.
The host adds the checks that only a deployment needs, from `CHECK_ARRIVE`. `key_rule_t` drives the checks and the copy into Bridge.

## The rules of the keys

A `key_rule_t` names a key, its check, the width and the offset of its field, and the value of `none`.
It also names the table of the key, and tells whether the key is fixed.
`table` is null for a key at the top of a file, and `fixed` marks a key that the local file cannot state.
`WORLD_KEYS` and `BUDGET_KEYS` hold the rules, and `docs/intern/deployment/config/config_keys.c.md` tells them.
The library holds the keys of a module: `docs/intern/manifest/manifest_keys.c.md`.

A `deployment_t` holds what the host takes of the world. It holds the `bridge_config_t` of Bridge, `rounds`, `live` and the check `usage`.
It also holds the levels `written` and `failing` of the records, and the `files`, the `depth`, the `settle` and the `gone` of the content.
Its `inspect_t` holds the keys of the table `inspector`, with the address in the order that it is written.
`identity` of `inspector` has no field: the host reads its text from the files, since it is optional.

## Functions

| Function | Result |
| --- | --- |
| `config_read`, `config_add_file`, `config_take_file` | Read the files of a configuration, and add one file. |
| `config_free`, `config_free_file` | Free a configuration, and free one file. |
| `config_check`, `config_check_*`, `config_check_value` | Check a statement against the rule of its key. |
| `config_get_rule`, `config_get_names`, `config_put` | Find a rule by its table and its name, give the names of its key, and write a value by its rule. |
| `config_add_named` | Adds a file that `presets` names, up to `CONFIG_FILES`. |
| `config_find`, `config_find_first`, `config_find_key`, `config_states_key`, `config_states_module` | Resolve a key over the files. |
| `config_names` | List the names under a key. With `lost`, it prints the line of a lost list: `docs/usage/host.md`. |
| `config_say_*`, `config_path`, `config_get_folder`, `config_folder_size`, `config_go_beside` | Print a key or a problem, and build paths. |
