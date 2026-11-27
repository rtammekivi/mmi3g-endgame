#include "mmeint.h"

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
char *qdb_geterrmsg(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
int qdb_gettransstate(void *hdl);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
uint64_t mmpl_lib_lookupField(void *db, int field, const char *value);
int mmpl_language_string_make(void *db, const char *col, int num, char *buf, int size);
int sync_check_count(void *db, int force);
int ntfy_add_event(uint64_t ctrlid, int type, int event, void *data, int len);

extern char option_unknown_titles_null;
extern char option_force_accurate_after_full_sync;
extern unsigned short metadata_string_max_title;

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

struct dvd_track {
    uint64_t msid;
    uint64_t storagetype;
    int title;
    int chapter;
    uint64_t duration;
    const char *folder;
    int audio_index;
    const char *language;
    int pad2c;
    uint64_t format;
    int num_channels;
    int samplerate;
    int ftype;
};

struct trk_event {
    uint64_t fid;
    uint64_t msid;
    uint64_t time;
    int id;
    int pad;
};

int mmpl_audiocd_getfolderid(void *db, uint64_t msid, uint64_t *folderid, int *filecount)
{
    struct sql_arg args[1];
    void *res;
    int rc;

    res = NULL;
    if (folderid == NULL || filecount == NULL)
        return -1;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    rc = sql_exec(db, 36, "SELECT folderid, filecount  \tFROM folders WHERE basepath='/'   AND foldername=''   AND msid=?1 LIMIT 1;", args, 1, &res);
    if (rc == -1)
        return rc;
    if (qdb_rows(res) > 0) {
        *folderid = *(uint64_t *)qdb_cell(res, 0, 0);
        *filecount = *(int *)qdb_cell(res, 0, 1);
    } else {
        rc = -1;
    }
    qdb_freeresult(res);
    return rc;
}

int mmpl_audiocd_updatefilecnt(void *db, uint64_t folderid, int count)
{
    struct sql_arg args[2];

    if (count == 0)
        return 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].value = count;
    args[0].len = 8;
    args[0].data = &args[0].value;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    return sql_exec(db, 125, "UPDATE folders \tSET filecount=filecount+?1 WHERE folderid=?2;", args, 2, NULL);
}

int mmpl_audiocd_updatetrk(void *db, uint64_t msid, int trk, struct cd_metadata md, const char *mdtitle, int duration, int size, int accurate, int dts, int *notify, uint64_t time, int id, uint64_t folderid, int *filecnt, int count)
{
    char name[4000];
    struct sql_arg args[22];
    struct trk_event ev;
    void *res;
    uint64_t format;
    uint64_t fid;
    unsigned nch;
    char *title;
    char intrans;
    int rc;

    fid = 0;
    if (mdtitle != NULL) {
        title = strdup(mdtitle);
        if (title == NULL) {
            MME_LOG(1, "mmpl_audiocd_updatetrk", 2733, 0, "Could not allocate memory limitedtitle");
            return -1;
        }
        if (strlen(title) > metadata_string_max_title)
            title[metadata_string_max_title] = 0;
    } else if (!option_unknown_titles_null) {
        title = malloc(metadata_string_max_title);
        if (title != NULL) {
            if (mmpl_language_string_make(db, "unknown_track", trk, title, metadata_string_max_title) == -1) {
                free(title);
                title = NULL;
            }
        } else
            MME_VLOG(-1, 3, "mmpl_audiocd_updatetrk", 2749, 0, "Unable to allocate space for default title.");
    } else
        title = NULL;
    if (option_force_accurate_after_full_sync)
        accurate = 1;
    if (dts) {
        nch = 6;
        format = 5;
    } else {
        nch = 2;
        format = 2;
    }
    sprintf(name, "track%d.cda", trk);
    if (count) {
        (args + 0)->idx = 1;
        (args + 0)->type = 1;
        (args + 0)->len = 8;
        (args + 0)->data = &msid;
        (args + 1)->idx = 2;
        (args + 1)->type = 1;
        (args + 1)->value = trk;
        (args + 1)->len = 8;
        (args + 1)->data = &(args + 1)->value;
        rc = sql_exec(db, 37, "SELECT fid  FROM library WHERE msid=?1   AND tracknum=?2 LIMIT 1;", args, 2, &res);
        if (rc == -1) {
            if (title)
                free(title);
            return -1;
        }
        if (qdb_rows(res) > 0)
            fid = *(uint64_t *)qdb_cell(res, 0, 0);
        qdb_freeresult(res);
    }
    intrans = qdb_gettransstate(*(void **)db) == 0;
    if (fid != 0) {
        if (title != NULL) {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].len = 8;
            args[0].data = &md.artist_id;
            args[1].idx = 2;
            args[1].type = 3;
            args[1].len = strlen(title);
            args[1].data = title;
            args[2].idx = 3;
            args[2].type = 1;
            args[2].len = 8;
            args[2].data = &md.album_id;
            args[3].idx = 4;
            args[3].type = 1;
            args[3].len = 8;
            args[3].data = &md.genre_id;
            args[4].idx = 5;
            args[4].type = 1;
            args[4].len = 8;
            args[4].data = &md.composer_id;
            args[5].idx = 6;
            args[5].type = 1;
            args[5].len = 8;
            args[5].data = &md.ensemble_id;
            args[6].idx = 7;
            args[6].type = 1;
            args[6].len = 8;
            args[6].data = &md.soloist_id;
            args[7].idx = 8;
            args[7].type = 1;
            args[7].len = 8;
            args[7].data = &md.opus_id;
            args[8].idx = 9;
            args[8].type = 1;
            args[8].value = md.year;
            args[8].len = 8;
            args[8].data = &args[8].value;
            args[9].idx = 10;
            args[9].type = 1;
            args[9].value = size;
            args[9].len = 8;
            args[9].data = &args[9].value;
            args[10].idx = 11;
            args[10].type = 1;
            args[10].value = trk;
            args[10].len = 8;
            args[10].data = &args[10].value;
            args[11].idx = 12;
            args[11].type = 1;
            args[11].value = 44100;
            args[11].len = 8;
            args[11].data = &args[11].value;
            args[12].idx = 13;
            args[12].type = 1;
            args[12].value = 1411200;
            args[12].len = 8;
            args[12].data = &args[12].value;
            args[13].idx = 14;
            args[13].type = 1;
            args[13].value = accurate;
            args[13].len = 8;
            args[13].data = &args[13].value;
            args[14].idx = 15;
            args[14].type = 1;
            args[14].len = 8;
            args[14].data = &format;
            args[15].idx = 16;
            args[15].type = 1;
            args[15].value = nch;
            args[15].len = 8;
            args[15].data = &args[15].value;
            args[16].idx = 17;
            args[16].type = 1;
            args[16].len = 8;
            args[16].data = &time;
            args[17].idx = 18;
            args[17].type = 1;
            args[17].len = 8;
            args[17].data = &folderid;
            args[18].idx = 19;
            args[18].type = 1;
            args[18].len = 8;
            args[18].data = &fid;
            rc = 0;
            if (intrans)
                rc = sql_lock(db, 3);
            if (rc != -1)
                rc = sql_exec(db, 119, "UPDATE library   SET artist_id=?1, title=?2, album_id=?3,       genre_id=?4, composer_id=?5, ensemble_id=?6, soloist_id=?7,       opus_id=?8, year=?9, size=?10, titlenum=1, tracknum=?11,       samplerate=?12, bitrate=?13, accurate=?14, format=?15, num_channels=?16,       last_sync=?17, folderid=?18 WHERE fid=?19;", args, 19, NULL);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].value = duration;
                args[0].len = 8;
                args[0].data = &args[0].value;
                args[1].idx = 2;
                args[1].type = 1;
                args[1].len = 8;
                args[1].data = &fid;
                rc = sql_exec(db, 120, "UPDATE library_extra SET duration=?1 WHERE fid=?2;", args, 2, NULL);
            }
            if (intrans) {
                if (rc != -1)
                    sql_commit(db);
                else
                    sql_rollback(db);
            }
            free(title);
        } else {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].len = 8;
            args[0].data = &md.artist_id;
            args[1].idx = 2;
            args[1].type = 1;
            args[1].len = 8;
            args[1].data = &md.album_id;
            args[2].idx = 3;
            args[2].type = 1;
            args[2].len = 8;
            args[2].data = &md.genre_id;
            args[3].idx = 4;
            args[3].type = 1;
            args[3].len = 8;
            args[3].data = &md.composer_id;
            args[4].idx = 5;
            args[4].type = 1;
            args[4].len = 8;
            args[4].data = &md.ensemble_id;
            args[5].idx = 6;
            args[5].type = 1;
            args[5].len = 8;
            args[5].data = &md.soloist_id;
            args[6].idx = 7;
            args[6].type = 1;
            args[6].len = 8;
            args[6].data = &md.opus_id;
            args[7].idx = 8;
            args[7].type = 1;
            args[7].value = md.year;
            args[7].len = 8;
            args[7].data = &args[7].value;
            args[8].idx = 9;
            args[8].type = 1;
            args[8].value = size;
            args[8].len = 8;
            args[8].data = &args[8].value;
            args[9].idx = 10;
            args[9].type = 1;
            args[9].value = trk;
            args[9].len = 8;
            args[9].data = &args[9].value;
            args[10].idx = 11;
            args[10].type = 1;
            args[10].value = 44100;
            args[10].len = 8;
            args[10].data = &args[10].value;
            args[11].idx = 12;
            args[11].type = 1;
            args[11].value = 1411200;
            args[11].len = 8;
            args[11].data = &args[11].value;
            args[12].idx = 13;
            args[12].type = 1;
            args[12].value = accurate;
            args[12].len = 8;
            args[12].data = &args[12].value;
            args[13].idx = 14;
            args[13].type = 1;
            args[13].len = 8;
            args[13].data = &format;
            args[14].idx = 15;
            args[14].type = 1;
            args[14].value = nch;
            args[14].len = 8;
            args[14].data = &args[14].value;
            args[15].idx = 16;
            args[15].type = 1;
            args[15].len = 8;
            args[15].data = &time;
            args[16].idx = 17;
            args[16].type = 1;
            args[16].len = 8;
            args[16].data = &folderid;
            args[17].idx = 18;
            args[17].type = 1;
            args[17].len = 8;
            args[17].data = &fid;
            rc = 0;
            if (intrans)
                rc = sql_lock(db, 3);
            if (rc != -1)
                rc = sql_exec(db, 121, "UPDATE library   SET artist_id=?1, album_id=?2,       genre_id=?3, composer_id=?4, ensemble_id=?5, soloist_id=?6,        opus_id=?7, year=?8, size=?9, titlenum=1, tracknum=?10,       samplerate=?11, bitrate=?12, accurate=?13, format=?14, num_channels=?15,       last_sync=?16, folderid=?17 WHERE fid=?18;", args, 18, NULL);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].value = duration;
                args[0].len = 8;
                args[0].data = &args[0].value;
                args[1].idx = 2;
                args[1].type = 1;
                args[1].len = 8;
                args[1].data = &fid;
                rc = sql_exec(db, 122, "UPDATE library_extra SET duration=?1 WHERE fid=?2;", args, 2, NULL);
            }
            if (intrans) {
                if (rc != -1)
                    sql_commit(db);
                else
                    sql_rollback(db);
            }
        }
        if (rc == -1) {
            MME_LOG(2, "mmpl_audiocd_updatetrk", 2904, 0, "Error updating CD track (fid %llu) in database:", fid);
            return -1;
        }
    } else {
        if (title != NULL) {
            rc = 0;
            if (intrans)
                rc = sql_lock(db, 3);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &msid;
                args[1].idx = 2;
                args[1].type = 3;
                args[1].len = strlen(name);
                args[1].data = name;
                args[2].idx = 3;
                args[2].type = 1;
                args[2].value = 1;
                args[2].len = 8;
                args[2].data = &args[2].value;
                args[3].idx = 4;
                args[3].type = 1;
                args[3].len = 8;
                args[3].data = &md.artist_id;
                args[4].idx = 5;
                args[4].type = 3;
                args[4].len = strlen(title);
                args[4].data = title;
                args[5].idx = 6;
                args[5].type = 1;
                args[5].len = 8;
                args[5].data = &md.album_id;
                args[6].idx = 7;
                args[6].type = 1;
                args[6].len = 8;
                args[6].data = &md.genre_id;
                args[7].idx = 8;
                args[7].type = 1;
                args[7].len = 8;
                args[7].data = &md.composer_id;
                args[8].idx = 9;
                args[8].type = 1;
                args[8].len = 8;
                args[8].data = &md.ensemble_id;
                args[9].idx = 10;
                args[9].type = 1;
                args[9].len = 8;
                args[9].data = &md.soloist_id;
                args[10].idx = 11;
                args[10].type = 1;
                args[10].len = 8;
                args[10].data = &md.opus_id;
                args[11].idx = 12;
                args[11].type = 1;
                args[11].value = md.year;
                args[11].len = 8;
                args[11].data = &args[11].value;
                args[12].idx = 13;
                args[12].type = 1;
                args[12].value = size;
                args[12].len = 8;
                args[12].data = &args[12].value;
                args[13].idx = 14;
                args[13].type = 1;
                args[13].value = 1;
                args[13].len = 8;
                args[13].data = &args[13].value;
                args[14].idx = 15;
                args[14].type = 1;
                args[14].value = trk;
                args[14].len = 8;
                args[14].data = &args[14].value;
                args[15].idx = 16;
                args[15].type = 1;
                args[15].value = 44100;
                args[15].len = 8;
                args[15].data = &args[15].value;
                args[16].idx = 17;
                args[16].type = 1;
                args[16].value = 1411200;
                args[16].len = 8;
                args[16].data = &args[16].value;
                args[17].idx = 18;
                args[17].type = 1;
                args[17].len = 8;
                args[17].data = &format;
                args[18].idx = 19;
                args[18].type = 1;
                args[18].value = nch;
                args[18].len = 8;
                args[18].data = &args[18].value;
                args[19].idx = 20;
                args[19].type = 1;
                args[19].value = accurate;
                args[19].len = 8;
                args[19].data = &args[19].value;
                args[20].idx = 21;
                args[20].type = 1;
                args[20].len = 8;
                args[20].data = &folderid;
                args[21].idx = 22;
                args[21].type = 1;
                args[21].len = 8;
                args[21].data = &time;
                rc = sql_exec(db, 123, "INSERT   INTO library(        msid, filename, ftype, artist_id, title, album_id, genre_id,          composer_id, ensemble_id, soloist_id, opus_id,         year, size, titlenum, tracknum, samplerate, bitrate, format,        num_channels, accurate, folderid, last_sync) VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11,        ?12, ?13, ?14, ?15, ?16, ?17, ?18, ?19, ?20, ?21, ?22);", args, 22, NULL);
            }
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].value = duration;
                args[0].len = 8;
                args[0].data = &args[0].value;
                rc = sql_exec(db, 124, "UPDATE library_extra SET duration=?1 WHERE fid=last_insert_rowid();", args, 1, NULL);
            }
            if (intrans) {
                if (rc != -1)
                    sql_commit(db);
                else
                    sql_rollback(db);
            }
            free(title);
        } else {
            rc = 0;
            if (intrans)
                rc = sql_lock(db, 3);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &msid;
                args[1].idx = 2;
                args[1].type = 3;
                args[1].len = strlen(name);
                args[1].data = name;
                args[2].idx = 3;
                args[2].type = 1;
                args[2].value = 1;
                args[2].len = 8;
                args[2].data = &args[2].value;
                args[3].idx = 4;
                args[3].type = 1;
                args[3].len = 8;
                args[3].data = &md.artist_id;
                args[4].idx = 5;
                args[4].type = 1;
                args[4].len = 8;
                args[4].data = &md.album_id;
                args[5].idx = 6;
                args[5].type = 1;
                args[5].len = 8;
                args[5].data = &md.genre_id;
                args[6].idx = 7;
                args[6].type = 1;
                args[6].len = 8;
                args[6].data = &md.composer_id;
                args[7].idx = 8;
                args[7].type = 1;
                args[7].len = 8;
                args[7].data = &md.ensemble_id;
                args[8].idx = 9;
                args[8].type = 1;
                args[8].len = 8;
                args[8].data = &md.soloist_id;
                args[9].idx = 10;
                args[9].type = 1;
                args[9].len = 8;
                args[9].data = &md.opus_id;
                args[10].idx = 11;
                args[10].type = 1;
                args[10].value = md.year;
                args[10].len = 8;
                args[10].data = &args[10].value;
                args[11].idx = 12;
                args[11].type = 1;
                args[11].value = size;
                args[11].len = 8;
                args[11].data = &args[11].value;
                args[12].idx = 13;
                args[12].type = 1;
                args[12].value = 1;
                args[12].len = 8;
                args[12].data = &args[12].value;
                args[13].idx = 14;
                args[13].type = 1;
                args[13].value = trk;
                args[13].len = 8;
                args[13].data = &args[13].value;
                args[14].idx = 15;
                args[14].type = 1;
                args[14].value = 44100;
                args[14].len = 8;
                args[14].data = &args[14].value;
                args[15].idx = 16;
                args[15].type = 1;
                args[15].value = 1411200;
                args[15].len = 8;
                args[15].data = &args[15].value;
                args[16].idx = 17;
                args[16].type = 1;
                args[16].len = 8;
                args[16].data = &format;
                args[17].idx = 18;
                args[17].type = 1;
                args[17].value = nch;
                args[17].len = 8;
                args[17].data = &args[17].value;
                args[18].idx = 19;
                args[18].type = 1;
                args[18].value = accurate;
                args[18].len = 8;
                args[18].data = &args[18].value;
                args[19].idx = 20;
                args[19].type = 1;
                args[19].len = 8;
                args[19].data = &folderid;
                args[20].idx = 21;
                args[20].type = 1;
                args[20].len = 8;
                args[20].data = &time;
                rc = sql_exec(db, 126, "INSERT   INTO library(        msid, filename, ftype, artist_id, album_id, genre_id,          composer_id, ensemble_id, soloist_id, opus_id,         year, size, titlenum, tracknum, samplerate, bitrate, format,        num_channels, accurate, folderid, last_sync) VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10,        ?11, ?12, ?13, ?14, ?15, ?16, ?17, ?18, ?19, ?20, ?21);", args, 21, NULL);
                if (rc != -1) {
                    args[0].idx = 1;
                    args[0].type = 1;
                    args[0].value = duration;
                    args[0].len = 8;
                    args[0].data = &args[0].value;
                    rc = sql_exec(db, 124, "UPDATE library_extra SET duration=?1 WHERE fid=last_insert_rowid();", args, 1, NULL);
                }
                if (intrans) {
                    if (rc != -1)
                        sql_commit(db);
                    else
                        sql_rollback(db);
                }
            }
        }
        if (rc == -1) {
            MME_LOG(2, "mmpl_audiocd_updatetrk", 3017, 0, "Error inserting CD track into database:");
            return -1;
        }
        (*filecnt)++;
        if (*notify) {
            fid = qdb_last_insert_rowid(*(void **)db, NULL);
            if (fid == 0)
                MME_LOG(2, "mmpl_audiocd_updatetrk", 3027, 0, "Error getting file ID of last inserted CD track: %s (%d).", strerror(errno), errno);
        }
    }
    if (*notify && fid != 0) {
        *notify = 0;
        ev.fid = fid;
        ev.msid = msid;
        ev.time = time;
        ev.id = id;
        ntfy_add_event(0, 2, 19, &ev, sizeof ev);
    }
    return 0;
}

#define QDB_LOG(fn, line, hdl, fmt, args...) do { char *_e = qdb_geterrmsg(hdl); mme_log(171, fn, line, 0, fmt, args, _e ? _e : (const char *)0x08209fc8); } while (0)

uint64_t mmpl_table_count_get(void **db, const char *table, const char *column, uint64_t id);

int mmpl_slots_getmountpath_byslotid(void *db, uint64_t slotid, char *path, int size)
{
    struct sql_arg args[1];
    void *res;
    int rc;

    rc = -1;
    res = NULL;
    if (db != NULL && path != NULL && size > 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &slotid;
        rc = sql_exec(db, 86, "SELECT path FROM slots WHERE slotid=?1;", args, 1, &res);
        if (rc != -1) {
            if (qdb_rows(res) <= 0) {
                qdb_freeresult(res);
                rc = -1;
            } else {
                memset(path, 0, size);
                strncpy(path, qdb_cell(res, 0, 0), size);
                qdb_freeresult(res);
                rc = 1;
            }
        }
    }
    return rc;
}

uint64_t mmpl_table_count_get(void **db, const char *table, const char *column, uint64_t id)
{
    void *res;
    uint64_t count;

    if (qdb_statement(*db, "SELECT count() FROM %s WHERE %s=%llu;", table, column, id) == -1) {
        QDB_LOG("mmpl_table_count_get", 3090, *db, "Unable to get count of %s rows in %s %llu: (qdb error: %s)", table, column, id);
        return -1;
    }
    res = qdb_getresult(*db);
    if (res == NULL) {
        QDB_LOG("mmpl_table_count_get", 3096, *db, "Unable to get count of %s rows in %s %llu: (qdb error: %s)", table, column, id);
        return -1;
    }
    count = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return count;
}

uint64_t mmpl_playlists_num_get(void **db, uint64_t id, char bymsid)
{
    return mmpl_table_count_get(db, (const char *)0x08209ec4, bymsid ? "msid" : "folderid", id);
}

uint64_t mmpl_folders_num_get(void **db, uint64_t id, char bymsid)
{
    return mmpl_table_count_get(db, "folders", bymsid ? "msid" : "parentid", id);
}

uint64_t mmpl_files_num_get(void **db, uint64_t id, char bymsid)
{
    struct sql_arg args[2];
    void *res;
    uint64_t count;

    if (!bymsid)
        return mmpl_table_count_get(db, "library", "folderid", id);
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &id;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = 5;
    args[1].len = 8;
    args[1].data = &args[1].value;
    if (sql_exec(db, 87, "SELECT count()  FROM library WHERE msid=?1   AND ftype!=?2;", args, 2, &res) == -1) {
        mme_log(2, "mmpl_files_num_get", 3138, 0, "Unable to get count of entres in library on media store %llu:", id);
        return -1;
    }
    count = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    return count;
}

int mmpl_dvd_updatetrk(void *db, struct dvd_track *ti, int *notify, int id, uint64_t time)
{
    char name[4000];
    char folder[4000];
    struct sql_arg args[13];
    struct trk_event ev;
    void *res;
    uint64_t folderid;
    uint64_t langid;
    uint64_t fid;
    char *title;
    int rc;

    fid = 0;
    folderid = 0;
    if (ti->storagetype != 6 && ti->storagetype != 3) {
        MME_LOG(2, "mmpl_dvd_updatetrk", 3172, 0, "Unexpected storage_type %lld;", ti->storagetype);
        return -1;
    }
    if (ti->storagetype == 6)
        sprintf(name, "Title%dChapter%d.dvdv", ti->title, ti->chapter);
    else
        sprintf(name, "Group%dTrack%d.dvda", ti->title, ti->chapter);
    snprintf(folder, sizeof folder, "/%s/", ti->folder);
    (args + 0)->idx = 1;
    (args + 0)->type = 1;
    (args + 0)->len = 8;
    (args + 0)->data = &ti->msid;
    (args + 1)->idx = 2;
    (args + 1)->type = 3;
    (args + 1)->len = strlen(ti->folder);
    (args + 1)->data = (void *)ti->folder;
    (args + 2)->idx = 3;
    (args + 2)->type = 3;
    (args + 2)->len = strlen(folder);
    (args + 2)->data = folder;
    rc = sql_exec(db, 38, "SELECT folderid  FROM folders WHERE basepath=?3   AND foldername=?2   AND msid=?1;", args, 3, &res);
    if (rc == -1)
        return -1;
    if (qdb_rows(res) > 0)
        folderid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    (args + 1)->idx = 2;
    (args + 1)->type = 1;
    (args + 1)->value = ti->title;
    (args + 1)->len = 8;
    (args + 1)->data = &(args + 1)->value;
    (args + 2)->idx = 3;
    (args + 2)->type = 1;
    (args + 2)->value = ti->chapter;
    (args + 2)->len = 8;
    (args + 2)->data = &(args + 2)->value;
    (args + 3)->idx = 4;
    (args + 3)->type = 1;
    (args + 3)->value = ti->audio_index;
    (args + 3)->len = 8;
    (args + 3)->data = &(args + 3)->value;
    (args + 4)->idx = 5;
    (args + 4)->type = 3;
    (args + 4)->len = strlen(name);
    (args + 4)->data = name;
    rc = sql_exec(db, 39, "SELECT fid  FROM library WHERE msid=?1   AND filename=?5   AND titlenum=?2   AND tracknum=?3   AND audio_index=?4;", args, 5, &res);
    if (rc == -1)
        return -1;
    if (qdb_rows(res) > 0)
        fid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    langid = mmpl_lib_lookupField(db, 5, ti->language);
    if (fid != 0) {
        rc = sql_lock(db, 3);
        if (rc != -1) {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].value = ti->title;
            args[0].len = 8;
            args[0].data = &args[0].value;
            args[1].idx = 2;
            args[1].type = 1;
            args[1].value = ti->chapter;
            args[1].len = 8;
            args[1].data = &args[1].value;
            args[2].idx = 3;
            args[2].type = 1;
            args[2].len = 8;
            args[2].data = &folderid;
            args[3].idx = 4;
            args[3].type = 1;
            args[3].value = ti->audio_index;
            args[3].len = 8;
            args[3].data = &args[3].value;
            args[4].idx = 5;
            args[4].type = 1;
            args[4].len = 8;
            args[4].data = &ti->format;
            args[5].idx = 6;
            args[5].type = 1;
            args[5].len = 4;
            args[5].data = &ti->num_channels;
            args[6].idx = 7;
            args[6].type = 1;
            args[6].len = 8;
            args[6].data = &langid;
            args[7].idx = 8;
            args[7].type = 1;
            args[7].value = ti->samplerate;
            args[7].len = 8;
            args[7].data = &args[7].value;
            args[8].idx = 9;
            args[8].type = 1;
            args[8].len = 8;
            args[8].data = &time;
            args[9].idx = 10;
            args[9].type = 1;
            args[9].len = 8;
            args[9].data = &fid;
            rc = sql_exec(db, 88, "UPDATE library SET accurate=1,     titlenum=?1,     tracknum=?2,     folderid=?3,     audio_index=?4,     format=?5,     num_channels=?6,     language_id=?7,     samplerate=?8,     last_sync=?9 WHERE fid=?10;", args, 10, NULL);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &ti->duration;
                args[1].idx = 2;
                args[1].type = 1;
                args[1].len = 8;
                args[1].data = &fid;
                rc = sql_exec(db, 89, "UPDATE library_extra SET duration=?1 WHERE fid=?2", args, 2, NULL);
            }
            if (rc == -1) {
                sql_rollback(db);
                return -1;
            }
            sql_commit(db);
        }
        if (*notify) {
            *notify = 0;
            ev.fid = fid;
            ev.msid = ti->msid;
            ev.time = time;
            ev.id = id;
            ntfy_add_event(0, 2, 19, &ev, sizeof ev);
        }
    } else {
        title = NULL;
        if (!option_unknown_titles_null) {
            title = malloc(metadata_string_max_title);
            if (title != NULL) {
                switch (ti->storagetype) {
                case 6:
                    rc = mmpl_language_string_make(db, "unknown_title", ti->title, title, metadata_string_max_title);
                    if (rc != -1)
                        rc = mmpl_language_string_make(db, "unknown_chapter", ti->chapter, title + rc, metadata_string_max_title - rc);
                    break;
                case 3:
                    rc = mmpl_language_string_make(db, "unknown_group", ti->title, title, metadata_string_max_title);
                    if (rc != -1)
                        rc = mmpl_language_string_make(db, "unknown_track", ti->chapter, title + rc, metadata_string_max_title - rc);
                    break;
                case 4:
                case 5:
                    rc = mmpl_language_string_make(db, "unknown_title", ti->chapter, title, metadata_string_max_title);
                    break;
                default:
                    MME_LOG(2, "mmpl_dvd_updatetrk", 3329, 0, "Unknown storage type %llu.", ti->storagetype);
                    rc = -1;
                }
                if (rc == -1) {
                    free(title);
                    title = NULL;
                }
            } else
                MME_VLOG(-1, 3, "mmpl_dvd_updatetrk", 3338, 0, "Unable to allocate space for default title.");
        }
        if (title) {
            rc = sql_lock(db, 3);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &ti->msid;
                args[1].idx = 2;
                args[1].type = 3;
                args[1].len = strlen(name);
                args[1].data = name;
                args[2].idx = 3;
                args[2].type = 1;
                args[2].value = ti->ftype;
                args[2].len = 8;
                args[2].data = &args[2].value;
                args[3].idx = 4;
                args[3].type = 3;
                args[3].len = strlen(title);
                args[3].data = title;
                args[4].idx = 5;
                args[4].type = 1;
                args[4].value = ti->title;
                args[4].len = 8;
                args[4].data = &args[4].value;
                args[5].idx = 6;
                args[5].type = 1;
                args[5].value = ti->chapter;
                args[5].len = 8;
                args[5].data = &args[5].value;
                args[6].idx = 7;
                args[6].type = 1;
                args[6].len = 8;
                args[6].data = &folderid;
                args[7].idx = 8;
                args[7].type = 1;
                args[7].value = ti->audio_index;
                args[7].len = 8;
                args[7].data = &args[7].value;
                args[8].idx = 9;
                args[8].type = 1;
                args[8].len = 8;
                args[8].data = &ti->format;
                args[9].idx = 10;
                args[9].type = 1;
                args[9].value = ti->num_channels;
                args[9].len = 8;
                args[9].data = &args[9].value;
                args[10].idx = 11;
                args[10].type = 1;
                args[10].len = 8;
                args[10].data = &langid;
                args[11].idx = 12;
                args[11].type = 1;
                args[11].value = ti->samplerate;
                args[11].len = 8;
                args[11].data = &args[11].value;
                args[12].idx = 13;
                args[12].type = 1;
                args[12].len = 8;
                args[12].data = &time;
                rc = sql_exec(db, 90, "INSERT    INTO library(msid, filename, ftype, title,         titlenum, tracknum, folderid, audio_index, format,         num_channels, language_id, samplerate, accurate, last_sync)  VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9,         ?10, ?11, ?12, 1, ?13);", args, 13, NULL);
            }
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &ti->duration;
                rc = sql_exec(db, 92, "UPDATE library_extra SET duration=?1 WHERE fid=last_insert_rowid();", args, 1, NULL);
            }
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &folderid;
                rc = sql_exec(db, 93, "UPDATE folders SET filecount=filecount+1 WHERE folderid=?1;", args, 1, NULL);
            }
            if (rc != -1)
                sql_commit(db);
            else
                sql_rollback(db);
            free(title);
        } else {
            rc = sql_lock(db, 3);
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &ti->msid;
                args[1].idx = 2;
                args[1].type = 3;
                args[1].len = strlen(name);
                args[1].data = name;
                args[2].idx = 3;
                args[2].type = 1;
                args[2].value = ti->ftype;
                args[2].len = 8;
                args[2].data = &args[2].value;
                args[3].idx = 4;
                args[3].type = 1;
                args[3].value = ti->title;
                args[3].len = 8;
                args[3].data = &args[3].value;
                args[4].idx = 5;
                args[4].type = 1;
                args[4].value = ti->chapter;
                args[4].len = 8;
                args[4].data = &args[4].value;
                args[5].idx = 6;
                args[5].type = 1;
                args[5].len = 8;
                args[5].data = &folderid;
                args[6].idx = 7;
                args[6].type = 1;
                args[6].value = ti->audio_index;
                args[6].len = 8;
                args[6].data = &args[6].value;
                args[7].idx = 8;
                args[7].type = 1;
                args[7].len = 8;
                args[7].data = &ti->format;
                args[8].idx = 9;
                args[8].type = 1;
                args[8].value = ti->num_channels;
                args[8].len = 8;
                args[8].data = &args[8].value;
                args[9].idx = 10;
                args[9].type = 1;
                args[9].len = 8;
                args[9].data = &langid;
                args[10].idx = 11;
                args[10].type = 1;
                args[10].value = ti->samplerate;
                args[10].len = 8;
                args[10].data = &args[10].value;
                args[11].idx = 12;
                args[11].type = 1;
                args[11].len = 8;
                args[11].data = &time;
                rc = sql_exec(db, 91, "INSERT    INTO library(msid, filename, ftype,         titlenum, tracknum, folderid, audio_index, format,         num_channels, language_id, samplerate, accurate, last_sync)  VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8,         ?9, ?10, ?11, 1, ?12);", args, 12, NULL);
            }
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &ti->duration;
                rc = sql_exec(db, 92, "UPDATE library_extra SET duration=?1 WHERE fid=last_insert_rowid();", args, 1, NULL);
            }
            if (rc != -1) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &folderid;
            }
            rc = sql_exec(db, 93, "UPDATE folders SET filecount=filecount+1 WHERE folderid=?1;", args, 1, NULL);
        }
        if (rc != -1)
            sql_commit(db);
        else
            sql_rollback(db);
    }
    if (rc == -1)
        return -1;
    rc = sync_check_count(db, 1);
    if (rc == -1)
        return -1;
    if (*notify) {
        *notify = 0;
        fid = qdb_last_insert_rowid(*(void **)db, NULL);
        if (fid == 0) {
            MME_LOG(2, "mmpl_dvd_updatetrk", 3444, 0, "Error getting file ID of last inserted CD track: %s (%d).", strerror(errno), errno);
        } else {
            ev.fid = fid;
            ev.msid = ti->msid;
            ev.time = time;
            ev.id = id;
            ntfy_add_event(0, 2, 19, &ev, sizeof ev);
        }
    }
    return 1;
}
