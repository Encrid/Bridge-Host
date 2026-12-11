# src/save/save_match.c

This file meets each saved type with the type of the world, by the rule of a reload.

## Functions

| Function | Result |
| --- | --- |
| `find_field(w, f)` | Gives the index of the field of the world with the path of `f`, or `SAVE_NONE`. |
| `take_loss(l, t, f)` | Takes the loss of a type, or of a field, from the list. Refuses a loss that the list lacks. |
| `match_field(l, t, w, f)` | Meets one field. Refuses another kind, another declared type, or another width. |
| `match_type(l, t)` | Meets one type and each of its fields. Notes the largest size of a value of the world. |
| `save_match(l)` | Meets each type, then refuses a name of the list that the load did not take. |
