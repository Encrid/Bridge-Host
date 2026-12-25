# src/deployment/file_bytes.c

This file opens the folder of a path, loads a whole file into memory, and hashes a block of bytes.

`open_folder_of` opens the folder that a path names, or the current folder for a bare name, and gives the name of the file.
`read_whole` reads that name from the folder with `os_folder_read_file` of mosl. So on Windows a path can have each letter, and can be past 260 characters. Then it copies the bytes into a block of their size plus one byte.

A folder can refuse its list and still open its files. Then `os_folder_open` gives null, and `read_plain` opens the whole path with `fopen`. On Windows, `fopen` takes the code page, so in such a folder only a path of plain ASCII opens. It asks `file_measure` for the size: `docs/intern/deployment/file_measure.c.md`.

An empty file gives a block of 1 byte, so null never tells an empty file. It tells a file that does not open or read, a file with no known size, a folder, or a refused block.
`hash_bytes` runs the 64-bit FNV-1a hash over the bytes.

## Functions

| Function | Result |
| --- | --- |
| `open_folder_of` | Gives the open folder of a path, or null, and sets the name of the file. The caller closes the folder. |
| `read_whole` | Gives the bytes of a file and sets the length, or null. |
| `hash_bytes` | Gives the FNV-1a mark of a block. |
