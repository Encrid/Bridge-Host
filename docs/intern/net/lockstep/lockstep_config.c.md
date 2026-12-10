# src/net/lockstep/lockstep_config.c

This file checks a config before the open takes memory.

## The smallest mtu

A datagram must hold the head, the acks of each other peer, the count of the blocks, and one block with one record.
The record is an input or a sum, so the larger one counts. Thus each record can go out, whatever the count of the peers.

## Functions

| Function | Result |
| --- | --- |
| `check_counts(c, why)` | Checks `peers` and `me`. |
| `check_steps(c, why)` | Checks `input_bytes` and `window`. |
| `check_topology(c, why)` | Checks `topology` and `relay`. |
| `check_mtu(c, why)` | Checks `check_every` and `mtu`. |
| `lockstep_check_config(c, why)` | Gives true for a config with no fault. Else it writes the first fault into `why`. |

`docs/extern/net/bridge_host_net.h.md`, *Messages*, quotes each fault.
