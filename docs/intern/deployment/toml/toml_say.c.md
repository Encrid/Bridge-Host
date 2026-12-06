# src/deployment/toml/toml_say.c

This file compares two values and prints a value.

`toml_is_same` holds when two values share a kind and equal contents; for a list it walks the items in turn.
`say_scalar` prints a text in quotes, a whole number with `%lld`, a real with `%g`, and a flag as a word.
`toml_say` prints a list inside brackets with the items parted by a comma, and recurses for each item. It prints an empty table as `{}`.
`toml_say` gives each part of a value to `say_part`, as a part of the line of the host. Thus it prints a value of each length whole.

## Functions

| Function | Result |
| --- | --- |
| `toml_is_same` | Gives true when two values are equal. |
| `toml_say` | Prints a value whole to the output. |
