# src/manifest/manifest_split.c

This file splits the words of a manifest into a list, and sorts them: `docs/intern/manifest/manifest_sort.c.md`.

The first default that a state reads makes both lists. The `manifest_made_t` keeps them, with the identity that they belong to.
With no memory for a list, that default is told as `MANIFEST_TOLD_NO_MEMORY`, and the next default tries again.
It makes only the list that is not there. So a sort that is refused each time keeps the words 1 time.

## Functions

| Function | Result |
| --- | --- |
| `split_words` | Counts the words, and writes the place of each one if a list is given. |
| `keep_words` | Makes the list of the words, and keeps it with the identity of its module. |
| `manifest_split` | Makes the lists of the module, if they are not there. Gives false with no memory. |
