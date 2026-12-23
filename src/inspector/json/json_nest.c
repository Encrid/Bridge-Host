/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "json.h"

#if defined(BH_TEST_CUT_DEPTH) && !defined(BH_TEST_BUILD)
    #error BH_TEST_CUT_DEPTH is for the test build of Bridge-Host only
#endif

#ifdef BH_TEST_CUT_DEPTH

constexpr uint32_t JSON_NEST_MOST = JSON_DEPTH_MOST + 1;

#else

constexpr uint32_t JSON_NEST_MOST = JSON_DEPTH_MOST;

#endif

static int read_member(json_reader_t *r, bool keyed)
{
    if (!keyed)
        return (json_read_value(r));
    json_skip_space(r);
    if (r->at >= r->len || r->text[r->at] != '"' || json_read_string(r))
        return (-1);
    json_skip_space(r);
    if (r->at >= r->len || r->text[r->at] != ':')
        return (-1);
    r->at++;
    return (json_read_value(r));
}

static int read_members(json_reader_t *r, int32_t t, char close, bool keyed)
{
    int result = 0;
    char sep = ',';

    json_skip_space(r);
    if (r->at < r->len && r->text[r->at] == close) {
        r->at++;
        return (0);
    }
    while (!result && sep == ',') {
        result = read_member(r, keyed);
        json_skip_space(r);
        sep = r->at < r->len ? r->text[r->at++] : '\0';
        r->tokens[t].size += !result;
        result = result || (sep != ',' && sep != close);
    }
    return (result ? -1 : 0);
}

static int read_nest(json_reader_t *r, enum json_kind kind)
{
    int32_t t = json_take(r, kind);
    int result = -1;

    if (t < 0 || r->depth >= JSON_NEST_MOST)
        return (-1);
    r->depth++;
    r->at++;
    result = read_members(r, t, kind == JSON_OBJECT ? '}' : ']',
        kind == JSON_OBJECT);
    r->depth--;
    r->tokens[t].len = r->at - r->tokens[t].start;
    r->tokens[t].next = r->count;
    return (result);
}

int json_read_object(json_reader_t *r)
{
    return (read_nest(r, JSON_OBJECT));
}

int json_read_array(json_reader_t *r)
{
    return (read_nest(r, JSON_ARRAY));
}
