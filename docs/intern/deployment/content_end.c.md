# src/deployment/content_end.c

This file ends a module: each module that the content gave to `load` of the host has 1 end.
The calls and their promises are in `docs/extern/deployment/bridge_host_deployment.h.md`, *The end of a module*.

## The end by its state

| State of the slot | End |
| --- | --- |
| `loaded` | `content_unload` calls `unload`. |
| `refused` | `content_forget` calls `forget`, if the host gives that call. |
| Neither | No call: the module was never given to `load`. |

`content_forget` clears `refused`. Thus the host hears of the module no second time.
`content_forget_name` ends each refused module of a name. `content_give` calls it before it gives another module of that name to `load`.

## An unload that the host refuses

`content_unload` sets `gone` of the slot when `unload` does not give 0. The module still runs, so the slot stays loaded.
It also notes in `asked` how many calls of the host worked until then: `worked` of the content.
Each load, reload and unload that gives 0 adds 1 to `worked`.

`content_unload_gone` runs at the end of each look. It asks again for each slot with `gone`, but only if `worked` changed since the last time.
So a world that refuses each call gets no new call at each look. An unload that works starts the list again, since it can let another one work.
A look that sees the file again clears `gone`: `docs/intern/deployment/content_look.c.md`.

## Functions

| Function | Result |
| --- | --- |
| `content_has_name` | Tells if the slot holds a module with the name of an identity. |
| `content_forget` | Ends a refused module. |
| `content_forget_name` | Ends each refused module of a name. |
| `content_unload` | Gives true when the module is unloaded, and wakes the other files of its name. |
| `content_unload_gone` | Asks again for the refused unloads. Gives `did` and the count of the modules that it unloaded. |
