# src/save/save_texts.c

This file lists the head of each list and text, or the place of each reference, in a value, from the descriptions of its type.

## The walk

The walk follows each field of the first description. A struct field goes into the description of its type, which the set of the type holds.
Each item of an array counts. A list, a text or a reference is one place, and the walk keeps the order of the fields.

A reference is a field of the kinds `BRIDGE_FIELD_REF_KEEP` to `BRIDGE_FIELD_REF_CASCADE`, 8 bytes wide.
A list or a text gives 3 words: the offset of its head, and the size of an item. The third is the index of the type of its items in the set, or `SAVE_NONE` for a scalar. A text is a list of items of 1 byte.

A struct field whose type the set lacks makes the list bad, as does a field whose items end past its struct.
Each item of an array has the same fields. So when 1 item adds no place, the walk leaves the rest of the array: `limits.c`.
A walk past 8 types deep stops, and tells it apart, so the open names the depth.

## Functions

| Function | Result |
| --- | --- |
| `find_named(x, d, f)` | Gives the description of the type of a struct field from the set, or null. |
| `add_item(x, sub, at)` | Adds a text or a reference at `at`, or walks a struct item one level deeper. Tells if the next item can add a place. |
| `add_field(x, d, f, base)` | Checks a field against the end of its struct, then adds each of its items. |
| `save_walk_texts(x, d, base)` | Walks each list, text and struct field of a description, or each reference and struct field. |
| `save_list_fields(t, out, seen, list)` | Lists the lists and texts with `SAVE_LISTS`, or the references with `SAVE_REFS`. Writes the places into `out` when it is given. Adds its steps to `seen`, and tells there if the type is too deep. Gives their count, or `SAVE_NONE` for a bad or deep type. |
