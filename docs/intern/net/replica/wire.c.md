# src/net/replica/wire.c

This file reads and writes the numbers of a datagram, little endian, as each target is.

## Functions

| Function | Result |
| --- | --- |
| `put_u64(at, value)` | Writes 8 bytes. |
| `get_u64(at)` | Reads 8 bytes. `at` need not be aligned. |
| `put_u16(at, value)` | Writes 2 bytes. |
| `get_u16(at)` | Reads 2 bytes. |
| `ring_newer(s, ring, step)` | Counts the kept states of the ring whose step is past `step`. |
