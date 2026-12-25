# src/deployment/config/config_find.c

This file finds the value of a key across the files, and prints a found value.

## The search

`config_find` compares the statements of `config_find_first`: `docs/intern/deployment/config/config_first.c.md`.
When 2 of them differ, it returns the first one and the first one that differs from it, as a clash.
`config_find_key` finds a key and reports it through `config_say_found`.
`config_say_value` prints the key with `config_say_key`, its whole value, its place, and any file that it overrides.

## Functions

| Function | Result |
| --- | --- |
| `config_find` | Gives the value the host takes, with a peer when they clash. |
| `config_find_key` | Finds a key by its names, or the empty result on a problem. |
| `config_say_value` | Prints one key and its value on a line. |
