/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "bridge_native.h"
#include "bridge_schema.h"

[[gnu::section(MANIFEST_SECTION), gnu::used, gnu::retain]]
static const char WHO[] = MANIFEST;

BRIDGE_SCHEMA_STRUCT_TYPE(note_t, { bridge_text_t text; });
BRIDGE_SCHEMA_STRUCT_DESC(note_t, { bridge_text_t text; });

static uint32_t *get_slot(void)
{
    static uint32_t slot;

    return (&slot);
}

BRIDGE_NATIVE(note)
{
    static const char TEXT[] = "a note of more than 16 bytes, on the heap";
    static bool spawned;
    note_t note = {};
    uint64_t id = spawned ? 0 : api->spawn(api);

    if (spawned)
        return (0);
    spawned = true;
    note.text = bridge_native_put_text(api, TEXT, sizeof(TEXT) - 1);
    BRIDGE_NATIVE_ATTACH(api, id, *get_slot(), note);
    return (0);
}

BRIDGE_NATIVE(init)
{
    uint32_t *slot = get_slot();

    *slot = BRIDGE_NATIVE_COMPONENT(api, "bridge-host:note_t", note_t,
        BRIDGE_DELETE, BRIDGE_TABLE, BRIDGE_ON_DESTROY_REMOVE);
    BRIDGE_NATIVE_ADD_SYSTEM(api, "note", "update", slot, 0, slot, 1,
        nullptr, 0);
    return (0);
}

BRIDGE_NATIVE(shutdown)
{
    return (0);
}

BRIDGE_NATIVE(reload)
{
    return (0);
}
