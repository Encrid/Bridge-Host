# src/save/save_flat_items.c

This file keeps one field that is no struct: a scalar, an enum, a bitmask or a text.

## Functions

| Function | Result |
| --- | --- |
| `take_declared(fl, d, f, sf)` | Reads the declared type of the field, and keeps its size as the width. A width other than 1, 2 or 4 is a bad description. |
| `fits(fl, sf)` | Refuses a field whose items end past the size of the type. |
| `put_texts(fl, sf)` | Keeps each item of an array of texts as a field of its own, `tags[0]`, since a text field of a save has one item. |
| `save_put_items(fl, d, f)` | Keeps the field at its place in the type, with its count, its kind and its width. |
