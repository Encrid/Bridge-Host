# src/manifest/manifest_own.c

This file reads the default of a key in the manifest.

1. `join_key` makes the key of the word from its path, for example `config.<setting>`.
2. `read_own` makes the sorted words with `manifest_split`. With no memory for them, it tells `MANIFEST_TOLD_NO_MEMORY` for the path.
   Then it asks `manifest_search` how many words state the key. With 2 or more, it tells `MANIFEST_TOLD_TWICE`, and reads no value.
3. With 1 word, `parse` of the host reads the value. When it gives false, `read_own` tells `MANIFEST_TOLD_NO_MEMORY`.
   With no word, `manifest_give` takes the given value of the check, if the check has one.
4. `manifest_find_own` checks the value against the rule of the key. A wrong form tells `MANIFEST_TOLD_WRONG`, with the reason.
   With no memory for the block of the value, it tells `MANIFEST_TOLD_NO_MEMORY` for the path, and reads nothing.

`manifest_tell` gives a `manifest_told_t` with no reason to `tell` of the host.

## Functions

| Function | Result |
| --- | --- |
| `join_key` | The key of a word, or null with no memory, after it tells `MANIFEST_TOLD_NO_MEMORY` for the path. |
| `tell_lost` | Tells `MANIFEST_TOLD_NO_MEMORY` for a path, and gives false. |
| `read_own` | Reads the default of a key. Gives true when one word states it, or when no word states it and the host gives a value. |
| `manifest_find_own` | The checked default of a key, or null. |
| `manifest_tell` | Tells the host a value or a fault. |
