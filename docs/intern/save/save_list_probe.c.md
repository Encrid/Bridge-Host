# src/save/save_list_probe.c

This file probes the items of the lists of a saved type, before the first write of a load.

## Functions

| Function | Result |
| --- | --- |
| `save_most_size(t, most)` | Gives the largest size among the descriptions of a type, or `most` when it is larger. |
| `probe_item(l, t, item)` | Probes the relay of a zero item of a struct type, for its losses. |
| `save_probe_items(l, t)` | Probes the item type of each list of struct items of a saved type. |
