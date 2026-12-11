/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdlib.h>
#include <string.h>

#include "save.h"

static int check_hash(save_load_t *l)
{
    const save_in_t *in = &l->in;
    uint64_t hash = 0;

    if (in->len < SAVE_HEAD + SAVE_HASH)
        return (save_fail(l, "the save has %zu bytes, fewer than its head",
            in->len));
    memcpy(&hash, in->bytes + in->len - SAVE_HASH, SAVE_HASH);
    if (hash != save_hash(in->bytes, in->len - SAVE_HASH))
        return (save_fail(l, "the hash of the save differs: it is damaged"));
    return (0);
}

int save_read_head(save_load_t *l)
{
    save_in_t *in = &l->in;
    uint64_t stated = 0;
    uint32_t version;

    if (check_hash(l))
        return (1);
    if (memcmp(save_get(in, sizeof(SAVE_MAGIC)), SAVE_MAGIC, 8))
        return (save_fail(l, "not a save: its magic differs"));
    version = save_get_u32(in);
    if (version != SAVE_VERSION)
        return (save_fail(l, "version %u: this load knows %u", version,
            SAVE_VERSION));
    save_get_u32(in);
    l->type_count = save_get_u32(in);
    l->entity_count = save_get_u32(in);
    memcpy(&stated, save_get(in, sizeof(stated)), sizeof(stated));
    if (stated != in->len)
        return (save_fail(l, "the save states %llu bytes, and has %zu",
            (unsigned long long)stated, in->len));
    return (0);
}

static void read_field(save_in_t *in, save_field_in_t *f)
{
    f->path = save_get_name(in, &f->path_len);
    f->type = save_get_name(in, &f->type_len);
    f->offset = save_get_u32(in);
    f->count = save_get_u32(in);
    f->kind = save_get_u32(in);
    f->width = save_get_u32(in);
    f->world = SAVE_NONE;
    if (f->kind == 0 || f->kind >= SAVE_KINDS
        || !save_is_width(f->kind, f->width))
        in->bad = true;
}

static bool read_type(save_load_t *l, save_type_in_t *t, uint32_t *fields)
{
    save_in_t *in = &l->in;
    save_field_in_t *grown;

    t->name = save_get_name(in, &t->name_len);
    t->kind = save_get_u32(in);
    t->storage = save_get_u32(in);
    t->size = save_get_u32(in);
    t->field_count = save_get_u32(in);
    t->first = *fields;
    t->world = SAVE_NONE;
    in->bad = in->bad || t->field_count > (in->len - in->at) / 24;
    if (in->bad)
        return (true);
    grown = realloc(l->fields, ((size_t)*fields + t->field_count + 1)
        * sizeof(*grown));
    l->fields = grown ? grown : l->fields;
    for (uint32_t i = 0; grown && i < t->field_count; i++)
        read_field(in, &l->fields[*fields + i]);
    *fields += t->field_count;
    return (grown != nullptr);
}

int save_read_types(save_load_t *l)
{
    uint32_t fields = 0;
    bool taken = true;

    if (l->type_count > (l->in.len - l->in.at) / 20)
        l->in.bad = true;
    else
        l->types = calloc((size_t)l->type_count + 1, sizeof(*l->types));
    for (uint32_t i = 0; l->types && i < l->type_count && taken; i++)
        taken = read_type(l, &l->types[i], &fields);
    l->ids_at = l->in.at;
    if (l->in.bad
        || !save_get(&l->in, (size_t)l->entity_count * sizeof(uint64_t)))
        return (save_fail(l, "the save ends inside its types"));
    if (!l->types || !taken)
        return (save_fail(l, "no memory"));
    l->columns_at = l->in.at;
    return (0);
}
