# src/net/lockstep/lockstep_open.c

This file takes and frees the memory of a lockstep.

## The open

1. `lockstep_check_config` checks the config.
2. The open takes the lockstep, the streams, the acks and the datagram.
3. `take_streams` takes the ring of each stream. An input stream and its acks start at `input_delay`, since each peer holds the zero inputs.
4. When one of them fails, the open frees each part that it took, and gives null with `no memory for <part>`. `net_room` of `src/net/room/room.c` names the first missing part, such as `the acks` or `the sums of a peer`.

## Functions

| Function | Result |
| --- | --- |
| `take_stream(s, size, slots)` | Takes the ring of one stream. Gives the ring, or null when no memory is left. |
| `take_streams(l, why)` | Takes the rings of each peer. A missing ring refuses with its name. |
| `take_memory(l, why)` | Takes each part after the lockstep. A missing part refuses with its name. |
| `net_lockstep_open(c, t, why)` | Gives the lockstep, or null. |
| `net_lockstep_close(l)` | Frees each part. It takes null, and a lockstep that the open took only in part. |
