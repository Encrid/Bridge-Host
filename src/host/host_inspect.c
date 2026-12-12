/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "host.h"
#include "inspect.h"

static const char *get_identity(const host_t *h)
{
    static const char *const IDENTITY[] = { "inspector", "identity" };
    const keyed_t k = { IDENTITY, 2 };
    found_t f = config_find(&h->dp.config, config_states_key, &k);

    return (f.at.value ? f.at.value->text : nullptr);
}

static bool open_inspector(host_t *h, const char *identity, char *why)
{
    const inspect_t *i = &h->dp.d.inspector;
    inspector_source_t source = inspect_get_source(h->w);
    inspector_config_t c = { &source, i->tokens, i->rows, i->page, i->bytes,
        i->room, i->describe, identity };
    inspector_socket_t s = { { i->address[0], i->address[1], i->address[2],
        i->address[3] }, (uint16_t)i->port, i->remote == BRIDGE_TRUE, 0,
        i->connections, i->requests, i->write };

    h->in = inspector_open(&c, why);
    h->serve = h->in ? inspector_listen(h->in, &s, why) : nullptr;
    return (h->serve != nullptr);
}

bool host_inspect_open(host_t *h)
{
    const uint8_t *a = h->dp.d.inspector.address;
    const char *identity = get_identity(h);
    const char *as = identity ? "as " : "";
    char why[INSPECTOR_WHY_MOST] = "";

    if (h->dp.d.inspector.socket != BRIDGE_TRUE)
        return (true);
    if (!open_inspector(h, identity, why)) {
        say("inspector: %s\n", why);
        return (false);
    }
    say("inspector: listening on %u.%u.%u.%u:%u, %s%s\n", a[0], a[1], a[2],
        a[3], inspector_get_port(h->serve), as,
        identity ? identity : "read only");
    return (true);
}

void host_inspect_close(host_t *h)
{
    inspector_stop(h->serve);
    inspector_close(h->in);
    h->serve = nullptr;
    h->in = nullptr;
}
