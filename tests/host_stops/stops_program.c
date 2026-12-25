/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "os.h"
#include "stops_rules.h"

static int64_t take_status(os_process_t *p)
{
    const char *bytes = nullptr;
    size_t len = 0;
    int64_t status = -1;

    while (os_process_read(p, STOPS_WAIT, &bytes, &len) == OS_OUTPUT)
        continue;
    if (os_process_wait(p, STOPS_WAIT, &status))
        os_process_kill(p);
    os_process_free(p);
    return (status);
}

static void split_path(char *folder, char *name)
{
    stops_t *g = stops_get();
    const size_t cut = config_folder_size(g->program);

    g->reach[REACH_DRIVE] += g->drive && (g->program[1] == ':'
        || g->program[0] == '/');
    if (!g->drive || g->program[1] != ':') {
        strcpy(folder, ".");
        strcpy(name, g->program);
        return;
    }
    snprintf(folder, STOPS_PATH, "%.*s", (int)cut, g->program);
    snprintf(name, STOPS_PATH, "%.2s%s", g->program, g->program + cut);
}

void stops_check_program(void)
{
    stops_t *g = stops_get();
    char folder[STOPS_PATH] = "";
    char name[STOPS_PATH] = "";
    char cut[64] = "";
    const char *const env[] = { cut, nullptr };
    const bool is_cut = !strncmp(g->cut, "host-", 5);
    const char *const argv[] = { g->args[5 + is_cut], name, nullptr };
    os_process_t *p = nullptr;

    split_path(folder, name);
    snprintf(cut, sizeof(cut), "STOPS_CUT=%s", g->cut);
    p = os_process_start(&(os_process_start_t){ .argv = argv,
        .folder = folder, .env = env });
    if (!p || take_status(p))
        stops_fail("the program does not run a deployment");
}
