#include "mmeint.h"

int plss_pls_find_fid(void *db, const char *path, const char *dir, int unused, uint64_t msid, uint64_t plid)
{
    uint64_t fid;

    if (plss_match_filename(db, path, dir, &fid, msid) == -1)
        return 6;
    if (fid == 0)
        MME_VLOG(2, 3, "plss_pls_find_fid", 60, 3, "Could not find filename for playlist %llu file= '%s'.", plid, path);
    if (plss_insert_playlistdata(db, plid, msid, fid) == -1)
        return 6;
    return 0;
}

int plss_pls_getRating(void *db, uint64_t msid, int a, int b, uint64_t plid)
{
    char file[4000];
    char *ext;

    if (plss_get_playlist_filename(db, plid, file, sizeof file) == -1) {
        mme_log(2, "plss_pls_getRating", 81, 0, "Could not get filename for playlist sync");
        return 0;
    }
    if ((ext = mme_util_getextension(file)) != 0 && stricmp("pls", ext) == 0)
        return 90;
    return 1;
}
