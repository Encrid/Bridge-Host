# src/deployment/deploy.h

This private header gathers the reading of a deployment. The library and `bridge-host` both include it.

## The data

`struct deploy`, the `deploy_t` of the public header, holds one read deployment.
It holds the parsed `config_t`, the `deployment_t`, the phases and their caps of `again`, and the backends.
It also holds the copies, the 2 kinds of orders, the ranges, and the content paths.

`again` holds the cap of each phase, in the order of `phases`. A phase that the key `again` does not name has 0.
It also holds `world` and `view`, the whole world and its view that `deploy_open` makes for a host.
`struct deploy_files` holds the `config_t` of the files of a host.

`orders` holds 2 `pairs_t`, by `enum order_kind`: the pairs of systems of `order.before` for Bridge, and the pairs of modules of `order.unload_before`.
A `pair_asked_t` asks `config_states_pair` for one pair under one of the 2 keys of `ORDER_KEYS`.

A `watch_t` holds the watch of one content path, and tells if the path is a file: `src/deployment/content_watch.c`.
It also tells if the last read failed, if a read ever worked, and if a file is missing.
Its `shut` tells that the path, or a folder in it, stays closed, and `told` that the line for it is written.
Its `lost` tells that the watch ended with the path.
A `file_t` is the slot of 1 file. `loaded`, `refused`, `left` and `gone` tell what became of its module: `content_end.c.md` and `content_give.c.md`.

A `handed_t` keeps the bytes of a file together with the manifest that the host read from them.
A `held_t` names a backend, its library path, its start rule and its arrive rule, and the array of its settings. The `arrive` choices are the values of those rules.
A `stating_t` carries the config, the module, the prefix of the lines, and the `made_t` while the library states a module.
A `made_t` holds the `manifest_made_t` of the manifest library, which keeps what the host and that library allocate for the config of one module.

## Functions

| Function | Result |
| --- | --- |
| `config_world`, `config_again`, `config_order`, `config_backends`, `config_content` | Take the world, the caps of `again`, the order, the backend and the content keys. |
| `config_states_pair`, `config_cycle` | Find a pair in a file, and refuse a cycle of the pairs of `order.unload_before`. |
| `config_load`, `config_unfound`, `get_held` | Read `content.load`, report named modules that no look finds, and find a backend. |
| `deploy_read`, `deploy_finish`, `deploy_free` | Read and check the files, take the backends and the content, and free a deployment. |
| `state_found`, `state_find_key`, `state_parse`, `state_find`, `state_find_grant`, `state_phases`, `state_undeclared`, `state_tell` | State a module with the manifest library, and give it the keys of the deployment. |
| `state_is_setting`, `state_states_setting`, `state_is_path` | Find a setting in a file. |
| `state_keep_prefix`, `state_keep`, `state_free` | Make the prefix of a statement, keep a block in the `made_t` of a module, and free it. |
