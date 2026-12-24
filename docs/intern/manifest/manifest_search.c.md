# src/manifest/manifest_search.c

This file searches the default of a key in the words that `manifest_read` took.

A module can state thousands of settings, and its file can have a million sections before the manifest.
Thus the search begins at the identity of the `manifest_t`, and stops after its `size`. It never finds the section again.

## Functions

| Function | Result |
| --- | --- |
| `manifest_search` | The result of `manifest_count` for the words of the module. |
