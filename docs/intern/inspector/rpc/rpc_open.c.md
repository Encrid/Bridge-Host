# src/inspector/rpc/rpc_open.c

This file checks the config, and takes and frees the memory of an inspector.
It asserts that a slot of the rows also holds a table and a cell, so the views of the world share the rows.

## Functions

| Function | Result |
| --- | --- |
| `check_config(c, why)` | Gives false with the reason for a null source, fewer than 16 tokens, or 0 rows. |
| `take_memory(in, c)` | Copies the config with its defaults, and takes the tokens, the rows, their places, and one block for the descriptions and the answer. Gives false when one of them fails. |
| `inspector_open(c, why)` | Takes the inspector, then its memory. Gives null with `no memory` when one of them fails. |
| `inspector_close(in)` | Frees each part. It takes null, and an inspector that the open took only in part. |
