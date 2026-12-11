# src/deployment/config/config_check_ranges.c

This file checks each entry of the table `[ranges]`, for `check_entry` of `src/deployment/config/config_check.c`.

`config_check_ranges` refuses the table in the local file, since the ranges are fixed when the world is made.
`ranges` itself is a table, as `ranges = {}` or a header.
Under it, `is_owner` checks the name of each range: `docs/usage/host.md`, *The world*.
An identity has one `:` with a name on each side, and no `@`, since a range holds for each version of its module.
Under a name, the keys are `first` and `count`, and each takes a whole number from 1.
Bridge checks the rest: two ranges that share an id, and a range past the entities of the budget.

## Functions

| Function | Result |
| --- | --- |
| `config_check_ranges` | Gives why an entry of `[ranges]` is refused, or null. |
| `is_owner` | Tells if a name can own a range. |
