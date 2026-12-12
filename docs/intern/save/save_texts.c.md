# src/save/save_texts.c

This file lists the place of each text, or of each reference, in a value, from the descriptions of its type.

## The walk

The walk follows each field of the first description. A struct field goes into the description of its type, which the set of the type holds.
Each item of an array counts. A text or a reference is one place, and the walk keeps the order of the fields.
A reference is a field of the kinds `BRIDGE_FIELD_REF_KEEP` to `BRIDGE_FIELD_REF_CASCADE`, 8 bytes wide.

A struct field whose type the set lacks, or an item past the size of the value, makes the list bad.
A walk past 8 types deep stops, and tells it apart, so the open names the depth.

## Functions

| Function | Result |
| --- | --- |
| `find_named(x, d, f)` | Gives the description of the type of a struct field from the set, or null. |
| `add_items(x, sub, at)` | Adds a text at `at`, or walks a struct item one level deeper. |
| `add_field(x, d, f, base)` | Checks a field against the size of the value, then adds each of its items. |
| `save_walk_texts(x, d, base)` | Walks each text and struct field of a description. |
| `save_list_fields(t, out, deep, list)` | Lists the texts with `SAVE_TEXTS`, or the references with `SAVE_REFS`. Writes the places into `out` when it is given. Gives their count, or `SAVE_NONE` for a bad or deep type. |
