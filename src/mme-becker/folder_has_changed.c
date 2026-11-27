#include "mmeint.h"
#include <dirent.h>
#include <errno.h>
#include <string.h>

int sync_get_dir_signature(const char *dirpath, DIR *dir, char *sig, uint64_t *nfiles_out, uint64_t *ndirs_out, uint64_t *size_out, unsigned char flags);
int sync_has_folder_changed(void *db, uint64_t folderid, const char *signature);

struct sync_thread {
    char pad[0x1f69];
    char cancel;
};

int folder_has_changed(struct sync_ctx *c, uint64_t folderid, const char *path, uint64_t *nfiles, uint64_t *ndirs, uint64_t *size, char *sig)
{
    DIR *dir;
    int flags;
    int rc;

    if (((struct sync_thread *)c->thread)->cancel)
        return 0;
    dir = opendir(path);
    if (dir == 0) {
        mme_log(2, "folder_has_changed", 378, 0, "Failed to open directory \"%s\": %s (%d).", path, strerror(errno), errno);
        return 1;
    }
    flags = dircntl(dir, D_GETFLAG);
    if (flags == -1) {
        if (verbose > 2)
            mme_log(3, "folder_has_changed", 385, 3, "Could not request stat information in dirent \"%s\": %s (%d).", path, strerror(errno), errno);
    } else if (dircntl(dir, D_SETFLAG, flags | D_FLAG_STAT) == -1) {
        if (verbose > 2)
            mme_log(3, "folder_has_changed", 388, 3, "Could not request stat information for dir %s. (%s)", path, strerror(errno));
    }
    if (sync_get_dir_signature(path, dir, sig, nfiles, ndirs, size, 0) == -1) {
        MME_LOG(2, "folder_has_changed", 397, 0, "Could not get folder signature for \"%s\".", path);
        closedir(dir);
        return 1;
    }
    closedir(dir);
    rc = sync_has_folder_changed(c->db, folderid, sig);
    if (rc == 0)
        return 0;
    if (rc == 1)
        return 1;
    mme_log(2, "folder_has_changed", 411, 0, "Could not determine if the folder \"%s\" changed.", path);
    return 1;
}
