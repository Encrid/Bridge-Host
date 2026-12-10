# src/save/save_in.c

This file gives the reads of a load, and writes the reason when a load refuses.

## The reads

A read past the end sets `bad`, and gives null or 0. Each later read then fails too. So a caller checks `bad` once, after a group of reads.

## Functions

| Function | Result |
| --- | --- |
| `save_get(in, len)` | Gives the place of the next `len` bytes, and moves past them. |
| `save_get_u32(in)` | Gives the next 4 bytes. |
| `save_get_name(in, len)` | Gives the next name and writes its length. A length above `SAVE_NAME_MOST` sets `bad`. |
| `save_fail(l, format, ...)` | Writes the reason into the result. Gives 1. |
