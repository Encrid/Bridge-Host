# src/deployment/config/config_beside.c

This file enters the folder of the main file.

The folder ends with a `/`, in place of its last separator. A name can have a `\` as separator on each system, and only Windows enters such a folder. Thus a file in the root enters the root, and a file in the root of a drive enters that root.
On Windows, the letter of a drive with its colon alone names the current folder of the drive, which can be any folder. So `config_go_beside` keeps the colon of `C:x.toml`, and enters that folder.

## Functions

| Function | Result |
| --- | --- |
| `config_go_beside` | Enters the folder of the main file, and gives the bare file name. When the system refuses, it cuts the name to the folder and gives null. |
