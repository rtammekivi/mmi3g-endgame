#include "sync.h"

#define sync_complete_enabled (*(char *)0x0822ba30)

struct sync_ms_updated {
    uint64_t msid;
    uint64_t files;
    uint64_t folders;
    void *ctx;
    int op;
    uint64_t time;
};

struct sync_file_event {
    uint64_t fid;
    uint64_t msid;
    uint64_t time;
    void *ctx;
};

struct mme_db {
    void *hdl;
};

extern struct mme_db syncdb __asm__("d_082336a0");
extern unsigned sync_ms_updated_count __asm__("d_0822bce8");
extern struct sync_ms_updated *sync_ms_updated __asm__("d_0822bce4");
extern char option_unknown_titles_null;
extern char option_pass2_sets_last_sync;
#define option_dynamic_columns ((char *)0x0823a620)

int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int qdb_statement(void *hdl, const char *fmt, ...);
uint64_t qdb_last_insert_rowid(void *hdl, void *res);
int folder_sync_event_completed(uint64_t msid, int type, uint64_t folderid, int status, int count, uint64_t fid);
int folder_sync_event_contents_completed(uint64_t msid, int type, uint64_t folderid, int count);
int sync_free_pass1(struct sync_pass1 *in, int count) __asm__("FUN_081a1920");
int sync_strip_extension(const char *name, char *buf, size_t size) __asm__("FUN_081a2020");
int sync_merge_pass1(struct sync_pass1 *in, int count) __asm__("FUN_081a23a0");
uint64_t mmpl_lib_lookupField(void *db, int field, const char *value);
int sync_free_pass2(struct sync_file *in, int count) __asm__("FUN_081a19c0");
int sync_merge_pass2(struct sync_file *in, int count) __asm__("FUN_081a2f80");

int sync_strip_extension(const char *name, char *buf, size_t size)
{
    char *p;

    memccpy(buf, name, 0, size);
    if (strlen(buf) < size - 1)
        p = buf + strlen(buf);
    else
        p = buf + (int)(size - 1);
    while (p >= buf) {
        if (*p == '.') {
            *p = 0;
            break;
        }
        p--;
    }
    return 0;
}

int sync_update_folder_pass1(void *ctx, uint64_t folderid, const char *signature, uint64_t msid, uint64_t f32, uint64_t f56, uint64_t f40)
{
    struct sync_pass1 f;

    f.ctx = ctx;
    f.op = 1;
    f.f64 = 0;
    f.f56 = f56;
    f.fid = 0;
    f.filename = strdup(signature);
    if (f.filename == NULL) {
        MME_LOG(2, "sync_update_folder_pass1", 1521, 0, "Unable to allocate space for folder signature.");
        return -1;
    }
    f.type = 4;
    f.folderid = folderid;
    f.f32 = f32;
    f.msid = msid;
    f.f40 = f40;
    f.f72 = 0;
    return sync_addFirstPassFile(&f);
}

int sync_set_synced_folder_pass1(void *ctx, uint64_t folderid, uint64_t msid)
{
    struct sync_pass1 f;

    f.ctx = ctx;
    f.op = 1;
    f.f64 = 0;
    f.f56 = 0;
    f.fid = 0;
    f.type = 16;
    f.folderid = folderid;
    f.f32 = 0;
    f.msid = msid;
    f.f40 = 0;
    f.f72 = 0;
    f.filename = NULL;
    return sync_addFirstPassFile(&f);
}

int sync_set_complete_pass1(void *ctx, uint64_t folderid, uint64_t msid, unsigned count)
{
    struct sync_pass1 f;

    if (!sync_complete_enabled)
        return 0;
    f.ctx = ctx;
    f.op = 1;
    f.f64 = 0;
    f.f56 = count;
    f.fid = 0;
    f.type = 32;
    f.folderid = folderid;
    f.f32 = 0;
    f.msid = msid;
    f.f40 = 0;
    f.f72 = 0;
    f.filename = NULL;
    return sync_addFirstPassFile(&f);
}

int sync_set_synced_folder_pass2(void *ctx, uint64_t folderid, uint64_t msid, unsigned count)
{
    struct sync_file f;

    memset(&f, 0, sizeof f);
    f.op = 2;
    f.ctx = ctx;
    f.type = 16;
    f.fid = folderid;
    f.msid = msid;
    f.tracknum = count;
    return sync_addSecondPassFile(&f);
}

int sync_set_complete_pass2(void *ctx, uint64_t folderid, uint64_t msid, unsigned count)
{
    struct sync_file f;

    if (!sync_complete_enabled)
        return 0;
    memset(&f, 0, sizeof f);
    f.op = 2;
    f.ctx = ctx;
    f.type = 32;
    f.fid = folderid;
    f.msid = msid;
    f.tracknum = count;
    return sync_addSecondPassFile(&f);
}

int sync_merge_pass1(struct sync_pass1 *in, int count)
{
    struct sql_arg args[9];
    char buf[1024];
    struct sync_file_event ev;
    uint64_t now;
    int i;
    unsigned j;
    int rc;

    now = mmpl_get_time_now();
    if (count <= 0)
        return -1;
    if (verbose > 6)
        MME_LOG(5, "sync_merge_firstpass", 1638, 7, "Sync Merge for %d files.", count);
    memset(sync_ms_updated, 0, sync_ms_updated_count * sizeof(struct sync_ms_updated));
    if (sql_lock(&syncdb, 3) == -1) {
        MME_LOG(2, "sync_merge_firstpass", 1646, 0, "Error starting transaction");
        sync_free_pass1(in, count);
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (in[i].type & 4) {
            if (qdb_statement(syncdb.hdl, "UPDATE folders   SET synced=(synced|%d),       signature='%q',       filecount=%llu,       foldercount=%llu,       foldersize=%llu,       last_sync=%llu WHERE folderid=%llu   AND msid=%llu;", 1, in[i].filename, in[i].f32, in[i].f56, in[i].f40, now, in[i].folderid, in[i].msid) == -1) {
                MME_LOG(2, "sync_merge_firstpass", 1673, 0, "Unable to set folder %llu on media store %llu as synchronized to pass 1:", in[i].folderid, in[i].msid);
                sync_free_pass1(in, count);
                if (sql_rollback(&syncdb) == -1)
                    MME_LOG(2, "sync_merge_firstpass", 1677, 0, "Error rolling back transaction");
                return -1;
            }
            for (j = 0; j < sync_ms_updated_count; j++) {
                if (sync_ms_updated[j].msid == in[i].msid && sync_ms_updated[j].op == in[i].op && sync_ms_updated[j].ctx == in[i].ctx) {
                    sync_ms_updated[j].folders++;
                    break;
                }
                if (sync_ms_updated[j].msid == 0) {
                    sync_ms_updated[j].msid = in[i].msid;
                    sync_ms_updated[j].op = in[i].op;
                    sync_ms_updated[j].ctx = in[i].ctx;
                    sync_ms_updated[j].folders++;
                    break;
                }
            }
            folder_sync_event_completed(in[i].msid, 1, in[i].folderid, in[i].f32, in[i].f56, now);
        } else if (in[i].type & 16) {
            if (qdb_statement(syncdb.hdl, "UPDATE folders   SET synced=(synced|%d),       last_sync=%llu WHERE folderid=%llu   AND msid=%llu;", 1, now, in[i].folderid, in[i].msid) == -1) {
                MME_LOG(2, "sync_merge_firstpass", 1730, 0, "Unable to set folder %llu on media store %llu as synchronized to pass 1:", in[i].folderid, in[i].msid);
                sync_free_pass1(in, count);
                if (sql_rollback(&syncdb) == -1)
                    MME_LOG(2, "sync_merge_firstpass", 1734, 0, "Error rolling back transaction");
                return -1;
            }
            folder_sync_event_completed(in[i].msid, 1, in[i].folderid, 0, 0, now);
        } else if (in[i].type & 32) {
            folder_sync_event_contents_completed(in[i].msid, 1, in[i].folderid, in[i].f56);
        } else {
            if (in[i].fid == 0) {
                if (verbose > 3)
                    MME_LOG(5, "sync_merge_firstpass", 1769, 4, "inserting file into library: %s (title '%s')", in[i].filename, in[i].f72 ? in[i].f72 : "<none>");
                (args + 0)->idx = 1;
                (args + 0)->type = 1;
                (args + 0)->len = 8;
                (args + 0)->data = &in[i].msid;
                if (in[i].f72) {
                    (args + 1)->idx = 2;
                    (args + 1)->type = 3;
                    (args + 1)->len = strlen(in[i].f72);
                    (args + 1)->data = in[i].f72;
                } else if (!option_unknown_titles_null) {
                    sync_strip_extension(in[i].filename, buf, sizeof buf);
                    (args + 1)->idx = 2;
                    (args + 1)->type = 3;
                    (args + 1)->len = strlen(buf);
                    (args + 1)->data = buf;
                } else {
                    (args + 1)->idx = 2;
                    (args + 1)->type = 6;
                    (args + 1)->len = 0;
                    (args + 1)->data = NULL;
                }
                (args + 2)->idx = 3;
                (args + 2)->type = 3;
                (args + 2)->len = strlen(in[i].filename);
                (args + 2)->data = in[i].filename;
                (args + 3)->idx = 4;
                (args + 3)->type = 1;
                (args + 3)->len = 8;
                (args + 3)->data = &in[i].f32;
                (args + 4)->idx = 5;
                (args + 4)->type = 1;
                (args + 4)->len = 8;
                (args + 4)->data = &in[i].f40;
                (args + 5)->idx = 6;
                (args + 5)->type = 1;
                (args + 5)->len = 8;
                (args + 5)->data = &in[i].f56;
                (args + 6)->idx = 7;
                (args + 6)->type = 1;
                (args + 6)->len = 8;
                (args + 6)->data = &in[i].folderid;
                (args + 7)->idx = 8;
                (args + 7)->type = 1;
                (args + 7)->len = 8;
                (args + 7)->data = &now;
                (args + 8)->idx = 9;
                (args + 8)->type = 1;
                (args + 8)->len = 8;
                (args + 8)->data = &in[i].ino;
                if (option_dynamic_columns[0])
                    rc = sql_exec(&syncdb, 1, "INSERT INTO library(msid, title, filename, ftype, date_added, last_sync, size, date_modified, folderid, inode, artist_id, album_id, genre_id, composer_id)  VALUES(?1, ?2, ?3, ?4, ?8, ?8, ?5, ?6, ?7, ?9, 1, 1, 1, 1);", args, 9, NULL);
                else
                    rc = sql_exec(&syncdb, 0, "INSERT INTO library(msid, title, filename, ftype, date_added, last_sync, size, date_modified, folderid, artist_id, album_id, genre_id, composer_id)  VALUES(?1, ?2, ?3, ?4, ?8, ?8, ?5, ?6, ?7, 1, 1, 1, 1);", args, 8, NULL);
                if (rc == -1) {
                    MME_LOG(2, "sync_merge_firstpass", 1811, 0, "Error inserting fid %lld with filename '%s'", in[i].fid, in[i].filename);
                    sync_free_pass1(in, count);
                    if (sql_rollback(&syncdb) == -1)
                        MME_LOG(2, "sync_merge_firstpass", 1815, 0, "Error rolling back transaction");
                    return -1;
                }
                for (j = 0; j < sync_ms_updated_count; j++) {
                    if (sync_ms_updated[j].msid == in[i].msid && sync_ms_updated[j].op == in[i].op && sync_ms_updated[j].ctx == in[i].ctx) {
                        sync_ms_updated[j].files++;
                        break;
                    }
                    if (sync_ms_updated[j].msid == 0) {
                        sync_ms_updated[j].msid = in[i].msid;
                        sync_ms_updated[j].op = in[i].op;
                        sync_ms_updated[j].ctx = in[i].ctx;
                        sync_ms_updated[j].files++;
                        break;
                    }
                }
            } else {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &in[i].fid;
                args[1].idx = 2;
                args[1].type = 1;
                args[1].len = 8;
                args[1].data = &now;
                if (in[i].f64) {
                    rc = sql_exec(&syncdb, 10, "UPDATE library   SET accurate=1,       last_sync=?2 WHERE fid=?1;", args, 2, NULL);
                } else {
                    args[2].idx = 3;
                    args[2].type = 1;
                    args[2].len = 8;
                    args[2].data = &in[i].f40;
                    args[3].idx = 4;
                    args[3].type = 1;
                    args[3].len = 8;
                    args[3].data = &in[i].f56;
                    args[4].idx = 5;
                    args[4].type = 1;
                    args[4].len = 8;
                    args[4].data = &in[i].folderid;
                    args[5].idx = 6;
                    args[5].type = 1;
                    args[5].len = 8;
                    args[5].data = &in[i].f32;
                    args[6].idx = 7;
                    args[6].type = 3;
                    args[6].len = strlen(in[i].filename);
                    args[6].data = in[i].filename;
                    rc = sql_exec(&syncdb, 11, "UPDATE library   SET accurate=0,       size=?3,       date_modified=?4,       folderid=?5,       ftype=?6,       filename=?7,       last_sync=?2 WHERE fid=?1;", args, 7, NULL);
                }
                if (rc == -1) {
                    MME_LOG(2, "sync_merge_firstpass", 1872, 0, "Error updating fid %lld, filename '%s'", in[i].fid, in[i].filename);
                    sync_free_pass1(in, count);
                    if (sql_rollback(&syncdb) == -1)
                        MME_LOG(2, "sync_merge_firstpass", 1876, 0, "Error rolling back transaction");
                    return -1;
                }
            }
            if (in[i].type & 1) {
                if (in[i].fid == 0)
                    in[i].fid = qdb_last_insert_rowid(syncdb.hdl, NULL);
                ev.fid = in[i].fid;
                ev.msid = in[i].msid;
                ev.time = now;
                ev.ctx = in[i].ctx;
                ntfy_add_event(0, 2, 19, &ev, sizeof ev);
            }
        }
    }
    if (sql_commit(&syncdb) == -1) {
        MME_LOG(2, "sync_merge_firstpass", 1903, 0, "Error commiting transaction");
        return -1;
    }
    sync_free_pass1(in, count);
    for (j = 0; j < sync_ms_updated_count; j++) {
        uint64_t msid = sync_ms_updated[j].msid;

        if (msid == 0)
            break;
        sync_ms_updated[j].time = now;
        ntfy_add_event(0, 2, 15, &sync_ms_updated[j], sizeof(struct sync_ms_updated));
    }
    return 1;
}

int sync_merge_pass2(struct sync_file *in, int count)
{
    struct sql_arg args[19];
    uint64_t artist;
    uint64_t album;
    uint64_t genre;
    uint64_t composer;
    uint64_t category;
    uint64_t now;
    int i;
    unsigned j;
    int rc;

    if (verbose > 6)
        MME_LOG(5, "sync_merge_secondpass", 1938, 7, "Sync Merge for %d files.", count);
    if (count <= 0)
        return -1;
    memset(sync_ms_updated, 0, sync_ms_updated_count * sizeof(struct sync_ms_updated));
    now = mmpl_get_time_now();
    if (sql_lock(&syncdb, 3) == -1) {
        sync_free_pass2(in, count);
        MME_LOG(2, "sync_merge_secondpass", 1950, 0, "Error beginning transaction");
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (in[i].type & 16) {
            (args + 0)->idx = 1;
            (args + 0)->type = 1;
            (args + 0)->value = 2;
            (args + 0)->len = 8;
            (args + 0)->data = &(args + 0)->value;
            (args + 1)->idx = 2;
            (args + 1)->type = 1;
            (args + 1)->len = 8;
            (args + 1)->data = &in[i].fid;
            (args + 2)->idx = 3;
            (args + 2)->type = 1;
            (args + 2)->len = 8;
            (args + 2)->data = &in[i].msid;
            if (sql_exec(&syncdb, 30, "UPDATE folders   SET synced=(synced|?1) WHERE folderid=?2   AND msid=?3;", args, 3, NULL) == -1) {
                MME_LOG(2, "sync_merge_secondpass", 1970, 0, "Unable to set folder %llu on media store %llu as synchronized to pass 2:", in[i].fid, in[i].msid);
                sync_free_pass2(in, count);
                if (sql_rollback(&syncdb) == -1)
                    MME_LOG(2, "sync_merge_secondpass", 1974, 0, "Error rolling back transaction");
                return -1;
            }
            for (j = 0; j < sync_ms_updated_count; j++) {
                if (sync_ms_updated[j].msid == in[i].msid && sync_ms_updated[j].op == in[i].op && sync_ms_updated[j].ctx == in[i].ctx) {
                    sync_ms_updated[j].folders++;
                    break;
                }
                if (sync_ms_updated[j].msid == 0) {
                    sync_ms_updated[j].msid = in[i].msid;
                    sync_ms_updated[j].op = in[i].op;
                    sync_ms_updated[j].ctx = in[i].ctx;
                    sync_ms_updated[j].folders++;
                    break;
                }
            }
            folder_sync_event_completed(in[i].msid, 2, in[i].fid, in[i].tracknum, 0, now);
        } else if (in[i].type & 32) {
            folder_sync_event_contents_completed(in[i].msid, 2, in[i].fid, in[i].tracknum);
        } else {
            if (*in[i].artist == 0)
                artist = 1;
            else
                artist = mmpl_lib_lookupField(&syncdb, 0, in[i].artist);
            if (*in[i].album == 0)
                album = 1;
            else
                album = mmpl_lib_lookupField(&syncdb, 1, in[i].album);
            if (*in[i].genre == 0)
                genre = 1;
            else
                genre = mmpl_lib_lookupField(&syncdb, 2, in[i].genre);
            if (*in[i].composer == 0)
                composer = 1;
            else
                composer = mmpl_lib_lookupField(&syncdb, 3, in[i].composer);
            if (*in[i].pad9c == 0)
                category = 1;
            else
                category = mmpl_lib_lookupField(&syncdb, 4, in[i].pad9c);
            if (verbose > 3)
                MME_LOG(5, "sync_merge_secondpass", 2057, 4, "updating library fid %lld: %s", in[i].fid, in[i].title ? in[i].title : "<null>");
            (args + 0)->idx = 1;
            (args + 0)->type = 1;
            (args + 0)->len = 8;
            (args + 0)->data = &in[i].fid;
            (args + 1)->idx = 2;
            (args + 1)->type = 1;
            (args + 1)->len = 8;
            (args + 1)->data = &in[i].accurate;
            (args + 2)->idx = 3;
            (args + 2)->type = 1;
            (args + 2)->len = 8;
            (args + 2)->data = &in[i].copyright;
            (args + 3)->idx = 4;
            (args + 3)->type = 1;
            (args + 3)->len = 8;
            (args + 3)->data = &in[i].year;
            (args + 4)->idx = 5;
            (args + 4)->type = 1;
            (args + 4)->len = 8;
            (args + 4)->data = &in[i].discnum;
            (args + 5)->idx = 6;
            (args + 5)->type = 1;
            (args + 5)->len = 8;
            (args + 5)->data = &in[i].tracknum;
            (args + 6)->idx = 7;
            (args + 6)->type = 1;
            (args + 6)->len = 8;
            (args + 6)->data = &in[i].bitrate;
            (args + 8)->idx = 9;
            (args + 8)->type = 1;
            (args + 8)->len = 8;
            (args + 8)->data = &artist;
            (args + 9)->idx = 10;
            (args + 9)->type = 1;
            (args + 9)->len = 8;
            (args + 9)->data = &album;
            (args + 10)->idx = 11;
            (args + 10)->type = 1;
            (args + 10)->len = 8;
            (args + 10)->data = &genre;
            (args + 11)->idx = 12;
            (args + 11)->type = 1;
            (args + 11)->len = 8;
            (args + 11)->data = &composer;
            (args + 12)->idx = 13;
            (args + 12)->type = 1;
            (args + 12)->len = 8;
            (args + 12)->data = &category;
            (args + 13)->idx = 14;
            (args + 13)->type = 3;
            (args + 13)->len = strlen(in[i].description);
            (args + 13)->data = in[i].description;
            (args + 14)->idx = 15;
            (args + 14)->type = 1;
            (args + 14)->len = 8;
            (args + 14)->data = &now;
            (args + 15)->idx = 16;
            (args + 15)->type = 1;
            (args + 15)->len = 8;
            (args + 15)->data = &in[i].samplerate;
            (args + 16)->idx = 17;
            (args + 16)->type = 1;
            (args + 16)->len = 8;
            (args + 16)->data = &in[i].f80;
            (args + 17)->idx = 18;
            (args + 17)->type = 1;
            (args + 17)->len = 8;
            (args + 17)->data = &in[i].num_channels;
            (args + 18)->idx = 19;
            (args + 18)->type = 1;
            (args + 18)->len = 8;
            (args + 18)->data = &in[i].f104;
            if (in[i].title == NULL && !option_unknown_titles_null) {
                (args + 7)->idx = 8;
                (args + 7)->type = 6;
                (args + 7)->len = 0;
                (args + 7)->data = NULL;
                if (option_pass2_sets_last_sync)
                    rc = sql_exec(&syncdb, 15, "UPDATE library   SET accurate    = ?2,       copyright   = ?3,       year        = ?4,       discnum     = ?5,       tracknum    = ?6,       bitrate     = ?7,       artist_id   = ?9,       album_id    = ?10,       genre_id    = ?11,       composer_id = ?12,       category_id = ?13,       description = ?14,       last_sync   = ?15,       samplerate  = ?16,       format      = ?17,       num_channels= ?18,       protected   = ?19 WHERE fid = ?1;", args, 19, NULL);
                else
                    rc = sql_exec(&syncdb, 16, "UPDATE library   SET accurate    = ?2,       copyright   = ?3,       year        = ?4,       discnum     = ?5,       tracknum    = ?6,       bitrate     = ?7,       artist_id   = ?9,       album_id    = ?10,       genre_id    = ?11,       composer_id = ?12,       category_id = ?13,       description = ?14,       samplerate  = ?16,       format      = ?17,       num_channels= ?18,       protected   = ?19 WHERE fid = ?1;", args, 19, NULL);
            } else {
                if (in[i].title) {
                    (args + 7)->idx = 8;
                    (args + 7)->type = 3;
                    (args + 7)->len = strlen(in[i].title);
                    (args + 7)->data = in[i].title;
                } else {
                    (args + 7)->idx = 8;
                    (args + 7)->type = 6;
                    (args + 7)->len = 0;
                    (args + 7)->data = NULL;
                }
                if (option_pass2_sets_last_sync)
                    rc = sql_exec(&syncdb, 13, "UPDATE library   SET accurate    = ?2,       copyright   = ?3,       year        = ?4,       discnum     = ?5,       tracknum    = ?6,       bitrate     = ?7,       title       = ?8,       artist_id   = ?9,       album_id    = ?10,       genre_id    = ?11,       composer_id = ?12,       category_id = ?13,       description = ?14,       last_sync   = ?15,       samplerate  = ?16,       format      = ?17,       num_channels= ?18,       protected   = ?19 WHERE fid = ?1;", args, 19, NULL);
                else
                    rc = sql_exec(&syncdb, 14, "UPDATE library   SET accurate    = ?2,       copyright   = ?3,       year        = ?4,       discnum     = ?5,       tracknum    = ?6,       bitrate     = ?7,       title       = ?8,       artist_id   = ?9,       album_id    = ?10,       genre_id    = ?11,       composer_id = ?12,       category_id = ?13,       description = ?14,       samplerate  = ?16,       format      = ?17,       num_channels= ?18,       protected   = ?19 WHERE fid = ?1;", args, 19, NULL);
            }
            if (rc != -1) {
                (args + 1)->idx = 2;
                (args + 1)->type = 1;
                (args + 1)->len = 8;
                (args + 1)->data = &in[i].f32;
                (args + 2)->idx = 3;
                (args + 2)->type = 1;
                (args + 2)->len = 8;
                (args + 2)->data = &in[i].last_played;
                (args + 3)->idx = 4;
                (args + 3)->type = 1;
                (args + 3)->len = 8;
                (args + 3)->data = &in[i].fullplay_count;
                rc = sql_exec(&syncdb, 17, "UPDATE library_extra   SET duration       = ?2,       last_played    = ?3,       fullplay_count = ?4 WHERE fid = ?1;", args, 4, NULL);
            }
            if (rc == -1) {
                MME_LOG(2, "sync_merge_secondpass", 2193, 0, "Could not update database entry for second pass:");
                sync_free_pass2(in, count);
                if (sql_rollback(&syncdb) == -1) {
                    MME_LOG(1, "sync_merge_secondpass", 2198, 0, "Could not rollback transaction");
                    return -1;
                }
                return -1;
            }
            for (j = 0; j < sync_ms_updated_count; j++) {
                if (sync_ms_updated[j].msid == in[i].msid && sync_ms_updated[j].op == in[i].op && sync_ms_updated[j].ctx == in[i].ctx) {
                    sync_ms_updated[j].files++;
                    break;
                }
                if (sync_ms_updated[j].msid == 0) {
                    sync_ms_updated[j].msid = in[i].msid;
                    sync_ms_updated[j].op = in[i].op;
                    sync_ms_updated[j].ctx = in[i].ctx;
                    sync_ms_updated[j].files++;
                    break;
                }
            }
        }
    }
    if (sql_commit(&syncdb) == -1) {
        MME_LOG(1, "sync_merge_secondpass", 2230, 0, "Could not commit transaction");
        sync_free_pass2(in, count);
        return -1;
    }
    sync_free_pass2(in, count);
    for (j = 0; j < sync_ms_updated_count; j++) {
        uint64_t msid = sync_ms_updated[j].msid;

        if (msid == 0)
            break;
        sync_ms_updated[j].time = now;
        ntfy_add_event(0, 2, 15, &sync_ms_updated[j], sizeof(struct sync_ms_updated));
    }
    return 1;
}
