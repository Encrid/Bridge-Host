/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "deploy.h"

static const char *const ARRIVE_WORDS[] = { nullptr, "ask", "load", "leave" };

const char *deploy_arrive(const deploy_t *d, const char *backend, bool first)
{
    const held_t *held = get_held(d, backend);

    if (!held)
        return (nullptr);
    return (ARRIVE_WORDS[first ? held->start : held->arrive]);
}

int deploy_state(const deploy_t *d, const deploy_module_t *m,
    manifest_made_t *made, bridge_artifact_t *a)
{
    const handed_t of = { m->who, (char *)m->bytes, m->len };
    made_t own = { *made };
    const char *prefix = state_keep_prefix(&own, "not loaded", m->path,
        m->who.identity);
    const stating_t s = { &d->config, &of, prefix, false, &own };
    int load = config_load(d, m->who.identity, prefix);

    if (!load)
        say("not loaded: %s: %s, as content.load says\n", m->path,
            m->who.identity);
    *a = (bridge_artifact_t){ .backend = m->who.backend, .bytes = m->bytes,
        .len = m->len };
    if (!strcmp(m->who.backend, "native"))
        a->path = m->path;
    if (load > 0 && !state_found(&s, &a->cfg))
        load = -1;
    *made = own.lib;
    return (load);
}

uint32_t deploy_unfound(const deploy_t *d, const deploy_found_t *found)
{
    return (config_unfound(d, found));
}
