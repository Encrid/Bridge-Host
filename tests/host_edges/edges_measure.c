/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#undef fseek
#undef ftell
#include "edges.h"

int edges_seek(FILE *f, long at, int from)
{
    edges_t *g = edges_get();

    return (++g->calls == g->bad_call ? -1 : fseek(f, at, from));
}

long edges_tell(FILE *f)
{
    edges_t *g = edges_get();

    return (++g->calls == g->bad_call ? -1 : ftell(f));
}

static bool write_file(char *path, const char *bytes, size_t len)
{
    FILE *f = nullptr;
    bool good = false;

    for (uint32_t i = 0; !f && i < 1000; i++) {
        snprintf(path, EDGE_TEXT, "%s.%u", edges_get()->scratch, i);
        f = fopen(path, "wbx");
    }
    good = f && fwrite(bytes, 1, len, f) == len;
    if (f)
        good = !fclose(f) && good;
    return (good);
}

static bool is_right(const char *path, const char *bytes, size_t len)
{
    size_t got = 0;
    char *data = read_whole(path, &got);
    bool right = edges_get()->bad_call ? !data : data && got == len
        && !memcmp(data, bytes, len) && !data[len];

    free(data);
    return (right);
}

const char *edges_check_measure(void)
{
    edges_t *g = edges_get();
    char path[EDGE_TEXT] = "";
    char none[EDGE_TEXT] = "";
    char bytes[64] = "";
    const size_t len = edges_pick(sizeof(bytes) + 1);
    bool right = false;

    for (size_t i = 0; i < len; i++)
        bytes[i] = (char)edges_pick(256);
    g->calls = 0;
    g->bad_call = edges_pick(5);
    g->reach[g->bad_call > 0]++;
    if (!write_file(path, bytes, len))
        return ("the scratch file is refused");
    snprintf(none, sizeof(none), "%s.none", g->scratch);
    right = is_right(g->bad_call == 4 ? none : path, bytes, len);
    if (remove(path))
        return ("the scratch file stays");
    return (right != g->mutant ? nullptr
        : "a file with no known size is read, or a file is refused");
}
