/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#ifndef MAILBOX_H
    #define MAILBOX_H

    #include "bridge_host_net.h"

constexpr uint32_t MAILBOX_SLOTS = 512;
constexpr uint32_t MAILBOX_BYTES = 1500;

typedef struct {
    uint32_t from;
    uint32_t len;
    uint8_t bytes[MAILBOX_BYTES];
} mailbox_letter_t;

typedef struct {
    mailbox_letter_t *letters;
    uint32_t first;
    uint32_t count;
} mailbox_t;

typedef struct {
    mailbox_t boxes[NET_PEERS_MOST];
    uint32_t peers;
    uint32_t drop_every;
    uint32_t sends;
    uint32_t lost;
    uint32_t broken;
    uint32_t pad;
} mailbox_post_t;

typedef struct {
    mailbox_post_t *post;
    uint32_t me;
    uint32_t pad;
} mailbox_end_t;

bool mailbox_open(mailbox_post_t *post, uint32_t peers);

void mailbox_close(mailbox_post_t *post);

net_transport_t mailbox_get_transport(mailbox_end_t *end);

#endif
