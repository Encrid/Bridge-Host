/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#include "os.h"
#include "stops_rules.h"

static const char MAIN[] = "presets = [\"%s\"]\n"
    "phases = [\"a\"]\nagain = {}\nrounds = 1\n"
    "[content]\ngone = 0\npaths = [\"%s\"]\n"
    "[content.arrive]\nnative = \"load\"\n"
    "[backend.native]\nlibrary = \"%s\"\n";
static const char PRESET[] = "presets = [\"%s/world.toml\", "
    "\"%s/native.toml\", \"%s/grants.toml\"]\n"
    "[module.all]\nhot_reload = true\non_error = \"fail\"\n"
    "max_system_failures = 1\nspawns = 4\n";

static bool put_text(const char *path, char *text)
{
    for (char *at = text; *at; at++)
        *at = *at == '\\' ? '/' : *at;
    return (!os_file_write(path, text, strlen(text), 0));
}

bool stops_make_place(void)
{
    stops_t *g = stops_get();
    char text[3 * STOPS_PATH + sizeof(MAIN)] = "";
    char preset[3 * STOPS_PATH + sizeof(PRESET)] = "";

    if (!stops_make_folders())
        return (false);
    snprintf(text, sizeof(text), MAIN, g->preset, g->folder, g->args[3]);
    snprintf(preset, sizeof(preset), PRESET, g->args[2], g->args[2],
        g->args[2]);
    return (put_text(g->deployment, text) && put_text(g->program, text)
        && put_text(g->preset, preset));
}

static bool is_refused(void)
{
    stops_t *g = stops_get();
    deploy_t *d = nullptr;

    g->said = 0;
    d = deploy_open(g->deployment, g->copies);
    deploy_close(d);
    return (!d && g->said);
}

static void check_shut(const char *path)
{
    void *shut = nullptr;

    (void)!os_folder_make(path);
    if (!is_refused())
        stops_fail("a local file that is a folder counts as absent");
    (void)!os_path_remove(path);
    if (!stops_shut(path, &shut))
        stops_fail("the test cannot shut the local file");
    if (!is_refused())
        stops_fail("a local file that does not open counts as absent");
    stops_unshut(shut);
    (void)!os_path_remove(path);
}

void stops_check_local(void)
{
    const stops_t *g = stops_get();
    char text[] = "[records]\nwritten = 5\n";
    char path[STOPS_PATH + 32] = "";
    deploy_t *d = nullptr;

    snprintf(path, sizeof(path), "%s.d", g->deployment);
    (void)!os_folder_make(path);
    strcat(path, "/local.toml");
    if (put_text(path, text))
        d = deploy_open(g->deployment, g->copies);
    if (!d || d->view.written != 5)
        stops_fail("a deployment does not open with its local file");
    deploy_close(d);
    (void)!os_path_remove(path);
    check_shut(path);
}
