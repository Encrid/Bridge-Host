# src/deployment/content_undo.c

This file takes back what a content read of a file, when the file is gone and the host refused the unload of its module.

`content_undo` frees the held change of the slot. It sets the mark of the slot back to the hash of the bytes that run.
Thus the bytes of a file that comes back count as new when they differ from the bytes that run.
This is also true when the content read the same bytes before.

## Functions

| Function | Result |
| --- | --- |
| `content_undo` | Frees the held change, and sets the mark to the bytes of the loaded module. |
