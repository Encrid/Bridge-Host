# src/deployment/file_measure.c

This file finds the size of an open file. It seeks to the end, asks for the place, then seeks back to the start.

A pipe has no such place, and `ftell` cannot tell a place past the most of a `long`. Such a file has no known size, and is not an empty file.

## Functions

| Function | Result |
| --- | --- |
| `file_measure` | Gives the size of a file, or -1 when the system does not tell it. |
