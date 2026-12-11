# src/net/replication/quantize.c

This file gives the quantize and the dequantize of a float.

## The rounding

`round_even` takes `r`, the floor of `x`, and `d`, the part of `x` above it.
Above a half, it adds 1. At a half exactly, it adds 1 only to an odd `r`.
Below 1, `x - r` can round, but only for an `r` of -1. Then an exact half gives 0, the even integer, as it must.

## Functions

| Function | Result |
| --- | --- |
| `round_even(x)` | Gives the integer nearest to `x`, a half going to the even one. |
| `net_quantize(value, scale, q)` | Gives 0 with the quantized value in `*q`, or `NET_REFUSED`. |
| `net_dequantize(q, scale)` | Gives `q / scale`. |
