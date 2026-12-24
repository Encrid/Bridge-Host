# src/host/host.h

This private header gathers the whole host.
It sets the outcomes of a replacement, the kinds of a look, and the structs that one run shares.
The reading of the deployment is in `docs/intern/deployment/deploy.h.md`.
It then declares the functions that the other sources of `src` define.

## The data

`host_t` holds one run: `dp`, the read deployment, the `bridge_world_t`, and the inspector with its server, or null.
It also holds the array of the `file_t` slots, the found files of a look, and a watch for each content path.
Of the run, it keeps the count `round` of the rounds that ran, and `ended`: whether a module asked for the end.
It also keeps `full`: whether the last look found a path with no free slot.

A `file_t` records one known file by its path, its hash mark, the module behind it, and in `at` the content path that holds it.
Its `unread` notes that the last read of the file failed.
`look_t`, `seeing_t` and `walk_t` carry state while the host walks the content.
`listing_t` holds the entries of 1 folder, each a `listed_t` with a copy of its name and whether it is a folder.

## What a deployment does not choose

The host fixes these parts. A deployment cannot state them, for the reason that the table gives.

| Part | Value | Reason |
| --- | --- | --- |
| The output | The host writes its lines to the standard output. | It is no number and no flag. |
| The end that a module or a signal asks for | The run ends after the round that runs. | It is no number and no flag. |
| The answer that loads a module | `yes` | It is no number and no flag. |
| The names of the overlay and of the lock | `<file>.d/local.toml` and `<file>.d/lock` | They are no number and no flag. |
| The order of the loads | By identity, then by path. | The host has one implementation of it. |
| The pace of the rounds | A round starts when the round before it ends. | The host reads no clock. |

## Functions

| Function | Result |
| --- | --- |
| `run`, `run_phase`, `say_end`, `look` | Run the world, run one phase as often as it asks and its cap allows, write the lines of its end, and do one look. |
| `host_unload_all` | Unload the modules that stay at the end, by the pairs. |
| `walk_path`, `walk_file`, `walk_name`, `is_ignored`, `join_path` | Walk one content path, walk a path that is no open folder, read one file, test an ignored path, and join a path. |
| `list_folder`, `free_listing` | List the entries of a folder in the order of their names, and free the list. |
| `see_file`, `content_note_seen`, `content_keep` | Read one file, note a file as seen, and keep the modules of a path that does not open. |
| `read_path`, `look_path`, `retry_unread`, `stop_watches` | Read a path whole, look at one path, read again the files that failed, and stop the watches. |
| `find_file`, `keep_path`, `content_is_missing`, `drop_gone` | Find the slot of a path, keep a path in its slot, test for a missing file, and free the slots of the gone files. |
| `meet`, `may_arrive`, `load_found`, `make_artifact` | Read a met file, ask whether it may load, load it, and build its artifact. |
| `show_config`, `show_module`, `take_lock` | Show a configuration, show one module, and take the run lock. |
| `host_unfound` | Refuse the names of modules that the first look did not find. |
| `state_path` | Make the path of a leaf beside the deployment, such as its lock. |
| `host_go` | Run or show the configuration of a path. |
| `host_free` | Free the host. |
