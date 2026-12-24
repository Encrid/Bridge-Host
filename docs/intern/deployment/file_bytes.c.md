# src/deployment/file_bytes.c

This file loads a whole file into memory and hashes a block of bytes.

`read_whole` opens the file and asks `file_measure` for its size. Then it allocates the size plus one byte, and reads the file in a single call. An empty file gives a block of 1 byte, so null never tells an empty file. It tells a file that does not open or read, a file with no known size, or a refused block.
`hash_bytes` runs the 64-bit FNV-1a hash over the bytes.

## Functions

| Function | Result |
| --- | --- |
| `read_whole` | Gives the bytes of a file and sets the length, or null. |
| `hash_bytes` | Gives the FNV-1a mark of a block. |
