# src/deployment/file_bytes.h

This small header declares the helpers that open the folder of a file, and load and hash the file.

## Functions

| Function | Result |
| --- | --- |
| `open_folder_of` | Opens the folder of a path and gives the name in it. |
| `read_whole` | Reads a whole file into fresh memory and reports its length. |
| `hash_bytes` | Gives the FNV-1a hash of a block of bytes. |
