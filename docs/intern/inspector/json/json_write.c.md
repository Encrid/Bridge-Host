# src/inspector/json/json_write.c

This file writes JSON into the room of the caller.

## Functions

| Function | Result |
| --- | --- |
| `json_put(w, bytes, len)` | Copies the bytes, or sets `full` when they do not fit. |
| `json_put_text(w, text)` | Copies a string of C. |
| `json_put_int(w, value)` | Writes a whole number in decimal. |
| `json_put_uint(w, value)` | Writes a whole number of 64 bits with no sign. |
| `json_put_float(w, value, digits)` | Writes a number with `digits` significant digits. JSON has no infinity and no NaN, so these become `null`. |

`json_put_float` tests `value - value`, which is 0 only for a finite value, so no macro of the C library takes part.
