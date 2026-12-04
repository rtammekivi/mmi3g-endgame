#include "mmeint.h"

struct dvdifo_level {
    uint64_t key __attribute__((packed, aligned(4)));
    uint64_t value __attribute__((packed, aligned(4)));
};

uint64_t dvdifo_parental_level(uint64_t i)
{
    struct dvdifo_level tab[9] = {
        { 0, 0 }, { 1, 1 }, { 2, 2 }, { 3, 2 }, { 4, 3 },
        { 5, 4 }, { 6, 4 }, { 7, 5 }, { 8, 6 },
    };

    if (i <= 8)
        return tab[i].value;
    return 0;
}

struct dvdv_stream {
    int rate;
    int channels;
    char lang[8];
    uint64_t format __attribute__((packed, aligned(4)));
    unsigned char index;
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

#define sql_arg_int(a, i, v) { (a)->idx = (i); (a)->type = 1; (a)->value = (v); (a)->len = 8; (a)->data = &(a)->value; }
#define sql_arg_ptr(a, i, p) { (a)->idx = (i); (a)->type = 1; (a)->len = 8; (a)->data = (p); }
#define sql_arg_str(a, i, s) { (a)->idx = (i); (a)->type = 3; (a)->len = strlen(s); (a)->data = (s); }
#define sql_arg_null(a, i) { (a)->idx = (i); (a)->type = 6; (a)->len = 0; (a)->data = NULL; }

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
        char *e = qdb_geterrmsg(*db);
        MME_LOG(171, "dvdifo_update_dvdv_title", 128, 0, "Error getting exclusive lock (qdb error: %s)", e ? e : "null");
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
            sql_arg_int(&args[8], 9, info->ts.streams[j].index);
            if ((err = sql_exec(db, 0x131, "SELECT fid, accurate  FROM library WHERE msid=?1   AND filename=?2   AND titlenum=?3   AND tracknum=?7   AND audio_index=?9 LIMIT 1;", args, 9, &res)) == -1) {
                rc = err;
                break;
            }
            if (qdb_rows(res) > 0) {
                fid = *(uint64_t *)qdb_cell(res, 0, 0);
                accurate = *(int *)qdb_cell(res, 0, 1);
            }
            qdb_freeresult(res);
            sql_arg_ptr(&args[9], 10, &info->ts.streams[j].format);
            sql_arg_int(&args[10], 11, info->ts.streams[j].channels);
            sql_arg_int(&args[11], 12, info->ts.streams[j].rate);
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
                        err = mmpl_language_string_make(db, "unknown_title", info->titleset, title, metadata_string_max_title);
                        if (err != -1)
                            err = mmpl_language_string_make(db, "unknown_chapter", info->tracks[t], title + err, metadata_string_max_title - err);
                        if (err == -1) {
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
                if (err == 0) {
                    err = sql_exec(db, 0x135, "UPDATE library_extra   SET duration=?8 WHERE fid=last_insert_rowid();", args, 8, NULL);
                    if (err == 0)
                        err = sql_exec(db, 0x136, "UPDATE folders   SET filecount=filecount+1 WHERE folderid=?4;", args, 4, NULL);
                }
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
        char *e = qdb_geterrmsg(*db);
        MME_LOG(171, "dvdifo_update_dvdv_title", 334, 0, "Error getting exclusive lock (qdb error: %s)", e ? e : "null");
        return -1;
    }
    return 0;
}


int conf_get_bool_from_attr(const char *path, const char *attr, char *out, char def);

extern char dvdifo_dvdvideo_devicefid __asm__("d_08228076");
extern char dvdifo_dvdaudio_devicefid __asm__("d_08228077");
extern char dvdifo_dvdvideo_enabled __asm__("d_08228078");
extern char dvdifo_dvdaudio_enabled __asm__("d_08228079");
extern char dvdifo_skipdurationzero __asm__("d_0822807a");


int dvdifo_getRating(void *db, void *ops, int type)
{
    int rating = 0;

    if (type == 3 && dvdifo_dvdaudio_enabled)
        rating = 51;
    else if (type == 6 && dvdifo_dvdvideo_enabled)
        rating = 50;
    return rating;
}
int dvdifo_init(void)
{
    void *e;

    if (verbose > 1)
        MME_LOG(5, "dvdifo_init", 360, 2, "Initializing MDS 'dvdifo'.");
    if ((e = conf_get_element("Database/Synchronization/MDS/dvdifo")) != NULL) {
        if (conf_get_bool_from_element_attr(e, "dvdaudio/devicefid", "create", &dvdifo_dvdaudio_devicefid, 1) == -1) {
            if (verbose > 0)
                MME_LOG(3, "dvdifo_init", 368, 1, "Unable to get DVD-A device/navigator file ID insertion setting.");
            return -1;
        }
        if (!dvdifo_dvdaudio_devicefid && verbose > 0)
            MME_LOG(5, "dvdifo_init", 372, 1, "DVD-A device/navigator file ID insertion disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdaudio/chapterfids", "create", &dvdifo_dvdaudio_enabled, 1) == -1) {
            if (verbose > 0)
                MME_LOG(3, "dvdifo_init", 377, 1, "Unable to get DVD-A IFO parser setting.");
            return -1;
        }
        if (!dvdifo_dvdaudio_enabled && verbose > 0)
            MME_LOG(5, "dvdifo_init", 381, 1, "DVD-A IFO parser disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdvideo/devicefid", "create", &dvdifo_dvdvideo_devicefid, 1) == -1) {
            if (verbose > 0)
                MME_LOG(3, "dvdifo_init", 387, 1, "Unable to get DVD-V device/navigator file ID insertion setting.");
            return -1;
        }
        if (!dvdifo_dvdvideo_devicefid && verbose > 0)
            MME_LOG(5, "dvdifo_init", 391, 1, "DVD-V device/navigator file ID insertion disabled.");
        if (conf_get_bool_from_element_attr(e, "dvdvideo/chapterfids", "create", &dvdifo_dvdvideo_enabled, 1) == -1) {
            if (verbose > 0)
                MME_LOG(3, "dvdifo_init", 396, 1, "Unable to get DVD-V IFO parser setting.");
            return -1;
        }
        if (!dvdifo_dvdvideo_enabled && verbose > 0)
            MME_LOG(5, "dvdifo_init", 400, 1, "DVD-V IFO parser disabled.");
        if (conf_get_bool_from_attr("Database/Synchronization/MDS/dvdifo", "skipdurationzero", &dvdifo_skipdurationzero, 1) == -1 && verbose > 0)
            MME_LOG(3, "dvdifo_init", 406, 1, "Unable to get DVD zero duration setting.");
    }
    if (dvdifo_skipdurationzero) {
        if (verbose > 0)
            MME_LOG(5, "dvdifo_init", 412, 1, "DVD zero duration chapters/tracks will not be entered in DB.");
    } else if (verbose > 0)
        MME_LOG(5, "dvdifo_init", 414, 1, "DVD zero duration chapters/tracks will be entered in DB.");
    return 0;
}

struct dvd_time {
    unsigned hours;
    unsigned minutes;
    unsigned seconds;
    unsigned frames;
    unsigned fps;
};

struct dvda_trackinfo {
    int format;
    int f4;
    int f8;
    int rate;
    int channels;
    unsigned ms;
    int f18;
    int f1c;
};

struct dvd_audio_info {
    int format;
    int has_lang;
    int f8;
    int rate;
    int channels;
    int f14;
    char lang[8];
};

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

struct dvd_thread {
    char pad[16];
    uint64_t stamp;
    char pad24[0x1f5c - 24];
    int status;
};

void dvdMetaDataSetDbgLevel(int level);
void *__dvdMetaDataOpen(const char *path, int mode, int flags);
int dvdMetaDataGetError(void *h);
unsigned dvdMetaDataGetDiskType(void *h);
void dvdMetaDataClose(void *h);
int dvdAGetNumGroups(void *h);
int dvdAGetNumTracks(void *h, int group);
int dvdAGetTitleSetInfo(void *h, int group, int track, void *a, void *b, int *vtsn, int *ttn, int *video, int *chapter);
int dvdAGetTrackInfo(void *h, int group, int track, struct dvda_trackinfo *ti);
int dvdVGetTitleNum(void *h, int vtsn, int ttn);
int dvdVGetNumTitles(void *h);
int dvdVGetNumChapters(void *h, int title, int *vtsn);
int dvdVGetNumAudioStreams(void *h, int title);
int dvdVGetTitleDuration(void *h, int ttn, struct dvd_time *tm);
int dvdVGetChapterDuration(void *h, int title, int chapter, struct dvd_time *tm);
int dvdVGetTitleInfo(void *h, int title, int stream, struct dvd_audio_info *ai);
int dvdVGetAudioAvailability(void *h, int title, int stream, int *avail);
uint64_t mmpl_get_rootfolderid(void *db, uint64_t msid);
int mmpl_createdevfid(void *db, uint64_t msid, const char *name, int type, int a, int b);
int mmpl_dvd_createfolder(void *db, uint64_t msid, const char *name, uint64_t parentid);
int mmpl_dvd_updatetrk(void *db, struct dvd_track *ti, int *notify, int id, uint64_t time);
int sync_check_count(void *db, int count);

int dvdifo_updateMediastoreMetaData(struct sync_ctx *c)
{
    char mountpath[512];
    char identifier[100];
    char name[256];
    struct dvd_time tm;
    struct dvda_trackinfo ati;
    struct dvd_audio_info ai;
    struct dvd_track trk;
    struct dvdv_info info;
    struct sql_arg arg;
    char groupname[10];
    char lang[4];
    char titlename[10];
    uint64_t msid;
    void *res;
    uint64_t rootfolderid;
    int vtsn;
    int ttn;
    int video;
    int chapter;
    int notify;
    int avail;
    uint64_t type;
    void *h;
    int ngroups;
    int ntracks;
    int ntitles;
    int nchapters;
    int title;
    int group;
    int track;
    int naudio;
    uint64_t stamp;
    void *db;
    char *msg;
    unsigned disktype;
    int err;
    int rc;
    int ret;
    int st;
    int i;
    uint64_t dur;

    rootfolderid = 0;
    h = NULL;
    disktype = 3;
    notify = 1;
    db = c->db;
    msid = c->msid;
    video = 0;
    ttn = 0;
    vtsn = 0;
    if (sync_thread_is_cancelled(c->thread))
        return 5;
    stamp = ((struct dvd_thread *)c->thread)->stamp;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &msid;
    if (sql_exec(db, 311, "SELECT mountpath,identifier,storage_type,name  FROM mediastores WHERE msid=?1   AND identifier NOTNULL LIMIT 1;", &arg, 1, &res) == -1) {
        msg = qdb_geterrmsg(*(void **)db);
        MME_LOG(171, "dvdifo_updateMediastoreMetaData", 473, 0, "Error getting info for media store %llu: (qdb error: %s)", msid, msg ? msg : "null");
        return 6;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 478, 0, "Error getting info for media store %llu: no rows", msid);
        return 6;
    }
    strncpy(mountpath, qdb_cell(res, 0, 0), sizeof(mountpath));
    type = *(uint64_t *)qdb_cell(res, 0, 2);
    if (type == 6 || type == 3)
        strncpy(identifier, qdb_cell(res, 0, 1), sizeof(identifier));
    name[0] = 0;
    if (qdb_cell(res, 0, 3)) {
        strncpy(name, qdb_cell(res, 0, 3), sizeof(name));
        name[sizeof(name) - 1] = 0;
    }
    qdb_freeresult(res);
    rootfolderid = mmpl_get_rootfolderid(db, msid);
    if (rootfolderid == 0) {
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 497, 0, "Could not get root folder for msid %lld", msid);
        return 6;
    }
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &rootfolderid;
    if (sql_exec(c->db, 312, "SELECT signature   FROM folders  WHERE folderid=?1  LIMIT 1;", &arg, 1, &res) >= 0) {
        if (qdb_rows(res) > 0 && qdb_cell(res, 0, 0)) {
            qdb_freeresult(res);
            MME_VLOG(2, 5, "dvdifo_updateMediastoreMetaData", 512, 3, "DVD msid %llu already synced, skipping", msid);
            return 0;
        }
    } else
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 516, 0, "Could not check if msid %llu already sync'ed", msid);
    qdb_freeresult(res);
    dvdMetaDataSetDbgLevel(100);
    if ((h = __dvdMetaDataOpen(mountpath, disktype, 1)) == NULL) {
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 527, 0, "Open IFO parser failed, possibly due to bad media");
        if (device_mountpath_valid(mountpath) == -1)
            return 0x82;
        return 0x86;
    }
    if ((err = dvdMetaDataGetError(h)) != 0) {
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 535, 0, "Open IFO parser failed with error %d", err);
        dvdMetaDataClose(h);
        if (device_mountpath_valid(mountpath) == -1)
            return 0x82;
        return 0x86;
    }
    if ((disktype = dvdMetaDataGetDiskType(h)) == 0) {
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 546, 0, "Unknown disk type");
        dvdMetaDataClose(h);
        if (device_mountpath_valid(mountpath) == -1)
            return 0x82;
        return 4;
    }
    switch (type) {
    case 3:
        if (!(disktype & 1)) {
            MME_LOG(2, "dvdifo_updateMediastoreMetaData", 559, 0, "Disk type not DVDA");
            dvdMetaDataClose(h);
            return 4;
        }
        if (dvdifo_dvdaudio_devicefid) {
            if (mmpl_createdevfid(db, msid, name, 5, 1, ((struct dvd_thread *)c->thread)->status) == -1) {
                MME_LOG(2, "dvdifo_updateMediastoreMetaData", 573, 0, "Unable to create device fid: %s (%d)", strerror(errno), errno);
                dvdMetaDataClose(h);
                return 6;
            }
            notify = 0;
        }
        ngroups = dvdAGetNumGroups(h);
        MME_VLOG(2, 5, "dvdifo_updateMediastoreMetaData", 586, 3, "Found DVD Audio Disk: Number of groups = %d", ngroups);
        for (group = 1; group <= ngroups; group++) {
            if (sync_thread_is_cancelled(c->thread)) {
                dvdMetaDataClose(h);
                return 5;
            }
            ntracks = dvdAGetNumTracks(h, group);
            MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 601, 4, "Group Number %d: Number of tracks = %d", group, ntracks);
            snprintf(groupname, sizeof(groupname), "Group%d", group);
            if (mmpl_dvd_createfolder(db, msid, groupname, rootfolderid) == -1) {
                MME_LOG(2, "dvdifo_updateMediastoreMetaData", 606, 0, "create dvd folder failed");
                arg.idx = 1;
                arg.type = 1;
                arg.len = 8;
                arg.data = &msid;
                sql_exec(db, 314, "DELETE FROM library WHERE msid=?1;", &arg, 1, NULL);
                sql_exec(db, 315, "DELETE FROM folders WHERE msid=?1;", &arg, 1, NULL);
                dvdMetaDataClose(h);
                return 6;
            }
            for (track = 1; track <= ntracks; track++) {
                if (sync_thread_is_cancelled(c->thread)) {
                    dvdMetaDataClose(h);
                    return 5;
                }
                video = 0;
                ttn = 0;
                dvdAGetTitleSetInfo(h, group, track, NULL, NULL, &vtsn, &ttn, &video, &chapter);
                memset(&trk, 0, sizeof(trk));
                if (video) {
                    trk.ftype = 2;
                    title = dvdVGetTitleNum(h, vtsn, ttn);
                    if (title < 0) {
                        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 639, 0, "VTSN/VTS_TTN out of range (%d/%d)\n", vtsn, ttn);
                    } else {
                        naudio = dvdVGetNumAudioStreams(h, title);
                        if (naudio > 8) {
                            MME_LOG(1, "dvdifo_updateMediastoreMetaData", 646, 0, "Got %d audio streams!", naudio);
                            naudio = 8;
                        }
                        memset(&tm, 0, sizeof(tm));
                        if (dvdVGetTitleDuration(h, ttn, &tm) == 3) {
                            dvdMetaDataClose(h);
                            return 2;
                        }
                        rc = dvdVGetChapterDuration(h, title, chapter, &tm);
                        if (rc == 0) {
                            MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 664, 4, "\t\tChapter# %d PlaybackTime: %.2d:%.2d:%.2d.%.2d [%2d fps]", chapter, tm.hours, tm.minutes, tm.seconds, tm.frames, tm.fps);
                            dur = tm.hours * 3600000 + tm.minutes * 60000 + tm.seconds * 1000;
                        } else {
                            if (rc == 3) {
                                dvdMetaDataClose(h);
                                if (device_mountpath_valid(mountpath) == -1)
                                    return 0x82;
                                return 2;
                            }
                            MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 678, 4, "\t\tChapter# %d PlaybackTime: UNKNOWN ", chapter);
                            dur = 0;
                        }
                        for (i = 0; i < naudio; i++) {
                            ret = dvdVGetTitleInfo(h, title, i + 1, &ai);
                            if (ret == 0) {
                                if (ai.has_lang) {
                                    lang[0] = ai.lang[0];
                                    lang[1] = ai.lang[1];
                                    lang[2] = 0;
                                } else
                                    lang[0] = 0;
                                trk.language = lang;
                                trk.num_channels = ai.channels;
                                trk.format = dvdifo_parental_level(ai.format);
                                trk.samplerate = ai.rate;
                            } else {
                                if (ret == 3) {
                                    dvdMetaDataClose(h);
                                    return 2;
                                }
                                lang[0] = 0;
                                trk.language = lang;
                            }
                            if (!dvdifo_skipdurationzero || dur != 0) {
                                trk.msid = msid;
                                trk.storagetype = type;
                                trk.title = group;
                                trk.chapter = track;
                                trk.duration = dur;
                                trk.folder = groupname;
                                trk.audio_index = i;
                                if (mmpl_dvd_updatetrk(db, &trk, &notify, ((struct dvd_thread *)c->thread)->status, stamp) == -1) {
                                    dvdMetaDataClose(h);
                                    return 6;
                                }
                            }
                        }
                    }
                } else {
                    trk.ftype = 1;
                    rc = dvdAGetTrackInfo(h, group, track, &ati);
                    if (rc == 0) {
                        MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 748, 4, "\t\tTrack# %d PlaybackTime: %02d:%02d.%03d min:sec, format %d, rate %d", track, ati.ms / 60000, ati.ms % 60000 / 1000, ati.ms % 1000, ati.format, ati.rate);
                        dur = ati.ms;
                        trk.num_channels = ati.channels;
                        trk.format = dvdifo_parental_level(ati.format);
                        trk.samplerate = ati.rate;
                    } else {
                        if (rc == 3) {
                            dvdMetaDataClose(h);
                            if (device_mountpath_valid(mountpath) == -1)
                                return 0x82;
                            return 2;
                        }
                        MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 764, 4, "\t\tTrack# %d PlaybackTime: UNKNOWN ", track);
                        dur = 0;
                        trk.num_channels = 0;
                        trk.format = 0;
                        trk.samplerate = 0;
                    }
                    if (!dvdifo_skipdurationzero || dur != 0) {
                        trk.msid = msid;
                        trk.storagetype = type;
                        trk.title = group;
                        trk.chapter = track;
                        trk.duration = dur;
                        trk.folder = groupname;
                        trk.audio_index = 0;
                        if (mmpl_dvd_updatetrk(db, &trk, &notify, ((struct dvd_thread *)c->thread)->status, stamp) == -1) {
                            dvdMetaDataClose(h);
                            return 6;
                        }
                    }
                }
            }
        }
        break;
    case 6:
        if (!(disktype & 2)) {
            MME_LOG(2, "dvdifo_updateMediastoreMetaData", 800, 0, "Disk type not DVDV");
            dvdMetaDataClose(h);
            return 4;
        }
        if (dvdifo_dvdvideo_devicefid) {
            if (mmpl_createdevfid(db, msid, name, 5, 1, ((struct dvd_thread *)c->thread)->status) == -1) {
                MME_LOG(2, "dvdifo_updateMediastoreMetaData", 814, 0, "Unable to create device fid: %s (%d)", strerror(errno), errno);
                dvdMetaDataClose(h);
                return 6;
            }
            notify = 0;
        }
        ntitles = dvdVGetNumTitles(h);
        MME_VLOG(2, 5, "dvdifo_updateMediastoreMetaData", 827, 3, "Found DVD Video Disk: Number of titles = %d", ntitles);
        for (title = 1; title <= ntitles; title++) {
            memset(&info, 0, sizeof(info));
            if (sync_thread_is_cancelled(c->thread)) {
                dvdMetaDataClose(h);
                return 5;
            }
            nchapters = dvdVGetNumChapters(h, title, &vtsn);
            if (nchapters > 99) {
                MME_LOG(1, "dvdifo_updateMediastoreMetaData", 843, 0, "Too many chapters found for title %d, found %d", title, nchapters);
                nchapters = 99;
            }
            MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 848, 4, "Title Number %d: Number of chapters = %d", title, nchapters);
            snprintf(titlename, sizeof(titlename), "Title%d", title);
            info.msid = msid;
            info.type = type;
            info.titleset = title;
            info.ts.dir = titlename;
            if (mmpl_dvd_createfolder(db, msid, titlename, rootfolderid) == -1) {
                MME_LOG(2, "dvdifo_updateMediastoreMetaData", 858, 0, "create dvd folder failed");
                arg.idx = 1;
                arg.type = 1;
                arg.len = 8;
                arg.data = &msid;
                sql_exec(db, 314, "DELETE FROM library WHERE msid=?1;", &arg, 1, NULL);
                sql_exec(db, 315, "DELETE FROM folders WHERE msid=?1;", &arg, 1, NULL);
                dvdMetaDataClose(h);
                return 6;
            }
            naudio = dvdVGetNumAudioStreams(h, title);
            if (naudio > 8) {
                MME_LOG(1, "dvdifo_updateMediastoreMetaData", 875, 0, "Got %d audio streams!", naudio);
                naudio = 8;
            }
            for (i = 0; i < naudio; i++) {
                avail = 0;
                st = dvdVGetAudioAvailability(h, title, i + 1, &avail);
                if (st == 3) {
                    dvdMetaDataClose(h);
                    if (device_mountpath_valid(mountpath) == -1)
                        return 0x82;
                    return 2;
                }
                if (st != 0 || avail == 0) {
                    MME_VLOG(2, 5, "dvdifo_updateMediastoreMetaData", 898, 3, "Found an unplayable audio stream, title: %d, audio %d (error %d)", title, i, st);
                } else {
                    info.ts.count++;
                    info.ts.streams[i].index = i;
                    st = dvdVGetTitleInfo(h, title, i + 1, &ai);
                    if (st == 0) {
                        if (ai.has_lang) {
                            info.ts.streams[i].lang[0] = ai.lang[0];
                            info.ts.streams[i].lang[1] = ai.lang[1];
                            info.ts.streams[i].lang[2] = 0;
                        } else
                            info.ts.streams[i].lang[0] = 0;
                        info.ts.streams[i].channels = ai.channels;
                        info.ts.streams[i].format = dvdifo_parental_level(ai.format);
                        info.ts.streams[i].rate = ai.rate;
                    } else if (st == 3) {
                        dvdMetaDataClose(h);
                        if (device_mountpath_valid(mountpath) == -1)
                            return 0x82;
                        return 2;
                    }
                }
            }
            for (chapter = 1; chapter <= nchapters; chapter++) {
                if (sync_thread_is_cancelled(c->thread)) {
                    dvdMetaDataClose(h);
                    return 5;
                }
                rc = dvdVGetChapterDuration(h, title, chapter, &tm);
                if (rc == 0) {
                    MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 949, 4, "\t\tChapter# %d PlaybackTime: %.2d:%.2d:%.2d.%.2d [%2d fps]", chapter, tm.hours, tm.minutes, tm.seconds, tm.frames, tm.fps);
                    dur = tm.hours * 3600000 + tm.minutes * 60000 + tm.seconds * 1000;
                } else {
                    if (rc == 3) {
                        dvdMetaDataClose(h);
                        if (device_mountpath_valid(mountpath) == -1)
                            return 0x82;
                        return 2;
                    }
                    MME_VLOG(3, 5, "dvdifo_updateMediastoreMetaData", 961, 4, "\t\tChapter# %d PlaybackTime: UNKNOWN ", chapter);
                    dur = 0;
                }
                if (!dvdifo_skipdurationzero || dur != 0) {
                    info.tracks[info.ntracks] = chapter;
                    info.durations[info.ntracks] = dur;
                    info.ntracks++;
                }
            }
            if (sync_check_count(db, info.ntracks) == -1) {
                dvdMetaDataClose(h);
                return 0x86;
            }
            if (dvdifo_update_dvdv_title(db, &info, stamp, &notify, ((struct dvd_thread *)c->thread)->status) == -1) {
                dvdMetaDataClose(h);
                return 0x86;
            }
        }
        break;
    default:
        MME_LOG(2, "dvdifo_updateMediastoreMetaData", 995, 0, "Unsupported storage_type %lld;", type);
        break;
    }
    dvdMetaDataClose(h);
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &rootfolderid;
    sql_exec(c->db, 313, "UPDATE folders    SET signature=1  WHERE folderid=?1;", &arg, 1, NULL);
    return 0;
}
