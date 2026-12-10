/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "mailbox.h"

bool mailbox_open(mailbox_post_t *post, uint32_t peers)
{
    bool taken = true;

    post->peers = peers;
    for (uint32_t i = 0; i < peers && taken; i++) {
        post->boxes[i].letters = calloc(MAILBOX_SLOTS,
            sizeof(mailbox_letter_t));
        taken = post->boxes[i].letters != nullptr;
    }
    return (taken);
}

void mailbox_close(mailbox_post_t *post)
{
    for (uint32_t i = 0; i < post->peers; i++) {
        free(post->boxes[i].letters);
        post->boxes[i].letters = nullptr;
    }
}

static int64_t send_letter(void *ud, uint32_t peer, const void *bytes,
    size_t len)
{
    mailbox_end_t *end = ud;
    mailbox_t *box = &end->post->boxes[peer];
    mailbox_letter_t *letter;
    uint32_t mixed = (end->post->sends + 1) * 2'654'435'761u >> 16;

    if (end->post->broken == 2)
        return (-1);
    end->post->sends++;
    end->post->lost += end->post->drop_every
        && !(mixed % end->post->drop_every);
    if (box->count == MAILBOX_SLOTS || len > MAILBOX_BYTES
        || (end->post->drop_every && !(mixed % end->post->drop_every)))
        return ((int64_t)len);
    letter = &box->letters[(box->first + box->count) % MAILBOX_SLOTS];
    letter->from = end->me;
    letter->len = (uint32_t)len;
    memcpy(letter->bytes, bytes, len);
    box->count++;
    return ((int64_t)len);
}

static int64_t receive_letter(void *ud, uint32_t *peer, void *room,
    size_t len)
{
    mailbox_end_t *end = ud;
    mailbox_t *box = &end->post->boxes[end->me];
    const mailbox_letter_t *letter = &box->letters[box->first];

    if (end->post->broken == 1)
        return (-1);
    if (!box->count || letter->len > len)
        return (0);
    *peer = letter->from;
    memcpy(room, letter->bytes, letter->len);
    box->first = (box->first + 1) % MAILBOX_SLOTS;
    box->count--;
    return (letter->len);
}

net_transport_t mailbox_get_transport(mailbox_end_t *end)
{
    return ((net_transport_t){ send_letter, receive_letter, end });
}
