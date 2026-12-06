# src/deployment/deploy.c

This file takes a deployment in the steps of `bridge-host`, and frees it.

A host reads in this order: `deploy_read`, then `config_world`, then `deploy_finish` with the folder of the copies.
`bridge-host` makes that folder between the world and the backends, so the allocations come in the same order as before the library.
Each step after the read runs even when the one before it refused. Thus one run writes each refusal of the files.

## Functions

| Function | Result |
| --- | --- |
| `deploy_read` | True if the files are read, and no key is refused. |
| `deploy_finish` | True if the backends and the content are taken. It keeps `copies`, and needs one. |
| `free_lists` | Nothing. It frees the libraries and the settings of the backends, and the content paths. |
| `deploy_free` | Nothing. It frees what a deployment holds, but not the deployment itself. |
