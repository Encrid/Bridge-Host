# src/manifest/manifest_search.c

This file searches the default of a key in the words that `manifest_read` took.

A module can state thousands of settings, and its file can have a million sections before the manifest.
Thus the search begins at the identity of the `manifest_t`, and stops after its `size`. It never finds the section again.

It halves the sorted list that `manifest_split` made: `docs/intern/manifest/manifest_split.c.md`. Thus the time does not grow with the square of the count of the settings.
In the sorted list, all words that begin with the same bytes stand side by side, so the words of 1 key do too. A key can hold `=`, as `manifest_count` allows it.

## Functions

| Function | Result |
| --- | --- |
| `compare` | Compares the start of a word with a key and the `=` after it. |
| `find_first` | The first word of the sorted list that is not before the key. |
| `manifest_search` | The result of `manifest_count` for the words of the module, but the count stops at 2. |
