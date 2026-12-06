/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static bool ask_load(const content_t *c, const file_t *f, const char *backend)
{
    say("? load %s, %s, %s\n", f->of->who.identity, backend, f->path);
    return (c->bridge.ask && c->bridge.ask(c->bridge.ud, f->of->who.identity,
        backend, f->path));
}

bool may_arrive(const content_t *c, const file_t *f, const held_t *held,
    bool first)
{
    enum arrive rule = first ? held->start : held->arrive;
    const char *why = "as content.arrive says";
    bool may = rule == ARRIVE_LOAD;

    if (first)
        why = "as content.start says";
    if (rule == ARRIVE_ASK) {
        may = ask_load(c, f, held->name);
        why = "the answer was not yes";
    }
    if (!may)
        say("not loaded: %s: %s, %s, %s\n", f->path, f->of->who.identity,
            held->name, why);
    return (may);
}
