#include <string.h>

int AoAddDirectory(const char *path, const char *prefix);

int MmInitialize(const char *path)
{
    if (path == NULL || strcmp(path, "NOADDONPATH") != 0) {
        if (path)
            AoAddDirectory(path, NULL);
        else
            AoAddDirectory("/lib/dll/mmedia", NULL);
    }
    return 0;
}
