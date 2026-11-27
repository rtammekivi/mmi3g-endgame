#include "mmeint.h"

int mss_bfsrecurse_sync_folder(struct sync_ctx *c, uint64_t folderid, const char *folder)
{
    char ent[168];
    int first;
    int result;
    char *path;
    int size;

    first = 1;
    result = 6;
    if (verbose > 3)
        mme_log(5, "mss_bfsrecurse_sync_folder", 265, 4, "Attempting folder sync on media store %llu folder \"%s\".", c->msid, folder);
    size = 4000;
    if ((path = malloc(size)) == 0) {
        mme_log(2, "mss_bfsrecurse_sync_folder", 281, 0, "Error allocating %d bytes for path buffer.", size);
    } else {
        snprintf(path, 3999, "%s%s", c->mountpath, folder);
        result = mss_bfsrecurse(c, path, 4000, ent, folderid, &first, 0);
    }
    if (path)
        free(path);
    return result;
}
