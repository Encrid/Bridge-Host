# src/inspector/world/world_scalar.c

This file writes a scalar field: a bool, a char, a number or a text.

## Functions

| Function | Result |
| --- | --- |
| `world_read_int(at, size, sign)` | Reads a whole number of 1 to 8 bytes, and extends its sign when `sign` is true. |
| `put_text(wd, at)` | Writes the string of the text whose head is at `at`, as `read_list` gives it. A refused read is an error of the source. |
| `put_real(w, single, at)` | Writes a `float` with 9 digits, or a `double` with 17. |
| `put_number(w, kind, at)` | Writes a number. The whole kinds come in pairs from `BRIDGE_FIELD_INT8`, signed first, so the odd ones are unsigned. |
| `world_put_scalar(wd, kind, at)` | Writes a scalar of the kind. A reference, of the kinds from `BRIDGE_FIELD_REF_KEEP`, is a `uint64`. |

The bytes are copied, so a field needs no alignment.
