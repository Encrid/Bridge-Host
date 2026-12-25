# src/manifest/manifest_names.c

This file keeps each name of a list one time.

`manifest_add_name` compares the new name with each name of the list, so it is for the short lists of a deployment.
A module chooses the length of its own lists. For them, `manifest_drop_repeats` sorts the names one time, and drops each name that is there again.
The first of 2 equal names stays, at its place.

## Functions

| Function | Result |
| --- | --- |
| `manifest_add_name` | Adds a name to a list, if the list does not hold it. Sets `lost` when its block is refused. |
| `drop_again` | Sets each name that is there again to null. |
| `manifest_drop_repeats` | Drops the names that are there again. Sets `lost` when the block of the sort is refused, and then drops none. |
