# src/save/save_head.c

This file reads the head and the types of a save, and checks its hash.

## The checks

The hash comes first: a damaged save stops before a read of its head.
A count of types or of fields above what the bytes can hold sets `bad` before the memory is taken.
`read_field` refuses a field kind that is not one of `enum bridge_field_kind`, and a width that the kind cannot have.
A field takes at least 24 bytes, and a type at least 20.

## Functions

| Function | Result |
| --- | --- |
| `check_hash(l)` | Checks the length and the hash. |
| `save_read_head(l)` | Reads the head, and checks the magic, the version and the size. |
| `read_field(in, f)` | Reads one field. |
| `read_type(l, t, fields)` | Reads one type, and grows the list of the fields. Gives false when no memory is left. |
| `save_read_types(l)` | Reads each type, and steps past the ids. |
