/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "fake.h"

static void edit_one(fake_t *f, const net_edit_t *d, fake_entity_t *e)
{
    const uint32_t from = e->table;

    if (d->kind == NET_EDIT_DESTROY) {
        *e = f->s.e[--f->s.n];
        fake_touch(f, from);
        return;
    }
    if (d->type == 0)
        memcpy(&e->body, d->value, sizeof(body_t));
    else
        memcpy(&e->mark, d->value, sizeof(uint32_t));
    if (d->type == 1)
        e->table = 2;
    if (!e->table)
        e->table = 1;
    fake_touch(f, from);
    fake_touch(f, e->table);
}

int fake_write(void *ud, const char *identity, const net_edit_t *edits,
    uint32_t count)
{
    fake_t *f = ud;
    fake_entity_t *e = nullptr;
    int skipped = 0;

    if (strcmp(identity, FAKE_MODULE) || f->fault == 9)
        return (1);
    for (uint32_t i = 0; i < count; i++) {
        e = fake_find(f, edits[i].id);
        if (!e)
            skipped = 2;
        else
            edit_one(f, &edits[i], e);
    }
    return (skipped);
}

int64_t fake_take_image(void *ud, void *at, uint64_t len)
{
    const fake_t *f = ud;

    if (f->fault == 10)
        return (-1);
    if (at && len >= sizeof(fake_state_t))
        memcpy(at, &f->s, sizeof(fake_state_t));
    return (sizeof(fake_state_t));
}

int64_t fake_take_delta(void *ud, [[maybe_unused]] uint32_t since,
    void *at, uint64_t len)
{
    return (fake_take_image(ud, at, len));
}

int fake_apply(void *ud, const void *at, uint64_t len)
{
    fake_t *f = ud;

    if (len != sizeof(fake_state_t))
        return (1);
    memcpy(&f->s, at, len);
    return (0);
}
