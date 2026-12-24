# src/deployment/toml/toml_level.c

This file limits the depth of a value, and the statements of a text.

The reader calls itself for each list in a list and for each inline table in an inline table. So a text with no limit could end the stack.
The text can come from a module of another author, as the default of a setting in its manifest.

`TOML_LEVELS` is the limit, 32. A list and an inline table count the same.
Each other walk over a value calls itself too, for example `toml_say`. The limit holds for them, since the reader makes each value.

`toml_add` compares each new key with each key before it, name by name. So the time can grow with the third power of the text.
The default of a setting has 1 statement, so `state_parse` reads it with a limit of 1. The files of a deployment have no such limit, `TOML_ALL`.

## Functions

| Function | Result |
| --- | --- |
| `toml_is_full` | Tells if the text already gave as many statements as its caller takes. |
| `toml_go_in` | Enters 1 level, or refuses the value at level 33. |
| `toml_go_out` | Leaves 1 level, and gives true. |
