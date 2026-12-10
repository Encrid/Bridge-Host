# src/inspector/json/json_write.c

This file writes JSON into the room of the caller.

## The escapes

`json_put_string` writes a quote and a backslash as `\"` and `\`. Each byte below 0x20 becomes `\u00` and its 2 hex digits.
Each other byte goes as it is. A null text becomes `null`.

## Functions

| Function | Result |
| --- | --- |
| `json_put(w, bytes, len)` | Copies the bytes, or sets `full` when they do not fit. |
| `json_put_text(w, text)` | Copies a string of C. |
| `put_char(w, c)` | Writes one byte of a string, escaped. |
| `json_put_string(w, text)` | Writes a string between quotes. |
| `json_put_int(w, value)` | Writes a whole number in decimal. |
