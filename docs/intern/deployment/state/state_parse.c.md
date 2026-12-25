# src/deployment/state/state_parse.c

This file gives the function `parse` of the host to the library: the reader of a default of the manifest.

`state_parse` reads the text as the value of a TOML line `v = <text>`, with the reader of `src/deployment/toml`.
A text that is no value is kept as it is, as a text value. Thus `read=["game:Body"]` gives a list, and `name=Ada` gives the text `Ada`.

An inline table is no value of a module, so it is kept as its text, with any number of members. Thus `scratch={a=64}` is refused as a text, and not taken as 64.
The reader refuses the second statement of the text, for example of an inline table with 2 members. So a long table costs no comparison of its keys.
It gives `false` only when no memory is left. The reader tells this with the reason `no memory left`, and such a default is never taken as its text.

## Functions

| Function | Result |
| --- | --- |
| `is_value` | Tells if the text gave 1 value for `v` itself, and no table. |
| `lacks_memory` | Tells if the reader stopped because no memory was left. |
| `state_parse` | Fills a value from the text of a word. Gives false with no memory. |
