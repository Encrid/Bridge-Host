# src/net/lockstep/wire.c

This file writes and reads the numbers of a datagram, little endian, with no alignment.

## Functions

| Function | Result |
| --- | --- |
| `wire_put_u16(at, value)` | Writes 2 bytes. |
| `wire_put_u32(at, value)` | Writes 4 bytes. |
| `wire_put_u64(at, value)` | Writes 8 bytes. |
| `wire_get(at, bytes)` | Gives the number of 1 to 4 bytes. |
| `wire_get_u64(at)` | Gives the number of 8 bytes. |
