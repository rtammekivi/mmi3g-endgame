#include "mmeint.h"
#include <errno.h>

struct gn_cdtoc_entry {
    int pad;
    int lba;
};

struct gn_cdtoc {
    unsigned short length;
    unsigned char first;
    unsigned char last;
    struct gn_cdtoc_entry entry[100];
};

struct gn_trackinfo {
    unsigned ntracks;
    char pad[1604];
};

struct gn_sync_event {
    uint64_t msid;
    uint64_t zero;
    char name[32];
};

struct gn_thread {
    char pad[0x1f5c];
    int status;
};

int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);
int audiocd_check_dts(const char *path);
int audiocd_trackinfo_get(const char *path, struct gn_trackinfo *ti, struct gn_cdtoc *toc);
int gracenote_dolookup(const char *toc, void **album);
int gracenote_extractdata(void *db, uint64_t msid, struct gn_trackinfo *ti, void *album, int dts, int status);
void gn_album_data_release_album(void **album);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);

int gracenote_updateMediastoreMetaData(struct sync_ctx *c)
{
    char toc[1024];
    struct gn_cdtoc cdtoc;
    struct gn_trackinfo ti;
    struct gn_sync_event ev;
    void *album;
    int dts;
    void *db;
    const char *mountpath;
    uint64_t type;
    uint64_t msid;
    unsigned len;
    unsigned i;
    int rc;

    db = c->db;
    mountpath = c->mountpath;
    type = c->storagetype;
    msid = c->msid;
    if (sync_thread_is_cancelled(c->thread))
        return 5;
    if (mountpath == 0 || type == 0)
        return 6;
    ev.msid = c->msid;
    ev.zero = 0;
    strncpy(ev.name, "gracenote", sizeof(ev.name) - 1);
    ev.name[sizeof(ev.name) - 1] = 0;
    ntfy_add_event(0, 2, 49, &ev, sizeof(ev));
    dts = audiocd_check_dts(mountpath);
    if (audiocd_trackinfo_get(mountpath, &ti, &cdtoc) == -1) {
        mme_log(2, "gracenote_updateMediastoreMetaData", 835, 0, "Unable to get info for %s: %s\n", mountpath, strerror(errno));
        return 2;
    }
    if (cdtoc.last - cdtoc.first > 98)
        return 6;
    memset(toc, 0, sizeof(toc));
    len = 0;
    for (i = 0; i <= ti.ntracks; i++) {
        if (sync_thread_is_cancelled(c->thread))
            return 5;
        rc = snprintf(toc + len, sizeof(toc) - 1 - len, "%ld ", 150 + cdtoc.entry[i].lba);
        if (rc <= 0) {
            MME_LOG(2, "gracenote_updateMediastoreMetaData", 868, 0, "Error building TOC string (%s): %s\n", toc, strerror(errno));
            return 6;
        }
        if ((unsigned)rc > sizeof(toc) - 1 - len)
            break;
        len += rc;
    }
    toc[len] = 0;
    MME_VLOG(2, 5, "gracenote_updateMediastoreMetaData", 886, 3, "TOC: %s", toc);
    rc = gracenote_dolookup(toc, &album);
    if (rc == 1) {
        rc = sql_lock(db, 3);
        if (rc < 0) {
            MME_LOG(2, "gracenote_updateMediastoreMetaData", 900, 0, "Gracenote: Could not lock DB: %s, (%s)", mountpath, strerror(errno));
            gn_album_data_release_album(&album);
            return 6;
        }
        rc = gracenote_extractdata(db, msid, &ti, album, dts, ((struct gn_thread *)c->thread)->status);
        if (rc >= 0) {
            rc = sql_commit(db);
            if (rc < 0)
                MME_LOG(2, "gracenote_updateMediastoreMetaData", 918, 0, "Gracenote: Could not commit DB: %s, (%s)", mountpath, strerror(errno));
        }
        if (rc < 0) {
            sql_rollback(db);
            rc = 6;
        } else
            rc = 0;
        gn_album_data_release_album(&album);
    } else if (rc == 0) {
        if (verbose > 2)
            mme_log(5, "gracenote_updateMediastoreMetaData", 931, 3, "TOC not found in Gracenote DB");
        rc = 6;
    } else if (rc < 0)
        rc = 6;
    return rc;
}
