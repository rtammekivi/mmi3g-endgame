#define _LARGEFILE64_SOURCE 1
#include "mediacopier.h"
#include <sys/stat.h>

int mmpl_connect(void *db, const char *name);
int mmpl_disconnect(void *db);
int qdb_cell_length(void *res, int row, int col);
int prune(void *hdl);
int mmpl_ms_getstoragetype(void *db, uint64_t msid);
int mmpl_get_basepath_byfolderid(void *db, uint64_t folderid, char *buf, int len);
int mme_ms_lock(uint64_t msid, int type);
int mme_ms_unlock(uint64_t msid, int type);
int sync_fid_immediately(void *db, uint64_t fid);
int ntfy_add_event(uint64_t ctrlid, int type, int event, void *data, int len);
int ntfy_add_event_copy_info(uint64_t ntfy, int code, uint64_t cqid, uint64_t srcfid, uint64_t dstfid);

extern const char *mmedb;
extern char mediacopier_preserve_path;
extern char mediacopier_file_overwrite;
extern char mediacopier_ignore_nonaccurate;
extern char option_copy_update_metadata;
extern char option_dynamic_columns;
extern uint64_t mediacopier_CopySrcMsid;

struct mediacopier_encodeinfo {
    char *mime;
    int mimelen;
    char *ext;
    int extlen;
    uint64_t bitrate;
};

struct mc_metadata {
    struct mediacopier_metadata m;
    char pad[16];
};

static int _get_dest_fid(void *db, uint64_t msid, const char *filename, uint64_t folderid, uint64_t *fid) __asm__("FUN_081c2580");
int mediacopier_copy(void *db, const char *src, const char *dst, const char *mime, uint64_t cqid, uint64_t srcfid, void *md) __asm__("FUN_081c0900");
int mediacopier_expand(char *out, int outsize, char *pattern, struct mediacopier_metadata *md, time_t *ts, uint64_t srcfid, int unused, unsigned char dir) __asm__("FUN_081c4620");
int mediacopier_freemetadata(struct mediacopier_metadata *md) __asm__("FUN_081c4280");
int mediacopier_getmetadata(void *db, uint64_t fid, struct mediacopier_metadata *md, unsigned char *accurate) __asm__("FUN_081c42e0");
int mediacopier_getencodeinfo(void *db, uint64_t id, struct mediacopier_encodeinfo *info) __asm__("FUN_081c4dc0");
int copyqueue_delete(void *db, uint64_t cqid) __asm__("FUN_081c4fa0");
int mediacopier_getinputurl(void *db, char *buf, int size, uint64_t msid, uint64_t fid) __asm__("FUN_081c5260");
int mediacopier_getdstpath(void *db, char *buf, int size, char *name, uint64_t folderid) __asm__("FUN_081c53a0");
uint64_t mediacopier_addlibrary(void *db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid) __asm__("FUN_081c54e0");
int mediacopier_updatelibrary(void *db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid, uint64_t dstfid) __asm__("FUN_081c56c0");
uint64_t mediacopier_getdestfolderid(void *db, uint64_t msid, const char *basepath) __asm__("FUN_081c1e60");
void mediacopier_copyerror(void *db, int code, uint64_t cqid, uint64_t fid, char remove) __asm__("FUN_081c5a20");

#define str_null ((const char *)0x0821ed70)

static int _get_dest_fid(void *db, uint64_t msid, const char *filename, uint64_t folderid, uint64_t *fid)
{
    struct sql_arg args[3];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    args[2].idx = 3;
    args[2].type = 3;
    args[2].len = strlen(filename);
    args[2].data = (void *)filename;
    if (sql_exec(db, 191, "SELECT fid  FROM library WHERE msid=?1   AND folderid=?2   AND filename=?3 LIMIT 1;", args, 3, &res) == -1)
        return -1;
    if (qdb_rows(res) == 1) {
        *fid = *(uint64_t *)qdb_cell(res, 0, 0);
        if (verbose > 4)
            MME_LOG(5, "_get_dest_fid", 1078, 5, "Fid %llu for file '%s' already exists", *fid, filename);
    } else {
        if (verbose > 4)
            MME_LOG(5, "_get_dest_fid", 1080, 5, "Fid not found for file '%s'", filename);
        *fid = 0;
    }
    qdb_freeresult(res);
    return 0;
}

void *mediacopier(void *arg)
{
    char path[4000];
    char dstpath[4000];
    struct { void *hdl; char pad[0x584]; } db;
    struct mc_metadata md;
    struct sql_arg args[4];
    char dstfnbuf[1024];
    char name[1024];
    char srcname[1024];
    char mime[256];
    char ext[256];
    char destfolder[4000];
    char folder[4000];
    struct stat64 st2;
    void *res;
    void *res2;
    uint64_t srcfid;
    time_t now;
    uint64_t size;
    unsigned char accurate;
    int i;
    int rows;
    int row_last;
    struct mediacopier_metadata *pmd;
    int rc;

    row_last = 0;
    if (mmpl_connect(&db, mmedb) == -1)
        exit(1);
    for (;;) {
        if (verbose > 3)
            MME_LOG(5, "mediacopier", 1110, 4, "mediacopier blocking...");
        mediacopier_block();
        if (verbose > 3)
            MME_LOG(5, "mediacopier", 1112, 4, "mediacopier running...");
        if (mediacopier_PriorityFid != 0) {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].len = 8;
            args[0].data = &mediacopier_PriorityFid;
            rc = sql_exec(&db, 192, "SELECT cqid, srcfid, srcmsid, destmsid, destfolderid,       destfolder, destfilename, encodeformatid  FROM copyqueue WHERE srcfid=?1 LIMIT 1;", args, 1, &res);
        } else
            rc = sql_exec(&db, 193, "SELECT cqid, srcfid, srcmsid, destmsid, destfolderid,       destfolder, destfilename, encodeformatid FROM copyqueue;", NULL, 0, &res);
        if (rc == -1) {
            MME_LOG(2, "mediacopier", 1134, 0, "Failed, copyqueue data not found. %s\n", strerror(errno));
            mediacopier_copyerror(&db, 7, 0, 0, 0);
            ntfy_add_event(0, 4, 28, NULL, 0);
            break;
        }
        rows = qdb_rows(res);
        if (rows == 0) {
            qdb_freeresult(res);
            row_last = 0;
            mediacopier_enable_clear();
            mediacopier_copy_progress_set(2);
            ntfy_add_event(0, 4, 27, NULL, 0);
            if (verbose > 2)
                MME_LOG(5, "mediacopier", 1156, 3, "No more entry in the copy queue.");
            continue;
        }
        if (rows == row_last) {
            qdb_freeresult(res);
            row_last = 0;
            mediacopier_enable_clear();
            mediacopier_copy_progress_set(2);
            ntfy_add_event(0, 4, 28, NULL, 0);
            if (verbose > 2)
                MME_LOG(5, "mediacopier", 1174, 3, "Current number of rows equal to row_last (%d).", rows);
            continue;
        }
        if (mediacopier_PriorityFid == 0)
            row_last = rows;
        else
            mediacopier_PriorityFid = 0;
        for (i = 0; i < rows; i++) {
            uint64_t cqid;
            uint64_t srcmsid;
            uint64_t destmsid;
            uint64_t destfolderid;
            uint64_t srcfolderid;
            uint64_t encid;
            int len;
            char *destfilename;
            int preserve;
            struct mediacopier_encodeinfo enc;
            int slash;

            srcfolderid = 0;
            len = 0;
            destfilename = dstfnbuf;
            rc = 0;
            preserve = mediacopier_preserve_path;
            enc = (struct mediacopier_encodeinfo){ mime, 255, ext, 255, 0 };
            if (prune(&db) != 0) {
                mediacopier_enable_clear();
                mediacopier_copy_progress_set(2);
                ntfy_add_event(0, 4, 28, NULL, 0);
                MME_LOG(2, "mediacopier", 1221, 0, "Ripping cancelled because database is full");
                break;
            }
            if ((rc = copy_cancel) != 0) {
                row_last = 0;
                mediacopier_cancel_clear();
                mediacopier_copy_progress_set(2);
                if (rc != 2)
                    ntfy_add_event(0, 4, 28, NULL, 0);
                if (verbose > 2)
                    MME_LOG(5, "mediacopier", 1239, 3, "Ripping cancel in progress.");
                break;
            }
            cqid = *(uint64_t *)qdb_cell(res, i, 0);
            srcfid = *(uint64_t *)qdb_cell(res, i, 1);
            srcmsid = *(uint64_t *)qdb_cell(res, i, 2);
            destmsid = *(uint64_t *)qdb_cell(res, i, 3);
            destfolderid = 0;
            if (!mmpl_ms_isactive(&db, srcmsid) || !mmpl_ms_isactive(&db, destmsid)) {
                mediacopier_copyerror(&db, 3, cqid, 0, 1);
                continue;
            }
            if (destfolderid == 0 && (len = qdb_cell_length(res, i, 5)) > 0) {
                if (len > sizeof(destfolder) - 1)
                    len = sizeof(destfolder) - 1;
                memcpy(destfolder, qdb_cell(res, i, 5), len);
                destfolder[len] = 0;
            }
            if (qdb_cell(res, i, 6) == NULL)
                destfilename = NULL;
            else {
                strncpy(dstfnbuf, qdb_cell(res, i, 6), 1024);
                dstfnbuf[1023] = 0;
            }
            encid = *(uint64_t *)qdb_cell(res, i, 7);
            if (mediacopier_getencodeinfo(&db, encid, &enc) == -1) {
                mediacopier_copyerror(&db, 7, cqid, 0, 1);
                continue;
            }
            if (verbose > 0)
                MME_LOG(5, "mediacopier", 1297, 1, "Encoder encodeformatid=%llu, mime='%s', bitrate=%llu, extension='%s'", encid, enc.mime ? enc.mime : "<copy>", enc.bitrate, enc.ext ? enc.ext : "<copy>");
            if (enc.mime == NULL) {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &srcfid;
                if ((rc = sql_exec(&db, 217, "SELECT folderid,filename,accurate FROM library WHERE fid=?1 LIMIT 1;", args, 1, &res2)) == -1) {
                    mediacopier_copyerror(&db, 7, cqid, 0, 1);
                    continue;
                }
                if (qdb_rows(res2) != 1) {
                    MME_LOG(2, "mediacopier", 1314, 0, "Could not find fid=%llu", srcfid);
                    qdb_freeresult(res2);
                    mediacopier_copyerror(&db, 7, cqid, 0, 1);
                    continue;
                }
                srcfolderid = *(uint64_t *)qdb_cell(res2, 0, 0);
                memccpy(srcname, qdb_cell(res2, 0, 1), 0, 1024);
                srcname[1023] = 0;
                if (*(uint64_t *)qdb_cell(res2, 0, 2) != 1 && option_copy_update_metadata && sync_fid_immediately(&db, srcfid) == -1 && verbose >= 0)
                    MME_LOG(3, "mediacopier", 1332, 0, "Could not get metadata for fid %llu before copying it", srcfid);
                qdb_freeresult(res2);
                if (destfilename == NULL || *destfilename == 0)
                    destfilename = srcname;
                if (len > 0) {
                    slash = destfolder[len - 1] == '/';
                    if (strncmp(destfolder + len - (slash + 14), "$PRESERVE_PATH", 14) == 0) {
                        len -= 14 + slash;
                        preserve = 1;
                    } else if (strncmp(destfolder + len - (slash + 17), "$NO_PRESERVE_PATH", 17) == 0) {
                        len -= 17 + slash;
                        preserve = 0;
                    }
                    destfolder[len] = 0;
                    if (len == 0) {
                        len = strlen(mediacopier_dstfolder);
                        if (len > sizeof(destfolder) - 1)
                            len = sizeof(destfolder) - 1;
                        memcpy(destfolder, mediacopier_dstfolder, len + 1);
                    }
                }
                if (preserve) {
                    if (mmpl_get_basepath_byfolderid(&db, srcfolderid, destfolder + len - 1, 4000 - len) == -1) {
                        MME_LOG(2, "mediacopier", 1401, 0, "Could not get folderpath for srcfolderid %llu", srcfolderid);
                        mediacopier_copyerror(&db, 7, cqid, 0, 1);
                        continue;
                    }
                }
            }
            if (mediacopier_getmetadata(&db, srcfid, &md.m, &accurate) != -1)
                pmd = &md.m;
            else {
                if (verbose > 0)
                    MME_LOG(3, "mediacopier", 1415, 1, "Could not get metadata for fid %llu, ignoring", srcfid);
                pmd = NULL;
            }
            now = time(NULL);
            if (destfilename == NULL || (!accurate && enc.mime != NULL && mediacopier_ignore_nonaccurate)) {
                if (mediacopier_expand(name, 1024, mediacopier_dstfilename, &md.m, &now, srcfid, accurate, 1) == -1 && verbose > 2)
                    MME_LOG(3, "mediacopier", 1433, 3, "Template '%s' too long for srcfid(%llu) when expanded, truncating to '%s'", mediacopier_dstfilename, srcfid, name);
            } else {
                if (mediacopier_expand(name, 1024, destfilename, &md.m, &now, srcfid, accurate, 1) == -1 && verbose > 2)
                    MME_LOG(3, "mediacopier", 1442, 3, "Template '%s' too long for srcfid(%llu) when expanded, truncating to '%s'", destfilename, srcfid, name);
            }
            destfilename = name;
            if (enc.ext != NULL)
                strcat(name, enc.ext);
            if (mediacopier_getinputurl(&db, path, 4000, srcmsid, srcfid) == -1) {
                mediacopier_freemetadata(&md.m);
                mediacopier_copyerror(&db, 7, cqid, 0, 1);
                continue;
            }
            if (destfolderid == 0) {
                if (mediacopier_expand(folder, 4000, destfolder, &md.m, &now, srcfid, accurate, 0) == -1 && verbose > 2)
                    MME_LOG(3, "mediacopier", 1473, 3, "Template '%s' too long for srcfid(%llu) when expanded, truncating to '%s'", destfolder, srcfid, folder);
                if (len == 0 || (destfolderid = mediacopier_getdestfolderid(&db, destmsid, folder)) == 0) {
                    mediacopier_freemetadata(&md.m);
                    mediacopier_copyerror(&db, 7, cqid, 0, 1);
                    continue;
                }
            }
            if (mediacopier_getdstpath(&db, dstpath, 4000, destfilename, destfolderid) == -1) {
                mediacopier_freemetadata(&md.m);
                if (verbose > 0)
                    MME_LOG(3, "mediacopier", 1500, 1, "Removing from copyqueue (cqid=%llu, msid=%llu, srcfid=%llu)", cqid, srcmsid, srcfid);
                mediacopier_copyerror(&db, 7, cqid, 0, 1);
                continue;
            }
            if ((rc = mmpl_ms_getstoragetype(&db, srcmsid)) == 0) {
                mediacopier_freemetadata(&md.m);
                if (verbose > 0)
                    MME_LOG(3, "mediacopier", 1516, 1, "Removing from copyqueue (cqid=%llu, msid=%llu, srcfid=%llu)", cqid, srcmsid, srcfid);
                mediacopier_copyerror(&db, 7, cqid, 0, 1);
                continue;
            }
            if (mme_ms_lock(srcmsid, 1) == 0) {
                mediacopier_DestFid = 0;
                mediacopier_CopyFid = srcfid;
                mediacopier_CopySrcMsid = srcmsid;
                {
                    struct stat64 st;

                    if (stat64(dstpath, &st) != -1) {
                        ntfy_add_event_copy_error(0, 6, cqid, 0);
                        if (_get_dest_fid(&db, destmsid, destfilename, destfolderid, &mediacopier_DestFid) != 0) {
                            mme_ms_unlock(srcmsid, 1);
                            mediacopier_freemetadata(&md.m);
                            mediacopier_copyerror(&db, 0, cqid, 0, 1);
                            continue;
                        }
                        if (mediacopier_DestFid != 0) {
                            if (mediacopier_file_overwrite) {
                                if (mediacopier_updatelibrary(&db, destmsid, destfilename, destfolderid, srcfid, mediacopier_DestFid) == -1) {
                                    mme_ms_unlock(srcmsid, 1);
                                    mediacopier_freemetadata(&md.m);
                                    mediacopier_copyerror(&db, 0, cqid, 0, 1);
                                    continue;
                                }
                            } else {
                                mme_ms_unlock(srcmsid, 1);
                                mediacopier_freemetadata(&md.m);
                                mediacopier_copyerror(&db, 0, cqid, 0, 1);
                                continue;
                            }
                        } else {
                            uint64_t df = mediacopier_addlibrary(&db, destmsid, destfilename, destfolderid, srcfid);
                            mediacopier_DestFid = df;
                            if (df == 0) {
                                mme_ms_unlock(srcmsid, 1);
                                mediacopier_freemetadata(&md.m);
                                mediacopier_copyerror(&db, 7, cqid, df, 1);
                                continue;
                            }
                        }
                    } else {
                        uint64_t df = mediacopier_addlibrary(&db, destmsid, destfilename, destfolderid, srcfid);
                        mediacopier_DestFid = df;
                        if (df == 0) {
                            mme_ms_unlock(srcmsid, 1);
                            mediacopier_freemetadata(&md.m);
                            mediacopier_copyerror(&db, 7, cqid, df, 1);
                            continue;
                        }
                    }
                }
                ntfy_add_event_copy_info(0, 25, cqid, srcfid, mediacopier_DestFid);
                rc = mediacopier_copy(&db, path, dstpath, enc.mime, cqid, srcfid, pmd);
                mme_ms_unlock(srcmsid, 1);
            } else {
                mediacopier_freemetadata(&md.m);
                mediacopier_copyerror(&db, 1, cqid, srcmsid, 1);
                continue;
            }
            mediacopier_freemetadata(&md.m);
            if (rc == 0) {
                if ((rc = qdb_statement(db.hdl, "UPDATE library_extra SET copied_fid=%lld WHERE fid=%lld;", mediacopier_DestFid, srcfid)) == -1) {
                    char *e = qdb_geterrmsg(db.hdl);

                    MME_LOG(171, "mediacopier", 1630, 0, "Failed, Updating srcfid->copied_fid in library_extra. (qdb error: %s)", e ? e : str_null);
                }
                copyqueue_delete(&db, cqid);
                mediacopier_CopyFid = 0;
                mediacopier_CopySrcMsid = 0;
                if (stat64(dstpath, &st2) != -1) {
                    size = st2.st_size;
                    rc = sql_lock(&db, 3);
                    if (rc != -1) {
                        args[0].idx = 1;
                        args[0].type = 1;
                        args[0].len = 8;
                        args[0].data = &size;
                        args[1].idx = 2;
                        args[1].type = 1;
                        args[1].value = (unsigned)st2.st_mtime;
                        args[1].len = 8;
                        args[1].data = &args[1].value;
                        args[2].idx = 3;
                        args[2].type = 1;
                        args[2].len = 8;
                        args[2].data = &mediacopier_DestFid;
                        args[3].idx = 4;
                        args[3].type = 1;
                        args[3].value = st2.st_ino;
                        args[3].len = 8;
                        args[3].data = &args[3].value;
                        if (option_dynamic_columns)
                            rc = sql_exec(&db, 194, "UPDATE library   SET size=?1,       date_modified=?2,       inode=?4 WHERE fid=?3;", args, 4, NULL);
                        else
                            rc = sql_exec(&db, 194, "UPDATE library   SET size=?1,       date_modified=?2 WHERE fid=?3;", args, 3, NULL);
                    }
                    if (rc != -1) {
                        args[0].idx = 1;
                        args[0].type = 1;
                        args[0].len = 8;
                        args[0].data = &mediacopier_DestFid;
                        rc = sql_exec(&db, 195, "UPDATE folders   SET signature='' WHERE folderid IN       (SELECT folderid          FROM library         WHERE fid=?1         LIMIT 1);", args, 1, NULL);
                    }
                    if (rc == -1) {
                        sql_rollback(&db);
                        MME_LOG(2, "mediacopier", 1680, 0, "Failed to set size = %llu and date_modified = %u for fid %llu ( file = %s )", size, st2.st_mtime, mediacopier_DestFid, dstpath);
                    } else
                        sql_commit(&db);
                } else {
                    MME_LOG(2, "mediacopier", 1686, 0, "Failed to get stat on %s, (%s)", dstpath, strerror(errno));
                }
                ntfy_add_event_copy_info(0, 6, cqid, srcfid, mediacopier_DestFid);
                mediacopier_DestFid = 0;
            } else {
                args[0].idx = 1;
                args[0].type = 1;
                args[0].len = 8;
                args[0].data = &mediacopier_DestFid;
                sql_exec(&db, 196, "UPDATE folders   SET filecount = filecount - 1 WHERE folderid    IN (SELECT folderid          FROM library         WHERE fid=?1         LIMIT 1);", args, 1, NULL);
                sql_exec(&db, 197, "DELETE  FROM library WHERE fid=?1;", args, 1, NULL);
                if (sql_exec(&db, 198, "DELETE  FROM copy_incomplete WHERE fid=?1;", args, 1, NULL) == -1) {
                    char *e = qdb_geterrmsg(db.hdl);

                    MME_LOG(171, "mediacopier", 1722, 0, "Failed, removing from library. (qdb error: %s)", e ? e : str_null);
                }
                ntfy_add_event_copy_info(0, 26, cqid, srcfid, mediacopier_DestFid);
                copyqueue_delete(&db, cqid);
                mediacopier_DestFid = 0;
                mediacopier_CopyFid = 0;
                mediacopier_CopySrcMsid = 0;
                if (copy_cancel) {
                    if (copy_cancel != 2)
                        ntfy_add_event(0, 4, 28, NULL, 0);
                    break;
                }
            }
        }
        qdb_freeresult(res);
        if (copy_cancel) {
            row_last = 0;
            mediacopier_cancel_clear();
        }
    }
    MME_LOG(2, "mediacopier", 1760, 0, "Exiting thread!!");
    mmpl_disconnect(&db);
    return 0;
}
