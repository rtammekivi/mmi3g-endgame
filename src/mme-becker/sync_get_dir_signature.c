#include "sync.h"
#include <dirent.h>
#include <sys/stat.h>

struct MD5Context {
    unsigned buf[4];
    unsigned bits[2];
    unsigned char in[64];
};

void MD5Init(struct MD5Context *ctx);
void MD5Update(struct MD5Context *ctx, unsigned char const *buf, unsigned len);
void MD5Final(char digest[16], struct MD5Context *ctx);
int sync_skip_file(const char *name);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);

#define sync_max_dir_entries (*(unsigned *)0x0822ba34)

int sync_get_dir_signature(const char *dirpath, DIR *dir, char *sig, uint64_t *nfiles_out, uint64_t *ndirs_out, uint64_t *size_out, unsigned char flags)
{
    struct stat64 st;
    char path[4096];
    char digest[16];
    struct MD5Context ctx;
    struct dirent64 *d;
    char *dup;
    char *p;
    char *t;
    int left;
    int n;
    unsigned count;
    uint64_t nfiles;
    uint64_t ndirs;
    uint64_t size;
    int strip;
    unsigned i;

    dup = NULL;
    p = path + snprintf(path, sizeof path - 1, "%s", dirpath);
    left = sizeof path - 1 - (p - path);
    count = 0;
    nfiles = 0;
    ndirs = 0;
    size = 0;
    if (p[-1] != '/')
        memcpy(p++, (char *)0x08214e78, 2);
    MD5Init(&ctx);
    strip = flags & 1;
    while ((d = readdir64(dir)) != NULL && ++count <= sync_max_dir_entries) {
        if (sync_skip_file(d->d_name))
            continue;
        if (strip) {
            dup = strdup(d->d_name);
            if (dup == NULL) {
                MME_LOG(2, "sync_get_dir_signature", 2694, 0, "strdup() failure\n");
                return 0;
            }
            t = strrchr(dup, '~');
            if (t != NULL)
                *t = 0;
        }
        n = snprintf(p, left, "%s", d->d_name);
        if (sync_stat(path, d, &st) == 0) {
            if (strip)
                n = snprintf(p, left, "%s", dup);
            if (S_ISREG(st.st_mode)) {
                nfiles++;
                snprintf(p + strlen(p), left - n, "%lld%d", st.st_size, st.st_mtime);
                size += st.st_size;
            } else if (S_ISDIR(st.st_mode)) {
                ndirs++;
                snprintf(p + strlen(p), left - n, "%lld%d", st.st_size, st.st_mtime);
            } else {
                free(dup);
                continue;
            }
            MD5Update(&ctx, (unsigned char *)path, strlen(path));
        } else if (errno == ENOENT) {
            MME_LOG(2, "sync_get_dir_signature", 2735, 0, "File '%s' disappeared", path);
        } else {
            MME_LOG(2, "sync_get_dir_signature", 2737, 0, "Error with stat on %s. %d", d->d_name, errno);
        }
        free(dup);
    }
    MD5Final(digest, &ctx);
    for (i = 0; i < 16; i++)
        sprintf(sig + i * 2, "%02hhX", digest[i]);
    rewinddir(dir);
    if (nfiles_out)
        *nfiles_out = nfiles;
    if (ndirs_out)
        *ndirs_out = ndirs;
    if (size_out)
        *size_out = size;
    return 1;
}
