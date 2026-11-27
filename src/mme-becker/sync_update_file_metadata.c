#include "sync.h"
#include <alloca.h>

int sync_update_file_metadata(void *db, uint64_t msid, const char *path, uint64_t fid, struct md *md)
{
    struct sync_file f;
    struct sql_arg arg0;
    struct sql_arg arg1;
    struct sql_arg arg2;
    void *res;
    char *dir;
    char *file;
    char *p;
    int rc;

    if (fid == 0) {
        dir = alloca(strlen(path) + 1);
        if (dir == NULL)
            return -1;
        strcpy(dir, path);
        p = strrchr(dir, '/');
        if (p == NULL) {
            MME_LOG(2, "sync_update_file_metadata", 3237, 0, "Invalid filename (%s) passed in for metadata update", path);
            return -1;
        }
        file = alloca(strlen(p) + 1);
        strcpy(file, p);
        p[1] = '\0';
        arg0.idx = 1;
        arg0.type = 1;
        arg0.len = 8;
        arg0.data = &msid;
        arg1.idx = 2;
        arg1.type = 3;
        arg1.len = strlen(file);
        arg1.data = file;
        arg2.idx = 3;
        arg2.type = 3;
        arg2.len = strlen(dir);
        arg2.data = dir;
        if (sql_exec(db, 18, "SELECT fid  FROM library WHERE filename=?2   AND folderid=(SELECT folderid                   FROM folders                  WHERE msid=?1                    AND basepath=?3);", &arg0, 3, &res) == -1) {
            MME_LOG(2, "sync_update_file_metadata", 3261, 0, "Could not lookup fid to update metadata for. msid=%llu, filename=%s", msid, file);
            return -1;
        }
        if (qdb_rows(res) != 1) {
            qdb_freeresult(res);
            if (verbose > 4)
                MME_LOG(5, "sync_update_file_metadata", 3268, 5, "Not updating metadata for filename %s because it has no fid", path);
            errno = ENOENT;
            return -1;
        }
        fid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    }
    memset(&f, 0, sizeof f);
    f.fid = fid;
    f.msid = msid;
    f.year = md->year;
    f.discnum = md->discnum;
    f.tracknum = md->tracknum;
    f.f32 = md->f32;
    f.bitrate = md->bitrate;
    f.f80 = md->f80;
    f.num_channels = md->num_channels;
    f.samplerate = md->samplerate;
    f.last_sync = mmpl_get_time_now();
    f.accurate = 1;
    f.f104 = md->f104;
    if (*md->title)
        f.title = strdup(md->title);
    if (*md->artist)
        f.artist = strdup(md->artist);
    if (*md->album)
        f.album = strdup(md->album);
    if (*md->genre)
        f.genre = strdup(md->genre);
    if (*md->composer)
        f.composer = strdup(md->composer);
    if (*md->description)
        f.description = strdup(md->description);
    rc = sync_addSecondPassFile(&f);
    if (rc != -1) {
        sync_merge(1);
        rc = 0;
    }
    return rc;
}
