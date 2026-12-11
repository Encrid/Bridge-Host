# src/inspector/json/json_string.c

This file reads a string, and checks each escape. It does not decode the escapes.

## The checks

- A byte below 0x20 in a string is refused, as JSON states.
- After a backslash comes one of `"`, `\`, `/`, `b`, `f`, `n`, `r`, `t`, or `u` and 4 hex digits.
- A byte from 0x80 is taken as it is. The inspector does not check UTF-8.

## Functions

| Function | Result |
| --- | --- |
| `read_escape(r, at)` | Gives the bytes of the escape after the backslash, or 0 for an escape that is not valid. A zero byte is no escape. |
| `step_char(r, at)` | Gives the bytes of the next character or escape, or 0 for a refused byte. |
| `json_read_string(r)` | Writes the token of the string. Gives 0, or -1 for a refused byte or a missing quote. |
