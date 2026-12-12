# src/host/host_inspect.c

This file opens and closes the inspector of the host.

With `socket` on, the host opens an inspector over the reads of Bridge, then a server on the socket of `[inspector]`.
The inspector writes as the module of `identity`. With no `identity` it is read only.

## Functions

| Function | Result |
| --- | --- |
| `get_identity(h)` | Gives the text of `[inspector] identity`, or null when no file states it, with no line. The text lives as long as the deployment. |
| `open_inspector(h, identity, why)` | Opens the inspector with the settings of `[inspector]`, then its server. |
| `host_inspect_open(h)` | Does nothing with `socket` off. Else it opens the inspector, and writes its address, its port and its identity, or its reason. Gives false on a refusal. |
| `host_inspect_close(h)` | Stops the server and closes the inspector. Both take null. |
