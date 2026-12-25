# src/net/lockstep/lockstep_stream.c

This file puts a record into a stream, and compares the sums.

## The low mark

A record stays in its ring while a reader needs it. The low mark is the first record that a reader needs:

- For an input stream: the step that runs next.
- For the sums of this peer: the fewest sums that another peer gave, since each sum waits for its pair.
- For the sums of another peer: the count of the sums of this peer.
- For each stream that this peer sends: the ack of each peer that gets it.

A record goes in only at `have`, and only while `have` is below the low mark plus `slots`. That sum stops at 4294967295, the last count of a stream. Else the put gives false, and a later datagram or call brings it again.

## The compare

When a sum goes in, `lockstep_compare` compares it with each sum of the same index that the other peers gave.
A sum of this peer is compared with each peer. A sum of another peer is compared with this peer only.
2 sums that differ set the desync, with the step `k * check_every`. The first desync stays.

## Functions

| Function | Result |
| --- | --- |
| `get_kept(l, origin, stream)` | Gives the low mark of the reader of the stream in this peer. |
| `lockstep_get_low(l, origin, stream)` | Gives the low mark, with the acks of each peer that gets the stream. |
| `lockstep_put_record(l, origin, stream, record)` | Puts the record at `have`. Gives false when the ring is full. |
| `stop_desync(l, peer, k, sums)` | Sets the desync. |
| `lockstep_compare(l, origin, k)` | Compares the sums of index `k`. |
