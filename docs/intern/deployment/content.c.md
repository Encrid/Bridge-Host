# src/deployment/content.c

This file makes and frees the `content_t` of a deployment.
It allocates the slots of the files, the list of the found files, and the watches of the paths. The order is that of `bridge-host` before the library.

## Functions

| Function | Result |
| --- | --- |
| `content_init` | True if each block is there. It keeps the deployment. |
| `content_free` | Nothing. It frees the paths, the modules and the held changes of the slots, the blocks, and the watches. |
