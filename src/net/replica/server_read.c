/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <stdio.h>

#include "replica.h"

static int64_t read_changes(net_server_t *s)
{
    int64_t got = -2;

    if (s->read)
        got = s->s.w.read_changes(s->s.w.ud, (uint32_t)s->tick, s->changes,
            s->c.changes);
    return (got > (int64_t)s->c.changes ? -2 : got);
}

static bool is_changed(const net_server_t *s, int64_t changes, uint32_t *j,
    uint32_t table)
{
    if (changes < 0)
        return (true);
    while (*j < changes && s->changes[*j].table < table)
        (*j)++;
    return (*j < changes && s->changes[*j].table == table);
}

static void drop_gone(net_server_t *s)
{
    for (uint32_t i = 0; i < s->s.count; i++)
        if (s->spots[i].id && s->spots[i].seen != s->step) {
            s->spots[i].id = 0;
            s->spots[i].changed = s->step;
        }
}

static int read_tables(net_server_t *s, int64_t changes, int64_t tables,
    char *why)
{
    uint32_t j = 0;

    if (tables > (int64_t)s->c.tables) {
        snprintf(why, NET_WHY_MOST, "the world holds %lld tables, past tables "
            "%u", (long long)tables, s->c.tables);
        return (NET_REFUSED);
    }
    for (int64_t i = 0; i < tables; i++)
        if (server_rows(s, &s->tables[i], is_changed(s, changes, &j,
            s->tables[i].table), why))
            return (NET_REFUSED);
    return (0);
}

int server_read(net_server_t *s, char *why)
{
    const int64_t tick = s->s.w.read_tick(s->s.w.ud);
    const int64_t changes = read_changes(s);
    const int64_t tables = s->s.w.list_tables(s->s.w.ud, s->tables,
        s->c.tables);

    if (tick < 0 || changes == -1 || tables < 0) {
        snprintf(why, NET_WHY_MOST, "the world cannot read");
        return (NET_REFUSED);
    }
    if (read_tables(s, changes, tables, why))
        return (NET_REFUSED);
    drop_gone(s);
    s->tick = (uint64_t)tick;
    s->read = true;
    return (0);
}
