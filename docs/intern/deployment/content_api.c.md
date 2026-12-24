# src/deployment/content_api.c

This file gives the functions of the content: `docs/extern/deployment/bridge_host_deployment.h.md`, *The content*.

After its first look, `deploy_content_look` checks the names of the files against the found modules: `docs/intern/deployment/config/config_unfound.c.md`.

A first look that failed makes the next look a first look: `content_left.c`.

## Functions

| Function | Result |
| --- | --- |
| `deploy_content_open` | The content, or a null pointer. |
| `deploy_content_look` | The work of the look, or -1. |
| `deploy_content_failed` | The count of the failures of the content. |
| `deploy_content_unload` | Nothing. It unloads each loaded module, by `order.unload_before`. |
| `deploy_content_close` | Nothing. It frees the content. A null pointer is allowed. |
