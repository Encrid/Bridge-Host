/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#undef setlocale
#undef _configure_wide_argv
#include <locale.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <corecrt_startup.h>
#endif

#include "path_cut.h"

static bool is_cut(const char *name)
{
    const char *cut = getenv("STOPS_CUT");

    return (cut && !strcmp(cut, name));
}

char *cut_locale(int kind, const char *name)
{
    return (is_cut("host-lock") ? nullptr : setlocale(kind, name));
}

int cut_wide(int mode)
{
#ifdef _WIN32
    if (!is_cut("host-letters"))
        return (_configure_wide_argv((_crt_argv_mode)mode));
#endif
    return (mode);
}
