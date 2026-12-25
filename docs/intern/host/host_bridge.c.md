# src/host/host_bridge.c

This file gives the calls of Bridge to the content, on the world of `bridge-host`: `docs/extern/deployment/bridge_host_deployment.h.md`, *The content*.
Each call gets the `host_t` as its data.

## Functions

| Function | Result |
| --- | --- |
| `host_load` | The result of `bridge_load`, but 0 when `host_is_placed` finds the new module: `docs/intern/host/host_placed.c.md`. |
| `host_reload` | The result of `bridge_reload`, with the same exception. |
| `host_unload` | The result of `bridge_unload`. |
