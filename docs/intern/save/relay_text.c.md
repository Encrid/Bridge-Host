# src/save/relay_text.c

This file knows the form of the text of the losses that `bridge_relay` gives.

Bridge writes each name in quotes, with `, ` between 2 names. It keeps 239 bytes at most, and cuts the rest with no sign.
A cut text always has 239 bytes. Thus a shorter text lacks no loss.
Bridge also cuts one name at 199 bytes. So a longer name comes cut, and this file cannot tell it.

## Functions

| Function | Result |
| --- | --- |
| `save_is_cut(len)` | Tells if a text of `len` bytes can lack a loss. |
| `save_next_loss(text)` | Gives the next quote after the last quote of a name, or the end of the text. Gives null for another separator. |
