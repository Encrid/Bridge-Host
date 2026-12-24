/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "serve.h"

static bool read_more(const inspector_server_t *v, serve_slot_t *slot)
{
    int64_t n = 1;

    while (n > 0 && slot->got < v->in_most) {
        n = os_tcp_read(slot->s, slot->in + slot->got,
            v->in_most - slot->got);
        slot->got += n > 0 ? (size_t)n : 0;
    }
    return (n >= 0);
}

static void answer(inspector_server_t *v, serve_slot_t *slot,
    inspector_http_t *h)
{
    const char *body = nullptr;
    size_t len = 0;

    if (h->status == 200 && !inspector_http_is_host(slot->in, h->body,
        v->address))
        h->status = 403;
    if (h->status == 200)
        len = inspector_answer(v->in, slot->in + h->body, h->body_len,
            &body);
    slot->out_len = inspector_http_write_head(h->status, len, slot->out,
        SERVE_HEAD_ROOM);
    if (len)
        memcpy(slot->out + slot->out_len, body, len);
    slot->out_len += len;
}

static bool write_out(const inspector_server_t *v, serve_slot_t *slot)
{
    size_t rest = slot->out_len - slot->sent;
    int64_t n = os_tcp_write(slot->s, slot->out + slot->sent,
        rest < v->write ? rest : v->write);

    slot->sent += n > 0 ? (size_t)n : 0;
    return (n >= 0 && slot->sent < slot->out_len);
}

uint32_t serve_slot(inspector_server_t *v, serve_slot_t *slot, bool may)
{
    inspector_http_t h = {};
    bool open = true;
    bool whole = false;

    if (!slot->out_len) {
        open = read_more(v, slot);
        whole = inspector_http_read(slot->in, slot->got, v->in->bytes, &h)
            != INSPECTOR_HTTP_MORE;
    }
    if (whole && may)
        answer(v, slot, &h);
    open = slot->out_len ? write_out(v, slot) : serve_goes_on(open, whole);
    if (!open)
        serve_close_slot(slot);
    return (whole && may);
}
