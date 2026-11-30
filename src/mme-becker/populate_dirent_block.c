#include "mmeint.h"
#include <dirent.h>
#include <sys/stat.h>

int sync_skip_file(const char *name);

struct dirent_entry {
    char *name;
    char isfile;
    char f5;
};

int populate_dirent_block(const char *dirpath, DIR *dir, struct dirent_entry *entries, unsigned max, char **buf, int *bufsize, unsigned *count, unsigned *nread)
{
    char path[4000];
    struct stat64 st;
    unsigned i;
    int done;
    unsigned n;
    size_t len;
    struct dirent64 *d;
    struct dirent_extra *extra;
    char *p;
    char *np;
    char *q;
    unsigned j;
    int found;

    n = 0;
    memset(*buf, 0, *bufsize);
    memset(entries, 0, max * sizeof(*entries));
    p = *buf;
    *count = n;
    i = 0;
    done = 0;
    do {
        d = readdir64(dir);
        if (d != NULL) {
            n++;
            if (!sync_skip_file(d->d_name)) {
                found = 0;
                for (extra = _DEXTRA_FIRST(d); _DEXTRA_VALID(extra, d); extra = (void *)((_Uintptrt)extra + sizeof(struct dirent_extra) + extra->d_datalen), extra = (void *)(((_Uintptrt)extra + 7) & ~7)) {
                    if (extra->d_type == _DTYPE_STAT || extra->d_type == _DTYPE_LSTAT) {
                        if (S_ISDIR(((struct dirent_extra_stat *)extra)->d_stat.st_mode))
                            entries[i].isfile = 0;
                        else
                            entries[i].isfile = 1;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    path[0] = '\0';
                    strncat(path, dirpath, sizeof(path));
                    strncat(path, "/", sizeof(path));
                    strncat(path, d->d_name, sizeof(path));
                    if (stat64(path, &st) != 0) {
                        mme_log(2, "populate_dirent_block", 508, 0, "Could not get stat info for '%s'", path);
                        return -1;
                    }
                    if (S_ISDIR(st.st_mode))
                        entries[i].isfile = 0;
                    else
                        entries[i].isfile = 1;
                }
                entries[i].f5 = 0;
                len = strlen(d->d_name);
                if (p <= *buf + *bufsize - (len + 1)) {
                    memcpy(p, d->d_name, len + 1);
                    entries[i].name = p;
                    p += len + 1;
                } else {
                    np = realloc(*buf, *bufsize + 0x4000);
                    if (np == NULL) {
                        mme_log(2, "populate_dirent_block", 534, 0, "Could not reallocate memory.");
                        return -1;
                    }
                    if (np != *buf) {
                        q = np;
                        for (j = 0; j < max; j++) {
                            if (entries[j].name != NULL) {
                                entries[j].name = q;
                                q += strlen(q) + 1;
                            } else
                                break;
                        }
                        *buf = np;
                        p = q;
                    }
                    *bufsize += 0x4000;
                    memcpy(p, d->d_name, len + 1);
                    entries[i].name = p;
                    p += len + 1;
                }
                i++;
            }
        } else {
            done = 1;
        }
    } while (d != NULL && i < max);
    *count = i;
    *nread = n;
    do {
        if (done != 0)
            return 1;
    } while (0);
    return 0;
}
