# src/inspector/world/world_system_page.c

This file writes a page of the systems or the observers that `run_list` of `world_systems.c` kept, each with its index from `places`.

## Functions

| Function | Result |
| --- | --- |
| `put_system(w, s, index, first)` | Writes the head of a kept row with its place, and its count of terms. |
| `world_put_systems(call, page)` | Writes the rows of the page, then `count` and `next`. |
