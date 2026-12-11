# src/net/replication/field.c

This file reads and writes one field of a state as a code: a number of 64 bits.

## The code

The code of an integer is its bytes, with zeros above them. The code of a float is its quantized value.
A delta is the code of the new state minus the code of the acked state, with the wrap of 64 bits.
`field_wrap` extends the sign of the bits of an integer field. Thus a step from 255 to 0 in 1 byte is +1, and not -255.

## Functions

| Function | Result |
| --- | --- |
| `field_code(f, state, code)` | Writes the code of the field into `*code`. Gives false for a float that cannot be quantized. |
| `field_wrap(f, delta)` | Gives `delta` with the sign of the bits of an integer field. A float keeps the 64 bits. |
| `field_fits(f, code)` | Gives false only for a float of 4 bytes whose value passes `FLT_MAX`. |
| `field_store(f, state, code)` | Writes the code into the field: the low bytes of an integer, or the dequantized value of a float. |
