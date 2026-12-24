# src/save/limit_steps.c

This file limits the time of the walks of `save_texts.c`.

A small forged file can state structs in structs whose paths are too many to walk. So the walk counts steps, and is bad past the count of `save_most_steps`: `docs/intern/save/limit_most.c.md`.
`save_count_next` carries the count from type to type. Thus all types of 1 save share 1 limit, and many types cannot add up to a long time.

## Functions

| Function | Result |
| --- | --- |
| `save_spend(x, steps)` | Adds the steps. The walk is bad when their sum passes the limit. |
| `save_count_next(t, steps, list)` | Counts the lists or the references of the next type of a save, and adds its steps to those of the types before it. |
| `save_spend_names(x, f)` | Adds the steps of the search for the type of a field by its name. |
