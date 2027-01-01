#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

/* Path of a file in the user's own folder (so that updating the game keeps it):
 * $XDG_..._HOME or %HOME%/<fallback>, then /<game>/<name>.  Folders are made as needed. */
static const char *userFile(const char *variable, const char *fallback,
                            const char *game, const char *name)
{
    static char path[512];
    const char *base = getenv(variable), *home = getenv("HOME");
    char *p;

    if (base && *base)
        snprintf(path, sizeof path, "%s/%s/%s", base, game, name);
    else
        snprintf(path, sizeof path, "%s/%s/%s/%s", home ? home : ".", fallback, game, name);
    for (p = path + 3; *p; p++)
        if (*p == '/') { *p = 0; mkdir(path, 0777); *p = '/'; }
    return path;
}
