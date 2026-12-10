# src/net/lockstep/lockstep_send.c

This file writes the datagram for one peer, and sends it.

## The datagram

`put_head` writes the head, then the acks of the records that the peer sends here: the count of each that this peer holds.
`put_blocks` writes one block for each stream that goes to the peer, with each record after its ack.
The sums go before the inputs, and the first peer turns with `rounds`.
A block that does not fit whole holds the records that fit. A stream with no record to send, or no room, writes no block.

## Functions

| Function | Result |
| --- | --- |
| `put_head(l, dest, at)` | Writes the head and the acks. Gives their bytes. |
| `put_block(l, dest, which, at)` | Writes one block. Gives its bytes, or 0. |
| `put_blocks(l, dest, len)` | Writes the count of the blocks and each block. Gives the bytes of the datagram. |
| `lockstep_send(l, dest)` | Sends the datagram. Gives -1 when the transport failed. |
