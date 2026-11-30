#include "mmeint.h"

struct dvdv_stream {
    int f0;
    int f4;
    char lang[8];
    int f10[2];
    unsigned char f18;
    char pad[7];
};

struct dvdv_ts {
    int f0;
    int f4;
    int f8;
    int count;
    char *dir;
    struct dvdv_stream streams[8];
};

struct dvdv_info {
    uint64_t msid;
    uint64_t type;
    int titleset;
    int ntracks;
    int tracks[100];
    uint64_t durations[98];
    int pad;
    struct dvdv_ts ts;
};

struct dvdv_event {
    uint64_t fid;
    uint64_t msid;
    uint64_t last_sync;
    int f18;
    int pad;
};

extern char option_unknown_titles_null;
extern unsigned short metadata_string_max_title;

uint64_t mmpl_lib_lookupField(void **db, int field, const char *value);
int mmpl_language_string_make(void **db, const char *key, int num, char *buf, int size);
int sql_lock(void **db, int mode);
int sql_commit(void **db);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int ntfy_add_event(uint64_t ntfy, int c, int type, void *data, int size);

static __inline__ void sql_arg_int(struct sql_arg *a, int idx, int64_t v)
{
    a->idx = idx;
    a->type = 1;
    a->value = v;
    a->len = 8;
    a->data = &a->value;
}

static __inline__ void sql_arg_ptr(struct sql_arg *a, int idx, void *p)
{
    a->idx = idx;
    a->type = 1;
    a->len = 8;
    a->data = p;
}

static __inline__ void sql_arg_str(struct sql_arg *a, int idx, char *s)
{
    a->idx = idx;
    a->type = 3;
    a->len = strlen(s);
    a->data = s;
}

static __inline__ void sql_arg_null(struct sql_arg *a, int idx)
{
    a->idx = idx;
    a->type = 6;
    a->len = 0;
    a->data = NULL;
}

int dvdifo_update_dvdv_title(void **db, struct dvdv_info *info, uint64_t last_sync, int *first, int f18)
{
    char name[4000];
    char path[4000];
    uint64_t fields[8];
    struct sql_arg args[14];
    struct dvdv_event ev;
    void *res;
    uint64_t folderid;
    uint64_t fid;
    char *title;
    unsigned ftype;
    int err;
    int n;
    char *e;
    int accurate;
    int t;
    int j;
    int rc;

    fid = 0;
    folderid = 0;
    accurate = 0;
    rc = 0;
    snprintf(path, sizeof(path), "/%s/", info->ts.dir);
    sql_arg_ptr(&args[0], 1, &info->msid);
    sql_arg_str(&args[1], 2, info->ts.dir);
    sql_arg_str(&args[2], 3, path);
    if ((err = sql_exec(db, 0x130, "SELECT folderid  FROM folders WHERE basepath=?3   AND foldername=?2   AND msid=?1 LIMIT 1;", args, 3, &res)) == -1)
        return err;
    if (qdb_rows(res) > 0)
        folderid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    for (j = 0; j < info->ts.count; j++)
        fields[j] = mmpl_lib_lookupField(db, 5, info->ts.streams[j].lang);
    if (sql_lock(db, 3) == -1) {
        e = qdb_geterrmsg(*db);
        mme_log(171, "dvdifo_update_dvdv_title", 128, 0, "Error getting exclusive lock (qdb error: %s)", e ? e : "null");
        return -1;
    }
    sql_arg_int(&args[2], 3, info->titleset);
    sql_arg_ptr(&args[3], 4, &folderid);
    sql_arg_ptr(&args[4], 5, &last_sync);
    for (t = 0; t < info->ntracks && rc == 0; t++) {
        if (info->type == 6) {
            sprintf(name, "Title%dChapter%d.dvdv", info->titleset, info->tracks[t]);
            ftype = 2;
        } else {
            sprintf(name, "Group%dTrack%d.dvda", info->titleset, info->tracks[t]);
            ftype = 1;
        }
        sql_arg_str(&args[1], 2, name);
        sql_arg_int(&args[5], 6, ftype);
        sql_arg_int(&args[6], 7, info->tracks[t]);
        sql_arg_ptr(&args[7], 8, &info->durations[t]);
        for (j = 0; j < info->ts.count; j++) {
            fid = 0;
            sql_arg_int(&args[8], 9, info->ts.streams[j].f18);
            if ((err = sql_exec(db, 0x131, "SELECT fid, accurate  FROM library WHERE msid=?1   AND filename=?2   AND titlenum=?3   AND tracknum=?7   AND audio_index=?9 LIMIT 1;", args, 9, &res)) == -1) {
                rc = err;
                break;
            }
            if (qdb_rows(res) > 0) {
                fid = *(uint64_t *)qdb_cell(res, 0, 0);
                accurate = *(int *)qdb_cell(res, 0, 1);
            }
            qdb_freeresult(res);
            sql_arg_ptr(&args[9], 10, info->ts.streams[j].f10);
            sql_arg_int(&args[10], 11, info->ts.streams[j].f4);
            sql_arg_int(&args[11], 12, info->ts.streams[j].f0);
            sql_arg_ptr(&args[12], 13, &fields[j]);
            if (fid != 0) {
                if (accurate == 0) {
                    sql_arg_ptr(&args[13], 14, &fid);
                    err = sql_exec(db, 0x132, "UPDATE library SET accurate=1,     titlenum=?3,     tracknum=?7,     folderid=?4,     audio_index=?9,     format=?10,     num_channels=?11,     language_id=?13,     samplerate=?12,     last_sync=?5 WHERE fid=?14;", args, 14, NULL);
                    if (err == 0)
                        err = sql_exec(db, 0x133, "UPDATE library_extra   SET duration=?8 WHERE fid=?14;", args, 14, NULL);
                    if (err == -1) {
                        rc = err;
                        break;
                    }
                    if (*first) {
                        *first = 0;
                        ev.fid = fid;
                        ev.msid = info->msid;
                        ev.last_sync = last_sync;
                        ev.f18 = f18;
                        ntfy_add_event(0, 2, 19, &ev, sizeof(ev));
                    }
                }
            } else {
                title = NULL;
                if (!option_unknown_titles_null) {
                    if ((title = malloc(metadata_string_max_title)) != NULL) {
                        n = mmpl_language_string_make(db, "unknown_title", info->titleset, title, metadata_string_max_title);
                        if (n != -1)
                            n = mmpl_language_string_make(db, "unknown_chapter", info->tracks[t], title + n, metadata_string_max_title - n);
                        if (n == -1) {
                            free(title);
                            title = NULL;
                        }
                    } else
                        MME_VLOG(-1, 3, "dvdifo_update_dvdv_title", 267, 0, "Unable to allocate space for default title.");
                }
                if (title) {
                    sql_arg_str(&args[13], 14, title);
                } else {
                    sql_arg_null(&args[13], 14);
                }
                err = sql_exec(db, 0x134, "INSERT INTO library(  msid, filename, ftype, title,  titlenum, tracknum, folderid, audio_index,  format, num_channels, language_id,  samplerate, accurate, last_sync) VALUES( ?1, ?2, ?6, ?14,  ?3, ?7, ?4, ?9,  ?10, ?11, ?13,  ?12, 1, ?5);", args, 14, NULL);
                if (err == 0)
                    err = sql_exec(db, 0x135, "UPDATE library_extra   SET duration=?8 WHERE fid=last_insert_rowid();", args, 8, NULL);
                if (err == 0)
                    err = sql_exec(db, 0x136, "UPDATE folders   SET filecount=filecount+1 WHERE folderid=?4;", args, 4, NULL);
                free(title);
                if (err == -1) {
                    rc = err;
                    break;
                }
                if (*first) {
                    *first = 0;
                    fid = qdb_last_insert_rowid(*db, NULL);
                    if (fid == 0) {
                        MME_LOG(2, "dvdifo_update_dvdv_title", 316, 0, "Error getting file ID of last inserted CD track: %s (%d).", strerror(errno), errno);
                    } else {
                        ev.fid = fid;
                        ev.msid = info->msid;
                        ev.last_sync = last_sync;
                        ev.f18 = f18;
                        ntfy_add_event(0, 2, 19, &ev, sizeof(ev));
                    }
                }
            }
        }
    }
    if (sql_commit(db) == -1) {
        e = qdb_geterrmsg(*db);
        mme_log(171, "dvdifo_update_dvdv_title", 334, 0, "Error getting exclusive lock (qdb error: %s)", e ? e : "null");
        return -1;
    }
    return 0;
}
