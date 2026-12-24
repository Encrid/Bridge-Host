# src/deployment/content_file.c

This file offers one file to a callback, by its whole path.

`walk_name` opens the folder of the file: the part up to its last separator, that `config_folder_size` finds.
A path with no separator opens `.`, the folder of the deployment.
It reads the file one time, and offers it to the callback only if the read gives its bytes. The callback reads the file again.

## A content path that is no open folder

`walk_file` offers a content path that names one file. If the path does not read, `read` of its watch and `os_path_entry` decide:

| The path | What |
| --- | --- |
| It never read before. | `walk_file` writes `cannot look in '<path>'`, and the look stops. |
| It is there, but it does not open. | `content_keep` keeps each module of the path. |
| It is not there. | No file is seen. Then `src/deployment/content_missing.c` decides about each module of the path. |

A result of `os_path_entry` below 0 is an error, and not a proof that the path went. So the modules stay.
Thus a path that a build replaces during a run does not end the run.

## A path or a folder that does not open

`content_keep` notes the files of a content path as seen, or only those below one of its folders.
It writes `cannot read '<path>'` at the first such look, if `see_file` did not write it for the file already. `told` of the watch holds that.
It sets `shut` of the watch, so each look tries again until the path opens.

A file whose unload was refused keeps `gone`, as nothing proves that the file is back. While `shut` holds, `content_unload_gone` does not ask for it.
A folder below a content path with no file in a slot changes nothing. Otherwise a folder without rights would cost a whole read at each look.

## Functions

| Function | Result |
| --- | --- |
| `walk_name` | Offers one file to the callback. Gives true when the file reads. |
| `is_below` | Tells if a file belongs to a content path, and to a folder in it if one is given. |
| `content_keep` | Keeps the modules of a content path or of a folder in it that does not open. |
| `walk_file` | Offers a content path that is no open folder. Gives 0, or -1 when the path fails. |
