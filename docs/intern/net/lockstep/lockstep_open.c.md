# src/net/lockstep/lockstep_open.c

This file takes and frees the memory of a lockstep.

## The open

1. `lockstep_check_config` checks the config.
2. The open takes the lockstep, the streams, the acks and the datagram.
3. `take_streams` takes the ring of each stream. An input stream and its acks start at `input_delay`, since each peer holds the zero inputs.
4. When one of them fails, the open frees each part that it took, and gives null with `no memory`.

## Functions

| Function | Result |
| --- | --- |
| `take_stream(s, size, slots)` | Takes the ring of one stream. Gives false when no memory is left. |
| `take_streams(l)` | Takes the rings of each peer. |
| `take_memory(l)` | Takes each part after the lockstep. |
| `net_lockstep_open(c, t, why)` | Gives the lockstep, or null. |
| `net_lockstep_close(l)` | Frees each part. It takes null, and a lockstep that the open took only in part. |
