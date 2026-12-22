# src/save/save_in.c

This file gives the reads of a load, and writes the reason when a load refuses.

## The reads

A read past the end sets `bad`, and gives null or 0. Each later read then fails too. So a caller checks `bad` once, after a group of reads.
A read that starts past the end sets `bad` too. For example, the types and the ids of a damaged save can end inside its hash, past the end of the columns.

No read goes before the bytes. Each read is at the start plus an offset of at most the length: the cursor `at`, or a place that the cursor held. Thus the fuzz test guards only the end of the bytes, with a page of no access.

## Functions

| Function | Result |
| --- | --- |
| `save_get(in, len)` | Gives the place of the next `len` bytes, and moves past them. |
| `save_get_u32(in)` | Gives the next 4 bytes. |
| `save_fail(l, format, ...)` | Writes the reason into the result. Gives 1. |
