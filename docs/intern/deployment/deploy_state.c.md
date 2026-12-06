# src/deployment/deploy_state.c

This file states the modules that an embedding host found.

`deploy_state` does what `is_stated` and `make_artifact` of `bridge-host` do, with the same lines.
It reads `content.load` first, and states the module only when it loads. Its prefix is `not loaded: <path>: <identity>: `.
It keeps its blocks in a `made_t` of its own, and gives the memory back to the host in `made`.

## Functions

| Function | Result |
| --- | --- |
| `deploy_arrive` | The word of the rule of a backend, or a null pointer. |
| `deploy_state` | 1 with the artifact, 0 when `content.load` leaves the module out, or -1. |
| `deploy_unfound` | The count of the named modules that the host did not find. |
