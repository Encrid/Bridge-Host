# src/deployment/config/config_ranges.c

This file reads the table `[ranges]` into the ranges of ids that the world gets.
The block of the ranges is `ranges` of the deployment, and `deploy_free` frees it.

`config_ranges` takes each name under `ranges` with `config_names`, and one range for each with `take_range`.
A name of `host` gives a range whose module is null: the range of the host.
Each other name is the module of its range, and the range points at the name in the config.
`take_part` finds `first` or `count` of one range, and a key that no file states gives `not stated: <key>`.
A key that two files state two ways is refused by `config_say_found`.
At the end, `qsort` with `by_first` puts the ranges in the order of `first`, so the order of the files moves no index.

## Functions

| Function | Result |
| --- | --- |
| `config_ranges` | Fills the ranges of the deployment, in the order of `first`. Gives true on success. |
| `take_range` | Takes the range of one name. Gives true on success. |
| `take_part` | Takes `first` or `count` of one range. Gives true on success. |
| `by_first` | Compares 2 ranges by `first`, for `qsort`. |
