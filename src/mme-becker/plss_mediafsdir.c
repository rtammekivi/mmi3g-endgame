#define _LARGEFILE64_SOURCE 1
#include "mmeint.h"
#include <dirent.h>
#include <sys/stat.h>

int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);

struct plss_mediastore_ops {
    char pad[0x20];
    int (*getcapabilities)(void *db, uint64_t msid, uint64_t *caps);
};

int plss_mediafsdir_getRating(void *db, struct plss_mediastore_ops *ops, uint64_t msid)
{
    uint64_t caps;

    caps = 0;
    ops->getcapabilities(db, msid, &caps);
    if ((caps & 0x20) || (caps & 0x40))
        return 90;
    return 0;
}

int plss_mediafsdir_init(void *db)
{
    return 1;
}

int plss_mediafsdir_updateDevicePlaylists(struct sync_ctx *c, uint64_t plid)
{
    struct sql_arg args[4];
    char file[4000];
    char dir[4000];
    struct stat64 st;
    uint64_t msid;
    void *res;
    DIR *d;
    uint64_t fid;
    int found;
    unsigned offset;
    int rc;
    int more;
    struct dirent64 *ent;
    char *name;
    struct sql_arg *a;
    struct sql_arg *b;
    struct sql_arg *a1;

    res = NULL;
    rc = 0;
    if (plss_delete_playlistdata(c->db, plid) == -1) {
        MME_LOG(2, "plss_mediafsdir_updateDevicePlaylists", 59, 0, "Unable to delete playlistdta");
        return 6;
    }
    if (plss_get_playlist_info(c->db, plid, file, sizeof file, dir, sizeof dir, &msid) == -1) {
        MME_LOG(2, "plss_mediafsdir_updateDevicePlaylists", 66, 0, "Unable to obtain playlist info");
        return 6;
    }
    if ((d = opendir(file)) == NULL) {
        MME_LOG(2, "plss_mediafsdir_updateDevicePlaylists", 74, 0, "Error on opendir \"%s\".", file);
        if (device_mountpath_valid(c->mountpath) == -1)
            return 0x82;
        return 2;
    }
    a1 = &args[1];
    a1->idx = 2;
    a1->type = 1;
    a1->len = 8;
    a1->data = &c->msid;
    for (;;) {
        char *p;
        int rows;
        int i;

        if ((ent = readdir64(d)) == NULL)
            break;
        if (sync_thread_is_cancelled(c->thread)) {
            rc = 0x85;
            break;
        }
        if ((name = strdup(ent->d_name)) == NULL) {
            MME_LOG(1, "plss_mediafsdir_updateDevicePlaylists", 111, 0, "Failure on strdup()");
            rc = 6;
            break;
        }
        if ((p = strrchr(name, '~')) != NULL)
            *p = 0;
        if (ent->d_name[0] == '.' && (ent->d_name[1] == '\0' || (ent->d_name[1] == '.' && ent->d_name[2] == '\0'))) {
            free(name);
            continue;
        }
        offset = 0;
        more = 1;
        b = args;
        b->idx = 1;
        b->type = 3;
        b->len = strlen(name);
        b->data = name;
        b = &args[2];
        b->idx = 3;
        b->type = 1;
        b->value = 10;
        b->len = 8;
        b->data = &b->value;
        found = 0;
        a = b;
        a++;
        do {
            fid = 0;
            a->idx = 4;
            a->type = 1;
            a->value = offset;
            a->len = 8;
            a->data = &args[3].value;
            if (sql_exec(c->db, 0x140, "SELECT library.fid,       mediastores.mountpath || folders.basepath || library.filename    AS fullpath  FROM library,folders,mediastores WHERE library.folderid=folders.folderid   AND folders.msid=mediastores.msid   AND library.msid=?2   AND library.filename=?1 ORDER BY library.fid LIMIT ?3 OFFSET ?4;", args, 4, &res) == -1) {
                free(name);
                closedir(d);
                return 6;
            }
            rows = qdb_rows(res);
            if (rows == 0) {
                MME_VLOG(5, 5, "plss_mediafsdir_updateDevicePlaylists", 172, 6, "No matching files for playlist entry \"%s\".", ent->d_name);
                more = 0;
            } else if (rows > 1) {
                MME_VLOG(5, 5, "plss_mediafsdir_updateDevicePlaylists", 181, 6, "More than one entry found in library for \"%s\".", ent->d_name);
                for (i = 0; i < rows; i++) {
                    if (stat64(qdb_cell(res, 0, 1), &st) == -1) {
                        MME_LOG(2, "plss_mediafsdir_updateDevicePlaylists", 191, 0, "stat() failed on \"%s\": %s (%d).", qdb_cell(res, 0, 1), strerror(errno), errno);
                        more = 0;
                        break;
                    }
                    if (st.st_ino == ent->d_ino) {
                        found = 1;
                        more = 0;
                        break;
                    }
                }
            } else {
                fid = *(uint64_t *)qdb_cell(res, 0, 0);
                found = 1;
                more = 0;
            }
            offset += 10;
        } while (more);
        qdb_freeresult(res);
        if (name)
            free(name);
        if (found) {
            MME_VLOG(5, 5, "plss_mediafsdir_updateDevicePlaylists", 229, 6, "Adding fid=%llu to playlistdata table under plid=%llu", fid, plid);
            plss_insert_playlistdata(c->db, plid, msid, fid);
        } else
            MME_VLOG(5, 5, "plss_mediafsdir_updateDevicePlaylists", 234, 6, "Did not find the coressponding file \"%s\" for this playlist.", ent->d_name);
    }
    closedir(d);
    return rc;
}
