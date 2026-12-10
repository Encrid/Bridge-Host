# src/net/replication/varint.c

This file writes and reads the varints and the zigzag of a delta.

## The read

The read takes one byte at a time, the low 7 bits first, until a byte without its high bit.
The tenth byte holds bit 63 only. A tenth byte above 1 would pass 64 bits, or go on, so the read refuses it.

## Functions

| Function | Result |
| --- | --- |
| `varint_put(at, value)` | Writes `value`, and gives its bytes, from 1 to 10. |
| `varint_get(r, value)` | Reads one varint from `r`. Gives false when the bytes end first, or for a tenth byte above 1. |
| `zigzag(value)` | Gives 2 times a value of 0 or more, and -2 times a negative value minus 1. |
| `unzigzag(value)` | Gives the value that `zigzag` took. |
