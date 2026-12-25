/*
** Copyright (C) 2026 Enkrid
**
** Under the GNU Affero General Public License, version 3 only: see license.
*/
#ifdef _WIN32
    #include <windows.h>
#endif

#include "os.h"
#include "stops_rules.h"

#ifdef _WIN32
bool stops_shut(const char *path, void **shut)
{
    wchar_t wide[STOPS_PATH] = L"\\\\?\\";
    char *whole = os_path_whole(path);
    const bool good = whole && !os_file_write(path, "\n", 1, 0)
        && MultiByteToWideChar(CP_UTF8, 0, whole, -1, wide + 4,
        STOPS_PATH - 4);

    for (wchar_t *at = wide; *at; at++)
        *at = *at == '/' ? '\\' : *at;
    free(whole);
    *shut = good ? CreateFileW(wide, GENERIC_READ, 0, nullptr, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, nullptr) : INVALID_HANDLE_VALUE;
    return (*shut != INVALID_HANDLE_VALUE);
}

void stops_unshut(void *shut)
{
    if (shut != INVALID_HANDLE_VALUE)
        CloseHandle(shut);
}

#else
bool stops_shut(const char *path, void **)
{
    return (!os_link_make(path, "local.toml"));
}

void stops_unshut(void *)
{
}

#endif
