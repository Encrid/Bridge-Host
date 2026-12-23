/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rows.h"
#include "world_fake.h"
#include "world_refusals.h"

constexpr int SEEDS_MOST = 64;
constexpr int TRIES = 64;
constexpr size_t ASK_MOST = 4096;
constexpr uint32_t ENTITY_COUNT = 4;
constexpr int NAME_ROOM = 160;
constexpr uint32_t LIST_PAGE = 2;

static const char *const NAMES[] = { "game:Body", "game:Dead",
    "game:Flags", "game:Lit", "game:Loop", "game:Mode", "game:Score",
    "game:Vec", "game:World", "game:Zone", "game:Hit", "game:Ring" };
static const char MOST_TEXT[] = "{\"code\":-32602,\"message\":\"most is a "
    "whole number, from 1 to the page of the inspector\"}";
static const char NAME_TEXT[] = "{\"code\":-32602,\"message\":\"name is a "
    "string of 1 to 127 bytes, with no escape\"}";
static const char NONE_TEXT[] = "{\"code\":-32602,\"message\":\"the world "
    "holds no type of this name\"}";

static uint64_t seeds[SEEDS_MOST];
static int seed_count;
static char answer[RPC_TEXT_MOST];
static char twice[RPC_TEXT_MOST];

static uint64_t next(uint64_t *x)
{
    *x ^= *x << 13;
    *x ^= *x >> 7;
    *x ^= *x << 17;
    return (*x);
}

static uint32_t pick(uint64_t *x, uint32_t below)
{
    return ((uint32_t)(next(x) % below));
}

/* one request to a new inspector over the fake world, as the old rows ran */
static const char *ask(int fault, uint32_t page, uint32_t room,
    const char *request)
{
    static int kept;
    static char why[RPC_TEXT_MOST];
    inspector_source_t source = {};
    inspector_config_t c = {};
    inspector_t *in = nullptr;
    const char *out = nullptr;
    size_t n = 0;

    kept = fault;
    source = rpc_get_source(&kept, "full");
    c = (inspector_config_t){ &source, 256, page, LIST_PAGE, RPC_TEXT_MOST,
        RPC_TEXT_MOST, room,
        fault == FAKE_READ_ONLY ? nullptr : "game:tools@1.0.0" };
    fake_add_world(&source);
    in = inspector_open(&c, why);
    n = inspector_answer(in, request, strlen(request), &out);
    (void)snprintf(answer, sizeof(answer), "%.*s", (int)n, out ? out : "");
    inspector_close(in);
    return (answer);
}

static int count_of(const char *text, const char *part)
{
    int n = 0;

    for (const char *at = strstr(text, part); at; at = strstr(at + 1, part))
        n++;
    return (n);
}

/* page: a list answer holds min(most, count - from) items, and next is
** the index after them or null; a most of 0 or past the page is refused */
static const char *page_fault(uint64_t *x, bool wide)
{
    static char fault[ASK_MOST];
    char request[ASK_MOST];
    char want[ASK_MOST];
    bool types = pick(x, 2);
    uint32_t count = types ? FAKE_TYPES : ENTITY_COUNT;
    uint32_t page = LIST_PAGE;
    uint32_t from = pick(x, count);
    uint32_t most = pick(x, page + 3);
    bool given = pick(x, 4);
    uint32_t id = pick(x, 1'000'000);
    uint32_t take = given ? most : page;
    uint32_t got = 0;
    const char *a = nullptr;

    (void)snprintf(request, sizeof(request), "{\"jsonrpc\":\"2.0\",\"id\":%"
        PRIu32 ",\"method\":\"world.%s\",\"params\":{\"from\":%" PRIu32 "%s%"
        PRIu32 "}}", id, types ? "types" : "entities", from,
        given ? ",\"most\":" : ",\"x\":", most);
    a = ask(0, 8, 0, request);
    if (given && (most == 0 || most > page + wide)) {
        (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":%"
            PRIu32 ",\"error\":%s}", id, MOST_TEXT);
        if (strcmp(a, want))
            return (snprintf(fault, sizeof(fault), "%s gives %s", request,
                a), fault);
        return (nullptr);
    }
    take = take < count - from ? take : count - from;
    got = (uint32_t)count_of(a, types ? "{\"index\":" : "{\"id\":");
    (void)snprintf(want, sizeof(want), "],\"count\":%" PRIu32 ",\"next\":",
        count);
    if (got != take || !strstr(a, want))
        return (snprintf(fault, sizeof(fault), "%s gives %s", request, a),
            fault);
    if (from + take < count)
        (void)snprintf(want, sizeof(want), "\"next\":%" PRIu32 "}}",
            from + take);
    else
        (void)snprintf(want, sizeof(want), "\"next\":null}}");
    if (!strstr(a, want))
        return (snprintf(fault, sizeof(fault), "%s gives %s", request, a),
            fault);
    return (nullptr);
}

/* name: a name of 1 to 127 bytes with no escape is looked up, any other
** name is refused with the name text; a held name gives its type */
static const char *name_fault(uint64_t *x, bool loose)
{
    static char fault[ASK_MOST];
    char request[ASK_MOST];
    char name[NAME_ROOM + 8] = "";
    char want[ASK_MOST];
    uint32_t shape = pick(x, 5);
    uint32_t len = pick(x, NAME_ROOM);
    bool escape = false;
    bool held = false;
    const char *a = nullptr;

    if (shape == 0) {
        (void)snprintf(name, sizeof(name), "%s", NAMES[pick(x, FAKE_TYPES)]);
        held = true;
    }
    if (shape == 1 || shape == 2) {
        len = shape == 1 ? 120 + pick(x, 16) : len;
        for (uint32_t i = 0; i < len; i++)
            name[i] = (char)('a' + pick(x, 26));
        name[len] = '\0';
    }
    if (shape == 3) {
        (void)snprintf(name, sizeof(name), "game:Bod\\u00%02x",
            0x61 + pick(x, 26));
        escape = true;
    }
    len = (uint32_t)strlen(name);
    if (shape == 4)
        (void)snprintf(request, sizeof(request), "{\"jsonrpc\":\"2.0\",\"id\":"
            "7,\"method\":\"world.type\",\"params\":{\"name\":%" PRIu32 "}}",
            len);
    else
        (void)snprintf(request, sizeof(request), "{\"jsonrpc\":\"2.0\",\"id\":"
            "7,\"method\":\"world.type\",\"params\":{\"name\":\"%s\"}}", name);
    a = ask(0, 8, 0, request);
    if (shape == 4 || escape || len == 0 || len > INSPECTOR_NAME_MOST + loose)
        (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"error\":%s}", NAME_TEXT);
    else if (!held)
        (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"error\":%s}", NONE_TEXT);
    else
        (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":7,"
            "\"result\":{\"name\":\"%s\",", name);
    if (strncmp(a, want, strlen(want)))
        return (snprintf(fault, sizeof(fault), "%s gives %s", request, a),
            fault);
    return (nullptr);
}

/* refuse: each trigger of the refusal list gives its error with the id of
** the request, and the same trigger again gives the same answer */
static const char *refuse_fault(uint64_t *x, bool swap)
{
    static char fault[ASK_MOST];
    char request[ASK_MOST];
    char want[ASK_MOST];
    uint32_t k = pick(x, REFUSAL_COUNT);
    const refusal_t *r = &REFUSALS[k];
    const refusal_t *t = &REFUSALS[swap ? (k + 1) % REFUSAL_COUNT : k];
    uint32_t id = pick(x, 1'000'000);
    const char *at = strstr(r->request, "\"id\":1,");

    if (!at)
        return ("a request of the list has no id 1");
    (void)snprintf(request, sizeof(request), "%.*s\"id\":%" PRIu32 ",%s",
        (int)(at - r->request), r->request, id, at + 7);
    (void)snprintf(want, sizeof(want), "{\"jsonrpc\":\"2.0\",\"id\":%" PRIu32
        ",\"error\":%s}", id, t->error);
    (void)snprintf(twice, sizeof(twice), "%s", ask(r->fault, r->page, r->room,
        request));
    if (strcmp(twice, want) || strcmp(twice, ask(r->fault, r->page, r->room,
        request)))
        return (snprintf(fault, sizeof(fault), "fault %d: %s gives %s",
            r->fault, request, twice), fault);
    return (nullptr);
}

static int check(const char *rule, const char *(*fn)(uint64_t *, bool),
    bool mutant, int tries)
{
    for (int s = 0; s < seed_count; s++) {
        uint64_t x = seeds[s] ? seeds[s] : 1;

        for (int t = 0; t < tries; t++) {
            const char *f = fn(&x, mutant);

            if (f) {
                printf("seed %" PRIu64 ": %s\n", seeds[s], f);
                return (1);
            }
        }
    }
    printf("rule %s: %d seeds pass\n", rule, seed_count);
    return (0);
}

static int run(int count, char **words)
{
    bool mutant = count > 2;

    if (count < 2)
        return (2);
    if (!strcmp(words[1], "page"))
        return (check("page", page_fault, mutant && !strcmp(words[2],
            "wide"), TRIES));
    if (!strcmp(words[1], "name"))
        return (check("name", name_fault, mutant && !strcmp(words[2],
            "loose"), TRIES));
    if (!strcmp(words[1], "refuse"))
        return (check("refuse", refuse_fault, mutant && !strcmp(words[2],
            "swap"), (int)REFUSAL_COUNT));
    return (2);
}

static int read_seeds(const char *path)
{
    FILE *f = fopen(path, "r");
    unsigned long long v = 0;

    if (!f)
        return (printf("no seeds file\n"), 1);
    while (seed_count < SEEDS_MOST && fscanf(f, "%llu", &v) == 1)
        seeds[seed_count++] = (uint64_t)v;
    (void)fclose(f);
    return (seed_count ? 0 : (printf("no seeds\n"), 1));
}

int main(int argc, char **argv)
{
    if (argc < 2 || read_seeds(argv[1]))
        return (1);
    return (rows_run(run));
}
