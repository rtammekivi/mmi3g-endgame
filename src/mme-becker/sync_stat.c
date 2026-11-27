#include "sync.h"
#include <dirent.h>
#include <sys/stat.h>

int sync_stat(const char *path, struct dirent *d, struct stat64 *st)
{
    struct dirent_extra *extra;

    for (extra = _DEXTRA_FIRST(d); _DEXTRA_VALID(extra, d); extra = _DEXTRA_NEXT(extra)) {
        if (extra->d_type == _DTYPE_STAT || extra->d_type == _DTYPE_LSTAT) {
            *st = *(struct stat64 *)&((struct dirent_extra_stat *)extra)->d_stat;
            return 0;
        }
    }
    return stat64(path, st);
}
