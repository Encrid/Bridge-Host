/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/

#include <string.h>

#include "changes.h"

static int count_types(void *)
{
    return (CHANGE_TYPES);
}

static int64_t describe(void *, const char *name, uint32_t index,
    bridge_buffer_t out)
{
    alignas(8) static uint8_t room[FAKE_ROOM];
    const change_t *c = change_get();
    uint32_t size = 0;

    for (uint32_t i = 0; name && i < CHANGE_TYPES; i++)
        if (!strcmp(c->types[i].name, name))
            index = i;
    size = fake_build(&c->types[index], 0, room);
    if (size <= out.len)
        memcpy(out.at, room, size);
    return (size);
}

static int read_value(void *, uint64_t, uint32_t, bridge_buffer_t out)
{
    if (out.len <= CHANGE_BYTES)
        memcpy(out.at, change_get()->old, out.len);
    return (1);
}

static int write_value(void *, const char *, const bridge_edit_t *e, uint32_t)
{
    change_t *c = change_get();
    const uint32_t size = c->types[e->type].size;

    c->wrote = true;
    if (e->value && size <= CHANGE_BYTES)
        memcpy(c->got, e->value, size);
    return (0);
}

bool change_send(void)
{
    change_t *c = change_get();
    const inspector_source_t source = { .count_types = count_types,
        .describe = describe, .read_value = read_value,
        .write = write_value };
    const inspector_config_t config = { &source, 4096, 8, 0, 0, 0, 0, "a:b" };
    char why[INSPECTOR_WHY_MOST] = "";
    const char *answer = "";
    inspector_t *in = inspector_open(&config, why);

    c->wrote = false;
    c->answer[0] = 0;
    if (in) {
        (void)inspector_answer(in, c->text, c->len, &answer);
        strncat(c->answer, answer, sizeof(c->answer) - 1);
    }
    inspector_close(in);
    return (c->wrote);
}
