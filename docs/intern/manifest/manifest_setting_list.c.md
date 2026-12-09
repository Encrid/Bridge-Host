# src/manifest/manifest_setting_list.c

This file takes a setting whose value is a list.

## The rule

A list of settings holds values of one kind: text, whole numbers, real numbers or flags.
TOML lets an array mix its kinds, so the rule refuses such a list, with the reason of `MANIFEST_CHECK_SETTING`.
An item that is a list or a table is refused the same way. Thus a list holds no list and no path.
An empty list passes: it is a list of no item.

## The list

`manifest_take_setting_list` makes one block: a `bridge_setting_list_t`, and the values of its items after it.
`manifest_keep` keeps the block in the `manifest_made_t` of the module, so `manifest_free` frees it with the config.
Each item is the value that `manifest_get_setting` makes of it, and `item` is its kind.
A list of no item has `item` 0 and no items, since it has no kind to state.
If the block finds no memory, it tells `MANIFEST_TOLD_NO_MEMORY` for `settings`, and gives false.

## Functions

| Function | Result |
| --- | --- |
| `manifest_is_setting_list` | Whether a value is a list whose items are of one kind, and no list or table. |
| `manifest_take_setting_list` | Takes the list of a setting into `set`. Gives false when its block finds no memory. |
