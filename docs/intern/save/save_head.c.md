# src/save/save_head.c

This file reads the head of a save, and checks its hash.

## The checks

The hash comes first: a damaged save stops before a read of its head.
A count of types or of entities above what the bytes can hold fails later, at the read of the types.

## Functions

| Function | Result |
| --- | --- |
| `check_hash(l)` | Checks the length and the hash. |
| `save_read_head(l)` | Reads the head, and checks the magic, the version and the size. |
