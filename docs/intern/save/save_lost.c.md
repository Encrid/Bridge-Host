# src/save/save_lost.c

This file takes the losses of a load from the list of the caller, and writes them into `lost` of the result.

## Functions

| Function | Result |
| --- | --- |
| `put_lost(l, name, len)` | Adds a loss in quotes to `lost`, after a comma when it is not the first. `snprintf` cuts it at the end of the room. |
| `save_take_loss(l, name, len)` | Finds the loss in the list, and marks its name as used. Refuses a loss that the list lacks. |
| `save_take_losses(l, t, text)` | Reads each quoted name of the text of the relay, and takes it. Refuses a text that it cannot read: a name with no last quote, or a separator that is not `, `. |
