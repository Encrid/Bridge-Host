# src/inspector/json/json_string_write.c

This file writes a string of JSON, escaped.

## The escapes

A quote and a backslash become `\"` and `\\`. Each byte below 0x20 becomes `\u00` and its 2 hex digits.
Each other byte goes as it is.

## Functions

| Function | Result |
| --- | --- |
| `put_char(w, c)` | Writes one byte of a string, escaped. |
| `json_put_bytes(w, bytes, len)` | Writes `len` bytes between quotes. The bytes need no zero. |
| `json_put_string(w, text)` | Writes a string of C between quotes. A null text becomes `null`. |
