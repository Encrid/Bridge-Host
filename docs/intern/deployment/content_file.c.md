# src/deployment/content_file.c

This file offers one file to a callback, by its whole path.

`offer` opens the folder of the file: the part up to its last separator, that `config_folder_size` finds.
A path with no separator opens `.`, the folder of the deployment.

`walk_name` reads the file one time, and offers it to the callback only if the read gives its bytes. The callback reads the file again.

## A content path that is no open folder

`walk_file` offers a content path that names one file. If the path does not read, `read` of its watch decides:

| The path before | What |
| --- | --- |
| It never read. | `walk_file` writes `cannot look in '<path>'`, and the look stops. |
| It read, and a file is still there. | The callback gets the file, and notes that it did not read. Its module stays loaded. |
| It read, and nothing is there. | The callback gets nothing. Then `content_missing.c` decides about each module of the path. |

Thus a path that a build replaces during a run does not end the run.

## Functions

| Function | Result |
| --- | --- |
| `offer` | Offers one file to the callback, if it reads or if the caller does not ask for that. |
| `walk_name` | Offers one file to the callback. Gives true when the file reads. |
| `walk_file` | Offers a content path that is no open folder. Gives 0, or -1 when the path fails. |
