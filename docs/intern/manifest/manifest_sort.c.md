# src/manifest/manifest_sort.c

This file sorts texts by their bytes, and keeps the order of 2 equal texts.

It is a merge sort. Its count of comparisons grows with n * log2(n) for each input, so no module can choose words that make it slow.
The function `qsort` of a system gives no such limit.

`manifest_sort` does not move the texts. It gives their places in the sorted order.

## Functions

| Function | Result |
| --- | --- |
| `get_end` | The place after a part of the list, at most the count. |
| `merge` | Merges 2 sorted parts that stand side by side. |
| `merge_all` | Merges each 2 parts of one width. |
| `manifest_sort` | A block of `malloc` with the places of the texts, sorted. Gives null with no memory. The caller frees the block. |
