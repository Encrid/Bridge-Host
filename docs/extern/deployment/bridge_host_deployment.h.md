# include/deployment/bridge_host_deployment.h

This header gives the reader of the deployment files, for a host that embeds Bridge: `docs/usage/deployment.md`.
The rules of the files are those of `bridge-host`: `docs/usage/host.md`, *The deployment file*.

## The lines

The library writes its lines, such as each refusal, through 2 functions that the host defines.
`say_part` adds a part to the line, and `say` adds its last part and ends it. Both take a format of `printf`.

## The deployment

`deploy_open` reads the file of a path, its presets and its local file. It checks each key, then takes what Bridge and the host need.
`copies` names the folder where the backend `native` copies its modules. A deployment with no `copies` is refused.
It gives a `deploy_t`, or a null pointer after it wrote each refusal. `deploy_close` frees a `deploy_t`, and a null pointer is allowed.

`deploy_get` gives the `deploy_view_t` of a deployment. It lives as long as the deployment.

| Field | Content |
| --- | --- |
| `world` | The `bridge_config_t` for `bridge_create`, with its backends, its phases and the pairs of `order.before`. |
| `again` | For each phase, how many times it may run in one step. 0 is a phase that `again` does not name. |
| `unloads` | The `unload_count` pairs of `order.unload_before`: the first module unloads before the second. |
| `files` | `content.files`, the limit of the files of a look. |
| `paths` | The `path_count` paths of `content.paths`, each counted from the folder of its own file. |
| `ignore` | The `ignore_count` paths of `content.ignore`. |
| `depth` | `content.depth`, the levels of the folders to read. |
| `rounds`, `live` | The limit of the rounds and the choice to run when a round is quiet, for a host that has rounds. |
| `usage` | `checks.usage`, the report of the budget at the end. |
| `written`, `failing` | The levels of the records that the host writes, and that count as failures. |

`deploy_arrive` gives the way that a module of a backend comes: `"ask"`, `"load"` or `"leave"`.
With `first`, it gives `content.start`, for the first look. Else it gives `content.arrive`. It gives a null pointer for a backend that the deployment does not name.

## A module

A `deploy_module_t` gives a module that the host found: `who`, its manifest from `manifest_read`, its `bytes` and their `len`, and its `path`.

`deploy_state` gives 1 and fills the `bridge_artifact_t` for `bridge_load`, as `bridge-host` does.
It gives 0 for a module that `content.load` leaves out, and -1 after a refusal of a key. It writes the line of each.
A native module gets its path too. `made` keeps the memory of the config: free it with `manifest_free` after `bridge_load`.

A `deploy_found_t` lists the modules that the host found. Its `identity` gives the identity of the module `at`, or a null pointer for none.
It gets `ud` first.
`count` is how many there are. `deploy_unfound` gives the count of the identities of the files that no found module is, and writes each.

## The files of a host

A host can read its own files with the rules of a deployment: presets, a local file, and each file over its presets.
`deploy_files_open` reads them with no check of their keys. It gives a `deploy_files_t`, or a null pointer.

| Function | Result |
| --- | --- |
| `deploy_files_find` | The value of a key of `depth` names, or a null pointer. A key that 2 presets state 2 ways is refused. A key that no file states writes no line. |
| `deploy_files_path` | The whole path of a text of the key, relative to the folder of the file that holds it, or a null pointer. Free it with `free`. |
| `deploy_files_names` | The names under a table, of each file. Free its `names` with `free`. |
| `deploy_files_close` | Nothing. It frees the files, and a null pointer is allowed. |
