/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static_assert(sizeof(body_t) == sizeof(uint64_t));

bool rig_set_ref(rig_t *r, const char *word)
{
    if (strcmp(word, "ref=1"))
        return (false);
    r->fields[0] = (net_field_t){ .size = sizeof(uint64_t),
        .kind = NET_FIELD_INT };
    r->types[0].layout.count = 1;
    return (true);
}

static void put_ref(rig_t *r, const char *arg)
{
    char *end = nullptr;
    const uint32_t index = (uint32_t)strtoul(arg, &end, 10);
    const uint32_t target = (uint32_t)strtoul(*end ? end + 1 : end, nullptr,
        10);
    fake_entity_t *e = fake_at(&r->world, index);
    const fake_entity_t *t = fake_at(&r->world, target);
    const uint64_t id = t ? t->id : 0;

    if (!e)
        return;
    memcpy(&e->body, &id, sizeof(id));
    fake_touch(&r->world, e->table);
}

static void show_refs(const rig_t *r, uint32_t client)
{
    const fake_t *f = &r->worlds[client < RIG_CLIENTS ? client : 0];
    uint64_t ref = 0;

    for (uint32_t i = 0; i < f->s.n; i++) {
        memcpy(&ref, &f->s.e[i].body, sizeof(ref));
        printf("client %u: %u.%u ref %u.%u\n", client, (uint32_t)f->s.e[i].id,
            (uint32_t)(f->s.e[i].id >> 32), (uint32_t)ref,
            (uint32_t)(ref >> 32));
    }
}

void rig_ref(rig_t *r, bool show, const char *arg)
{
    if (show)
        show_refs(r, (uint32_t)strtoul(arg, nullptr, 10));
    else
        put_ref(r, arg);
}
