# src/deployment/say.h

This header gives the writers of the lines to the library and to the host.
The public header declares `say` and `say_part`, and each host defines them: `docs/extern/deployment/bridge_host_deployment.h.md`, *The lines*.
`src/host/say.c` defines them for `bridge-host`.
A `say_line_t` holds the line that `bridge-host` builds: its text and the count of its bytes.
