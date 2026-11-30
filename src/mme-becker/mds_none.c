#include "mmeint.h"

char dvdvideo_devicefid_create = 1;
char dvdaudio_devicefid_create = 1;

int none_getRating(void)
{
    return 1;
}

int none_init(void)
{
    void *e;

    if (verbose > 1)
        mme_log(5, "none_init", 32, 2, "Initializing MDS 'none'.");
    if ((e = conf_get_element("Database/Synchronization/MDS/dvdifo")) == 0)
        return 0;
    if (conf_get_bool_from_element_attr(e, "dvdaudio/devicefid", "create", &dvdaudio_devicefid_create, 1) == -1) {
        if (verbose > 0)
            mme_log(3, "none_init", 43, 1, "Unable to get DVD-A device/navigator file ID insertion setting.");
        return -1;
    }
    if (!dvdaudio_devicefid_create && verbose > 0)
        mme_log(5, "none_init", 47, 1, "DVD-A device/navigator file ID insertion disabled.");
    if (conf_get_bool_from_element_attr(e, "dvdvideo/devicefid", "create", &dvdvideo_devicefid_create, 1) == -1) {
        if (verbose > 0)
            mme_log(3, "none_init", 53, 1, "Unable to get DVD-V device/navigator file ID insertion setting.");
        return -1;
    }
    if (!dvdvideo_devicefid_create && verbose > 0)
        mme_log(5, "none_init", 57, 1, "DVD-V device/navigator file ID insertion disabled.");
    return 0;
}

#pragma pack(4)
struct cd_metadata {
    unsigned year;
    uint64_t album_id;
    uint64_t genre_id;
    uint64_t artist_id;
    uint64_t composer_id;
    uint64_t opus_id;
    uint64_t soloist_id;
    uint64_t ensemble_id;
};
#pragma pack()

struct none_trackinfo {
    int first;
    unsigned ntracks;
    int start[100];
    int length[100];
    char pad[800];
};

struct none_thread {
    char pad[16];
    uint64_t stamp;
    char pad24[0x1f5c - 24];
    int status;
};

int audiocd_trackinfo_get(const char *path, struct none_trackinfo *ti, void *toc);
int audiocd_check_dts(const char *path);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int mmpl_audiocd_getfolderid(void *db, uint64_t msid, uint64_t *folderid, int *filecount);
int mmpl_audiocd_updatefilecnt(void *db, uint64_t folderid, int count);
int mmpl_createdevfid(void *db, uint64_t msid, const char *title, int ftype, char notify, int type);
int mmpl_audiocd_updatetrk(void *db, uint64_t msid, int trk, struct cd_metadata md, const char *mdtitle, int duration, int size, int accurate, int dts, int *notify, uint64_t time, int id, uint64_t folderid, int *filecnt, int count);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);

int none_updateMediastoreMetaData(struct sync_ctx *c)
{
    char name[256];
    struct sql_arg arg;
    struct none_trackinfo ti;
    uint64_t folderid;
    int count;
    int flag;
    int filecnt;
    uint64_t msid;
    void *res;
    void *db;
    const char *mountpath;
    uint64_t type;
    int dts;
    uint64_t stamp;
    int rc;
    int trk;
    unsigned i;
    uint64_t none;

    none = 1;
    res = NULL;
    folderid = 0;
    count = 0;
    filecnt = 0;
    flag = 1;
    db = c->db;
    msid = c->msid;
    rc = 0;
    mountpath = c->mountpath;
    type = c->storagetype;
    if (sync_thread_is_cancelled(c->thread))
        return 5;
    stamp = ((struct none_thread *)c->thread)->stamp;
    if (mountpath == NULL || type == 0)
        return 6;
    switch (type) {
    case 1:
        if (audiocd_trackinfo_get(mountpath, &ti, 0) != 0) {
            if (verbose > 0)
                mme_log(3, "none_updateMediastoreMetaData", 106, 1, "Unable to get the number of tracks for CD");
            if (device_mountpath_valid(c->mountpath) == -1)
                return 0x82;
            return 2;
        }
        dts = audiocd_check_dts(mountpath);
        if (sql_lock(db, 3) < 0) {
            MME_LOG(2, "none_updateMediastoreMetaData", 122, 0, "MDS-NONE: Could not lock DB: %s, (%s)", mountpath, strerror(errno));
            return 6;
        }
        if (mmpl_audiocd_getfolderid(db, msid, &folderid, &count) == -1)
            return 6;
        trk = 1;
        for (i = 1; i <= ti.ntracks; i++) {
            if (mmpl_audiocd_updatetrk(db, msid, trk, (struct cd_metadata){ 0, none, none, none, 1, 1, 1, 1 }, NULL, ti.start[i - 1], ti.length[i - 1], 0, dts, &flag, stamp, ((struct none_thread *)c->thread)->status, folderid, &filecnt, count) == -1) {
                rc = 6;
                break;
            }
            trk++;
        }
        if (mmpl_audiocd_updatefilecnt(db, folderid, filecnt) != -1) {
            if (sql_commit(db) < 0) {
                MME_LOG(2, "none_updateMediastoreMetaData", 169, 0, "MDS-NONE: Could not commit DB: %s, (%s)", mountpath, strerror(errno));
                sql_rollback(db);
                rc = 6;
            }
        } else {
            rc = 6;
            sql_rollback(db);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if ((type == 6 && dvdvideo_devicefid_create) || (type == 3 && dvdaudio_devicefid_create) || type == 4 || type == 5) {
            arg.idx = 1;
            arg.type = 1;
            arg.len = 8;
            arg.data = &msid;
            if (sql_exec(db, 257, "SELECT name  FROM mediastores WHERE msid=?1 LIMIT 1;", &arg, 1, &res) == -1)
                return 6;
            if (qdb_rows(res) != 1) {
                qdb_freeresult(res);
                mme_log(2, "none_updateMediastoreMetaData", 201, 0, "Error getting name for media store %llu: no rows", msid);
                return 6;
            }
            name[0] = 0;
            if (qdb_cell(res, 0, 0)) {
                memccpy(name, qdb_cell(res, 0, 0), 0, sizeof(name));
                name[sizeof(name) - 1] = 0;
            }
            qdb_freeresult(res);
            if (mmpl_createdevfid(db, msid, name, 5, 1, ((struct none_thread *)c->thread)->status) == -1) {
                mme_log(2, "none_updateMediastoreMetaData", 215, 0, "Unable to create device fid: %s (%d)", strerror(errno), errno);
                return 6;
            }
        }
        break;
    default:
        mme_log(2, "none_updateMediastoreMetaData", 221, 0, "Unsupported mediastore %lld;", type);
        rc = 4;
        break;
    }
    return rc;
}
