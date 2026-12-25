# src/net/room/room.h

This header gives `net_room` and the counts of a room, which the opens of the lockstep and of replication share.
It includes only `bridge_host_net.h`, for `NET_WHY_MOST`. Thus `src/net/lockstep` builds without `src/net/replica`.

The test archive `net-lockstep-alone` builds `src/net/lockstep` and `src/net/room` with no other source and no other include. So an include of a header of replica in the lockstep fails the build.

The test program `net-lockstep-alone-link` links that archive alone. It takes the address of each call of the lockstep through a volatile table. A call of replica, also with a prototype written by hand, is an unresolved symbol and fails the link. A case of `tests/cases/net/lockstep.toml` runs the program, so the gate builds it: `test` builds no program that no case names.

## Functions

| Function | Result |
| --- | --- |
| `net_room(why, held, skip, names)` | See `src/net/room/room.c`. |
| `net_times(a, b)`, `net_plus(a, b)` | See `src/net/room/room_count.c`. |
