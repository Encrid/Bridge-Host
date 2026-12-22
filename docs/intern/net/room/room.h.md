# src/net/room/room.h

This header gives `net_room`, which the opens of the lockstep and of replication share.
It includes only `bridge_host_net.h`, for `NET_WHY_MOST`. Thus `src/net/lockstep` builds without `src/net/replica`.
The test archive `net-lockstep-alone` builds `src/net/lockstep` and `src/net/room` with no other source and no other include. So an include of a header of replica in the lockstep fails the build.

## Functions

| Function | Result |
| --- | --- |
| `net_room(why, held, skip, names)` | See `src/net/room/room.c`. |
