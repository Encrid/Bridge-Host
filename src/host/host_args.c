/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifdef _WIN32
    #include <corecrt_startup.h>
    #include <stdlib.h>
    #include <windows.h>
#endif

#include "host.h"

char **host_take_args([[maybe_unused]] int *count, char **argv)
{
#ifdef _WIN32
    static char text[HOST_LINE];
    static char *args[HOST_ARGS];
    int used = 0;

    if (_configure_wide_argv(_crt_argv_unexpanded_arguments))
        return (argv);
    *count = __argc;
    for (int i = 0; i < __argc; i++) {
        args[i] = text + used;
        used += WideCharToMultiByte(CP_UTF8, 0, __wargv[i], -1, args[i],
            HOST_LINE - used, nullptr, nullptr);
    }
    return (args);
#else
    return (argv);
#endif
}
