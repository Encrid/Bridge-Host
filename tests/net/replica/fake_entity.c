/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <string.h>

#include "fake.h"

fake_entity_t *fake_find(fake_t *f, uint64_t id)
{
    for (uint32_t i = 0; i < f->s.n; i++)
        if (f->s.e[i].id == id)
            return (&f->s.e[i]);
    return (nullptr);
}

fake_entity_t *fake_at(fake_t *f, uint32_t index)
{
    for (uint32_t i = 0; i < f->s.n; i++)
        if ((uint32_t)f->s.e[i].id == index)
            return (&f->s.e[i]);
    return (nullptr);
}

void fake_touch(fake_t *f, uint32_t table)
{
    f->s.stamp[table] = f->s.tick;
    f->s.tick++;
}

int fake_spawn_at(void *ud, const uint64_t *ids, uint32_t count)
{
    fake_t *f = ud;

    for (uint32_t i = 0; i < count; i++)
        if (fake_at(f, (uint32_t)ids[i]) || f->s.n + count - i > FAKE_MOST
            || f->fault == 7)
            return (1);
    for (uint32_t i = 0; i < count; i++)
        f->s.e[f->s.n++] = (fake_entity_t){ .id = ids[i] };
    return (0);
}

int fake_run(void *ud, uint64_t step, const void *input)
{
    fake_t *f = ud;
    int8_t add = 1;

    if (input)
        memcpy(&add, input, 1);
    for (uint32_t i = 0; i < f->s.n; i++)
        f->s.e[i].body.hp += add;
    fake_touch(f, 1);
    fake_touch(f, 2);
    return (f->fault == 8 && step == 3);
}
