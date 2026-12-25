/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rig.h"

static bool relevant(void *ud, uint32_t client, uint64_t id)
{
    const rig_t *r = ud;
    const uint64_t key = (uint64_t)client << 32 | (uint32_t)id;

    for (uint32_t i = 0; i < r->nhidden; i++)
        if (r->hidden[i] == key)
            return (false);
    return (true);
}

void rig_defaults(rig_t *r)
{
    r->fields[0] = (net_field_t){ .size = 4, .kind = NET_FIELD_INT };
    r->fields[1] = (net_field_t){ .scale = 100.0, .offset = 4, .size = 4,
        .kind = NET_FIELD_FLOAT };
    r->fields[2] = (net_field_t){ .size = 4, .kind = NET_FIELD_INT };
    r->types[0] = (net_type_t){ "game:body", { &r->fields[0], 2,
        sizeof(body_t) } };
    r->types[1] = (net_type_t){ "game:mark", { &r->fields[2], 1, 4 } };
    r->sc = (net_server_config_t){ .relevant = relevant, .ud = r,
        .clients = 1, .budget = 4800, .importance = 1, .tables = 4,
        .changes = 16 };
    r->sc.replica = (net_replica_config_t){ r->types, 1, 100, 16, 4, 1200,
        0 };
    r->cc = (net_client_config_t){ .identity = FAKE_MODULE };
    r->marks = 4;
}

static uint32_t *find_key(rig_t *r, const char *key)
{
    static const char *const KEYS[] = { "clients", "first", "count",
        "baselines", "mtu", "budget", "types", "tables", "changes", "history",
        "input", "keyframe", "links", "fault", "cfault", "size", "nocall",
        "norel", "importance", "window", "start", "bytes", "spoil",
        "wide", "marks", "rot", "mute" };
    uint32_t *const AT[] = { &r->sc.clients, &r->sc.replica.first,
        &r->sc.replica.count, &r->sc.replica.baselines, &r->sc.replica.mtu,
        &r->sc.budget, &r->sc.replica.type_count, &r->sc.tables,
        &r->sc.changes, &r->cc.history, &r->cc.input_bytes,
        &r->chain.keyframe, &r->chain.history, &r->world.fault,
        &r->worlds[0].fault, &r->types[0].layout.size, &r->nocall,
        &r->norel, &r->sc.importance, &r->cc.window, &r->start, &r->bytes,
        &r->spoil, &r->wide, &r->marks, &r->rot, &r->mute };

    for (uint32_t i = 0; i < sizeof(KEYS) / sizeof(KEYS[0]); i++)
        if (!strcmp(key, KEYS[i]))
            return (AT[i]);
    return (nullptr);
}

static bool set_wide(rig_t *r, const char *key, const char *value)
{
    const char *text = value[0] == '-' ? nullptr : value;

    if (!strcmp(key, "name"))
        r->types[0].name = text;
    if (!strcmp(key, "identity"))
        r->cc.identity = text;
    if (!strcmp(key, "memory"))
        r->memory = strtoull(value, nullptr, 10);
    if (!strcmp(key, "cmemory"))
        r->cmemory = strtoull(value, nullptr, 10);
    if (!strcmp(key, "blend"))
        r->cc.blend = strtod(value, nullptr);
    return (!strcmp(key, "memory") || !strcmp(key, "cmemory")
        || !strcmp(key, "name") || !strcmp(key, "identity")
        || !strcmp(key, "blend"));
}

bool rig_set(rig_t *r, const char *word)
{
    char key[32] = "";
    const char *equals = strchr(word, '=');
    uint32_t *at = nullptr;

    if (!equals || (size_t)(equals - word) >= sizeof(key))
        return (false);
    memcpy(key, word, (size_t)(equals - word));
    if (set_wide(r, key, equals + 1))
        return (true);
    at = find_key(r, key);
    if (at)
        *at = (uint32_t)strtoul(equals + 1, nullptr, 10);
    return (at != nullptr);
}
