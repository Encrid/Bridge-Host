# src/host/host_free.c

This file frees the memory of the host.

`host_free` frees the library path and the settings of each backend, each content path and each ignored path.
It frees the path and the `handed_t` of each file, the array of the slots, and the list of the found files.
It calls `stop_watches` of `src/deployment/content_watch.c`.
Then it frees the arrays of the host, and the configuration.

The phases and the 2 arrays of pairs point into the configuration, so `host_free` frees only their arrays.
The caps of `again` are in the block of the phases.
A `handed_t` and its bytes are one block, so one `free` gives both back.

## Functions

| Function | Result |
| --- | --- |
| `host_free` | Frees what the host allocated. |
