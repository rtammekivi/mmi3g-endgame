#include "mediacopier.h"
#include <alloca.h>
#include <unistd.h>
#include <limits.h>

int qdb_cell_length(void *res, int row, int col);
void *qdb_getresult(void *hdl);
int sync_file_immediately(void **db, uint64_t msid, const char *filepath, uint64_t *fid);

static int mediacopier_metadata_extract(void *res, int col, char **out) __asm__("FUN_081c3f00");
static int mediacopier_metadata_lookup(void **db, int type, uint64_t id, char **out) __asm__("FUN_081c3fe0");

static int mediacopier_metadata_extract(void *res, int col, char **out)
{
    int len;
    char *p;

    *out = 0;
    len = qdb_cell_length(res, 0, col);
    if (len > 0) {
        if ((*out = malloc(len + 1)) == 0) {
            if (verbose > 0)
                MME_LOG(3, "mediacopier_metadata_extract", 1776, 1, "malloc failed, errno %d", errno);
            return -1;
        }
        p = *out;
        strncpy(p, qdb_cell(res, 0, col), len);
        (*out)[len] = 0;
    }
    return 0;
}

#define str_null ((char *)0x0821ed70)

#define LOOKUP_ERROR(line) do { \
        char *err = qdb_geterrmsg(*db); \
        mme_log(171, "mediacopier_metadata_lookup", line, 0, "Error reading %s from %s table (qdb error: %s)", col, table, err ? err : str_null); \
    } while (0)

static int mediacopier_metadata_lookup(void **db, int type, uint64_t id, char **out)
{
    const char *idcol;
    const char *col;
    const char *table;
    void *res;

    switch (type) {
    case 0:
        idcol = "artist_id";
        col = "artist";
        table = "library_artists";
        break;
    case 1:
        idcol = "album_id";
        col = "album";
        table = "library_albums";
        break;
    case 2:
        idcol = "genre_id";
        col = "genre";
        table = "library_genres";
        break;
    case 3:
        idcol = "composer_id";
        col = "composer";
        table = "library_composers";
        break;
    case 4:
        idcol = "category_id";
        col = "category";
        table = "library_categories";
        break;
    case 5:
        idcol = "language_id";
        col = "language";
        table = "library_languages";
        break;
    default:
        return -1;
    }
    if (qdb_statement(*db, "SELECT %s FROM %s WHERE %s=%lld LIMIT 1;", col, table, idcol, id) == -1) {
        LOOKUP_ERROR(1839);
        return -1;
    }
    if ((res = qdb_getresult(*db)) == 0) {
        LOOKUP_ERROR(1845);
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        qdb_freeresult(res);
        if (verbose > 0)
            MME_LOG(5, "mediacopier_metadata_lookup", 1850, 1, "%s %llu not found in %s", idcol, id, table);
        return -1;
    }
    if (mediacopier_metadata_extract(res, 0, out) == -1) {
        qdb_freeresult(res);
        return -1;
    }
    qdb_freeresult(res);
    return 0;
}

static int mediacopier_freemetadata(struct mediacopier_metadata *md) __asm__("FUN_081c4280");
static int mediacopier_getmetadata(void *db, uint64_t fid, struct mediacopier_metadata *md, char *accurate) __asm__("FUN_081c42e0");

static int mediacopier_freemetadata(struct mediacopier_metadata *md)
{
    int i;

    if (md != 0) {
        for (i = 0; i < 6; i++) {
            int o = i * 4;

            if (*(char **)((char *)md + o) != 0) {
                free(*(char **)((char *)md + o));
                *(char **)((char *)md + o) = 0;
            }
        }
    }
    return 0;
}

static int mediacopier_getmetadata(void *db, uint64_t fid, struct mediacopier_metadata *md, char *accurate)
{
    struct sql_arg arg;
    void *res = 0;
    uint64_t artist_id;
    uint64_t composer_id;
    uint64_t album_id;
    uint64_t genre_id;

    if (db == 0 || md == 0)
        return -1;
    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 199, "SELECT artist_id,composer_id,album_id,genre_id,tracknum,       discnum,year,accurate,title,description  FROM library WHERE fid=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "mediacopier_getmetadata", 1906, 0, "Error reading metadata from library table");
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        qdb_freeresult(res);
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getmetadata", 1912, 1, "fid %llu not found in library", fid);
        return -1;
    }
    artist_id = *(uint64_t *)qdb_cell(res, 0, 0);
    composer_id = *(uint64_t *)qdb_cell(res, 0, 1);
    album_id = *(uint64_t *)qdb_cell(res, 0, 2);
    genre_id = *(uint64_t *)qdb_cell(res, 0, 3);
    md->tracknum = *(short *)qdb_cell(res, 0, 4);
    md->discnum = *(short *)qdb_cell(res, 0, 5);
    md->year = *(short *)qdb_cell(res, 0, 6);
    *accurate = *(char *)qdb_cell(res, 0, 7);
    md->a = 0;
    md->b = 0;
    if (mediacopier_metadata_extract(res, 8, &md->title) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1930, 1, "Error reading title from library table");
    if (mediacopier_metadata_extract(res, 9, &md->description) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1935, 1, "Error reading description from library table");
    qdb_freeresult(res);
    if (mediacopier_metadata_lookup(db, 0, artist_id, &md->artist) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1946, 1, "Error reading artist from library artist table");
    if (mediacopier_metadata_lookup(db, 3, composer_id, &md->composer) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1952, 1, "Error reading composer from library composer table");
    if (mediacopier_metadata_lookup(db, 1, album_id, &md->album) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1958, 1, "Error reading composer from library composer table");
    if (mediacopier_metadata_lookup(db, 2, genre_id, &md->genre) == -1 && verbose > 0)
        MME_LOG(3, "mediacopier_getmetadata", 1964, 1, "Error reading genre from library genre table");
    return 0;
}

struct mediacopier_tag {
    const char *name;
    int len;
    int index;
    const char *def;
    uint64_t value;
    short fmt;
};

static int mediacopier_expand(char *out, int outsize, char *pattern, struct mediacopier_metadata *md, time_t *ts, uint64_t srcfid, int unused, unsigned char dir) __asm__("FUN_081c4620");

static int mediacopier_expand(char *out, int outsize, char *pattern, struct mediacopier_metadata *md, time_t *ts, uint64_t srcfid, int unused, unsigned char dir)
{
    char timestamp[256];
    char datestamp[256];
    char datetime[256];
    char *p = pattern;
    int pos = 0;
    int len = 0;
    struct mediacopier_tag tags[13] = {
        { "$TITLE", 7, 0, "Unknown Title", 0, 0 },
        { "$ARTIST", 8, 1, "Unknown Artist", 0, 0 },
        { "$ALBUM", 7, 3, "Unknown Album", 0, 0 },
        { "$GENRE", 7, 4, "Unknown Genre", 0, 0 },
        { "$COMPOSER", 10, 2, "Unknown Composer", 0, 0 },
        { "$TRACK", 7, -1, "Unknown Track", md->tracknum, 0 },
        { "$0TRACK", 8, -1, "Unknown Track", md->tracknum, 2 },
        { "$DISC", 6, -1, "Unknown Disc", md->discnum, 0 },
        { "$0DISC", 7, -1, "Unknown Disc", md->discnum, 2 },
        { "$YEAR", 6, -1, "Unknown Year", md->year, 0 },
        { "$SRCFID", 8, -1, "Unknown Srcfid", srcfid, 0 },
        { "$TIMESTAMP", 11, -1, timestamp, 0, 0 },
        { "$DATESTAMP", 11, -1, datestamp, 0, 0 },
    };
    char *q;
    int i;
    int found;

    strftime(datestamp, 255, "%Y-%m-%d", localtime(ts));
    strftime(timestamp, 255, "%Hh%Mm%Ss", localtime(ts));
    strftime(datetime, 255, "_%Y-%m-%d_%Hh%Mm%Ss", localtime(ts));
    replace_illegal_char(p, dir);
    if ((q = strchr(pattern, '$')) == 0) {
        if (strlen(pattern) + 1 > outsize)
            return -1;
        strcpy(out, pattern);
        return 0;
    }
    while ((q = strchr(p, '$')) != 0) {
        if (q + pos - p + 1 > outsize)
            return -1;
        strncpy(out + pos, p, q - p);
        pos += q - p;
        out[pos] = 0;
        p = q;
        for (i = 0; i < 13; i++) {
            if (strncmp(p, tags[i].name, tags[i].len - 1) == 0) {
                if (tags[i].index >= 0) {
                    if ((&md->title)[tags[i].index] != 0) {
                        if (pos + strlen((&md->title)[tags[i].index]) + 1 > outsize)
                            return -1;
                        strcpy(out + pos, (&md->title)[tags[i].index]);
                        replace_illegal_char(out + pos, 1);
                        pos += strlen((&md->title)[tags[i].index]);
                    } else {
                        if (pos + strlen(tags[i].def) + 1 > outsize)
                            return -1;
                        strcpy(out + pos, tags[i].def);
                        pos += strlen(tags[i].def);
                    }
                } else if (tags[i].value == 0) {
                    if (pos + strlen(tags[i].def) + 1 > outsize)
                        return -1;
                    strcpy(out + pos, tags[i].def);
                    pos += strlen(tags[i].def);
                } else if (tags[i].fmt == 2) {
                    pos += sprintf(out + pos, "%02lld", tags[i].value);
                } else {
                    pos += sprintf(out + pos, "%lld", tags[i].value);
                }
                out[pos] = 0;
                len = strlen(tags[i].name);
                found = 1;
                break;
            }
            found = 0;
        }
        if (!found) {
            char *next = strchr(p + 1, '$');

            if (next == 0)
                break;
            len = next - p;
            if (len + pos + 1 > outsize)
                return -1;
            strncpy(out + pos, p, len);
            pos += len;
            out[pos] = 0;
        }
        p += len;
    }
    if (pos + strlen(p) + 1 > outsize)
        return -1;
    strcpy(out + pos, p);
    return 0;
}

void mediacopier_dump_metadata(struct mediacopier_metadata *md)
{
    if (md == 0)
        printf("Invalid metadata\n");
    printf("************* metadata *************\n");
    if (md->title != 0)
        printf("title = %s\n", md->title);
    if (md->artist != 0)
        printf("artist = %s\n", md->artist);
    if (md->album != 0)
        printf("album = %s\n", md->album);
    if (md->genre != 0)
        printf("genre = %s\n", md->genre);
    if (md->composer != 0)
        printf("composer = %s\n", md->composer);
    if (md->description != 0)
        printf("description = %s\n", md->description);
    printf("tracknum = %u\n", md->tracknum);
    printf("discnum = %u\n", md->discnum);
    printf("year = %u\n", md->year);
    printf("************* metadata *************\n");
}

struct mediacopier_encodeinfo {
    char *mime;
    int mimelen;
    char *ext;
    int extlen;
    uint64_t bitrate;
};

static int mediacopier_getencodeinfo(void *db, uint64_t id, struct mediacopier_encodeinfo *info) __asm__("FUN_081c4dc0");
static int copyqueue_delete(void *db, uint64_t cqid) __asm__("FUN_081c4fa0");

static int mediacopier_getencodeinfo(void *db, uint64_t id, struct mediacopier_encodeinfo *info)
{
    struct sql_arg arg;
    void *res;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &id;
    if (sql_exec(db, 200, "SELECT mime, extension, bitrate  FROM encodeformats WHERE encodeformatid=?1 LIMIT 1;", &arg, 1, &res) == -1) {
        MME_LOG(2, "mediacopier_getencodeinfo", 2241, 0, "Error reading encodeformats table");
        return -1;
    }
    if (qdb_rows(res) <= 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getencodeinfo", 2248, 1, "Could not read encodeformatid %llu from encodeformat table", id);
        qdb_freeresult(res);
        return -1;
    }
    if (qdb_cell(res, 0, 0) == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getencodeinfo", 2254, 1, "Invalid mime for encodeformatid %llu", id);
        qdb_freeresult(res);
        return -1;
    }
    strncpy(info->mime, qdb_cell(res, 0, 0), info->mimelen);
    info->mime[info->mimelen - 1] = 0;
    if (strcmp(info->mime, "copy") == 0) {
        info->mime = 0;
        info->ext = 0;
    } else if (qdb_cell(res, 0, 1) == 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getencodeinfo", 2270, 1, "Invalid extension for encodeformatid %llu", id);
        qdb_freeresult(res);
        return -1;
    } else {
        strncpy(info->ext, qdb_cell(res, 0, 1), info->extlen);
        info->ext[info->extlen - 1] = 0;
    }
    info->bitrate = *(uint64_t *)qdb_cell(res, 0, 2);
    qdb_freeresult(res);
    return 0;
}

static int copyqueue_delete(void *db, uint64_t cqid)
{
    struct sql_arg arg;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &cqid;
    if (sql_exec(db, 201, "DELETE FROM copyqueue WHERE cqid=?1;", &arg, 1, 0) == -1) {
        MME_LOG(2, "copyqueue_delete", 2297, 0, "Failed, removing cqid=%llu from copyqueue.", cqid);
        return -1;
    }
    return 0;
}

static int mediacopier_build_datacd_path(void *db, char *buf, int size, uint64_t msid, uint64_t fid) __asm__("FUN_081c5020");
static int mediacopier_build_cdda_path(void *db, char *buf, int size, uint64_t msid, uint64_t fid) __asm__("FUN_081c5140");
static int mediacopier_getinputurl(void *db, char *buf, int size, uint64_t msid, uint64_t fid) __asm__("FUN_081c5260");

static int mediacopier_build_datacd_path(void *db, char *buf, int size, uint64_t msid, uint64_t fid)
{
    struct sql_arg args[2];
    void *res;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &fid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &msid;
    if (sql_exec(db, 202, "SELECT mediastores.mountpath || folders.basepath || library.filename AS path  FROM library, mediastores, folders WHERE library.msid = mediastores.msid   AND library.folderid = folders.folderid   AND library.fid = ?1   AND library.msid = ?2;", args, 2, &res) == -1)
        return -1;
    if (qdb_rows(res) <= 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_build_datacd_path", 2328, 1, "Could not build path (msid=%llu, fid=%llu)", msid, fid);
        qdb_freeresult(res);
        return -1;
    }
    memccpy(buf, qdb_cell(res, 0, 0), 0, size);
    buf[size - 1] = 0;
    qdb_freeresult(res);
    return 0;
}

static int mediacopier_build_cdda_path(void *db, char *buf, int size, uint64_t msid, uint64_t fid)
{
    struct sql_arg arg;
    void *res;

    arg.idx = 1;
    arg.type = 1;
    arg.len = 8;
    arg.data = &fid;
    if (sql_exec(db, 203, "SELECT mediastores.mountpath || folders.basepath || library.tracknum AS path  FROM library, folders, mediastores WHERE library.msid = folders.msid   AND library.msid = mediastores.msid   AND library.fid = ?1;", &arg, 1, &res) == -1)
        return -1;
    if (qdb_rows(res) <= 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_build_cdda_path", 2362, 1, "Could not build path (msid=%llu, fid=%llu)", msid, fid);
        qdb_freeresult(res);
        return -1;
    }
    memccpy(buf, qdb_cell(res, 0, 0), 0, size);
    buf[size - 1] = 0;
    qdb_freeresult(res);
    return 0;
}

static int mediacopier_getinputurl(void *db, char *buf, int size, uint64_t msid, uint64_t fid)
{
    int n;

    switch (mmpl_ms_getstoragetype(db, msid)) {
    case 2:
        strcpy(buf, "file://");
        n = strlen(buf);
        if (mediacopier_build_datacd_path(db, buf + n, size - n, msid, fid) == -1)
            return -1;
        break;
    case 1:
        strcpy(buf, "cdda://");
        n = strlen(buf);
        if (mediacopier_build_cdda_path(db, buf + n, size - n, msid, fid) == -1)
            return -1;
        break;
    default:
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getinputurl", 2404, 1, "Unsupported storage type for copying");
        return -1;
    }
    return 0;
}

static int mediacopier_getdstpath(void *db, char *buf, int size, char *name, uint64_t folderid) __asm__("FUN_081c53a0");

static int mediacopier_getdstpath(void *db, char *buf, int size, char *name, uint64_t folderid)
{
    struct sql_arg args[2];
    void *res = 0;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &folderid;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(name);
    args[1].data = name;
    if (sql_exec(db, 204, "SELECT mediastores.mountpath || folders.basepath || ?2 AS path  FROM mediastores, folders WHERE mediastores.msid = folders.msid   AND folders.folderid = ?1", args, 2, &res) == -1)
        return -1;
    if (qdb_rows(res) <= 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getdstpath", 2432, 1, "Could not build dst path (folderid=%llu)", folderid);
        qdb_freeresult(res);
        return -1;
    }
    memccpy(buf, qdb_cell(res, 0, 0), 0, size);
    buf[size - 1] = 0;
    qdb_freeresult(res);
    return 0;
}

uint64_t qdb_last_insert_rowid(void *hdl, void *res);

static uint64_t mediacopier_addlibrary(void **db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid) __asm__("FUN_081c54e0");

static uint64_t mediacopier_addlibrary(void **db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid)
{
    struct sql_arg args[4];
    int rc;

    if (verbose > 4)
        MME_LOG(5, "mediacopier_addlibrary", 2451, 5, "Adding fid with source %llu to library", srcfid);
    rc = sql_lock(db, 3);
    if (rc != -1) {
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
        args[2].len = strlen(name);
        args[2].data = name;
        args[3].idx = 4;
        args[3].type = 1;
        args[3].len = 8;
        args[3].data = &srcfid;
        rc = sql_exec(db, 205, "INSERT  INTO library(msid, folderid, filename, ftype, accurate,               copyright, artist_id, title, album_id,               genre_id, year, size, category_id,                composer_id, discnum, tracknum, description,               date_added, date_modified,               bitrate) SELECT ?1, ?2, ?3, ftype, accurate, copyright, artist_id,       title, album_id, genre_id, year, size, category_id,       composer_id, discnum, tracknum, description,       DATETIME('now'), date_modified, bitrate  FROM library WHERE fid=?4; ", args, 4, 0);
    }
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &srcfid;
        rc = sql_exec(db, 206, "UPDATE library_extra   SET duration=(SELECT duration from library_extra WHERE fid=?1) WHERE fid=last_insert_rowid();", args, 1, 0);
    }
    if (rc != -1) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        rc = sql_exec(db, 207, "UPDATE folders SET filecount=filecount+1 WHERE folderid=?1;", args, 1, 0);
    }
    if (rc != -1)
        rc = sql_exec(db, 208, "INSERT INTO copy_incomplete(fid) VALUES(last_insert_rowid());", 0, 0, 0);
    if (rc == -1) {
        sql_rollback(db);
        MME_LOG(2, "mediacopier_addlibrary", 2497, 0, "Failed adding to library");
        return 0;
    }
    sql_commit(db);
    return qdb_last_insert_rowid(*db, 0);
}

static int mediacopier_updatelibrary(void **db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid, uint64_t dstfid) __asm__("FUN_081c56c0");

static int mediacopier_updatelibrary(void **db, uint64_t msid, char *name, uint64_t folderid, uint64_t srcfid, uint64_t dstfid)
{
    struct sql_arg args[2];

    if (verbose > 4)
        MME_LOG(5, "mediacopier_updatelibrary", 2514, 5, "Updating copied fid %llu with source fid %llu", dstfid, srcfid);
    if (sql_lock(db, 3) == -1)
        return -1;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &srcfid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &dstfid;
    if (sql_exec(db, 209, "UPDATE library   SET ftype=(SELECT ftype FROM library where fid=?1),       accurate=(SELECT accurate FROM library where fid=?1),       copyright=(SELECT copyright FROM library where fid=?1),       artist_id=(SELECT artist_id FROM library where fid=?1),       title=(SELECT title FROM library where fid=?1),       album_id=(SELECT album_id FROM library where fid=?1),       genre_id=(SELECT genre_id FROM library where fid=?1),       year=(SELECT year FROM library where fid=?1),       size=(SELECT size FROM library where fid=?1),       category_id=(SELECT category_id FROM library where fid=?1),       composer_id=(SELECT composer_id FROM library where fid=?1),       discnum=(SELECT discnum FROM library where fid=?1),       tracknum=(SELECT tracknum FROM library where fid=?1),       description=(SELECT description FROM library where fid=?1),       date_added=(DATETIME('now')),       date_modified=(SELECT date_modified FROM library where fid=?1),       bitrate=(SELECT bitrate FROM library where fid=?1) WHERE fid=?2;", args, 2, 0) == -1) {
        MME_LOG(2, "mediacopier_updatelibrary", 2548, 0, "Could not update library table for fid=%llu", dstfid);
        sql_rollback(db);
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &srcfid;
    if (sql_exec(db, 210, "UPDATE library_extra   SET duration=(SELECT duration from library_extra WHERE fid=?1) WHERE fid=?2;", args, 2, 0) == -1) {
        MME_LOG(2, "mediacopier_updatelibrary", 2562, 0, "Could not update library_extra table for fid=%llu", dstfid);
        sql_rollback(db);
        return -1;
    }
    if (sql_exec(db, 211, "INSERT INTO copy_incomplete(fid) VALUES(?2);", args, 2, 0) == -1) {
        MME_LOG(2, "mediacopier_updatelibrary", 2573, 0, "Could not add to copy_incomplete table for fid=%llu", dstfid);
        sql_rollback(db);
        return -1;
    }
    if (sql_commit(db) == -1) {
        MME_LOG(2, "mediacopier_updatelibrary", 2581, 0, "Could not commit for fid=%llu", dstfid);
        sql_rollback(db);
        return -1;
    }
    return dstfid;
}

static void mediacopier_copyerror(void *db, int code, uint64_t cqid, uint64_t fid, char remove) __asm__("FUN_081c5a20");

int mediacopier_cleanup_incomplete(void *db)
{
    void *res;
    int rc;
    int i;

    pthread_mutex_lock(&mutex);
    if (copy_progress == 1) {
        pthread_mutex_unlock(&mutex);
        MME_LOG(2, "mediacopier_cleanup_incomplete", 2604, 0, "Cannot cleanup incomplete files while ripping is enabled");
        errno = EBUSY;
        return -1;
    }
    if (sql_exec(db, 212, "SELECT library.fid,       mediastores.mountpath || '/' || folders.basepath || '/' || library.filename AS filename  FROM library, mediastores, folders, copy_incomplete WHERE copy_incomplete.fid = library.fid   AND library.msid        = mediastores.msid   AND folders.folderid    = library.folderid   AND mediastores.active  = 1", 0, 0, &res) == -1) {
        MME_LOG(2, "mediacopier_cleanup_incomplete", 2619, 0, "Could not cleanup incomplete rips");
        pthread_mutex_unlock(&mutex);
        return -1;
    }
    rc = sql_lock(db, 4);
    if (rc == -1) {
        qdb_freeresult(res);
        pthread_mutex_unlock(&mutex);
        return -1;
    }
    for (i = 0; i < qdb_rows(res); i++) {
        uint64_t *fid = qdb_cell(res, i, 0);

        mediacopier_delete_incomplete(db, 1, *fid, qdb_cell(res, i, 1));
    }
    qdb_freeresult(res);
    sql_commit(db);
    pthread_mutex_unlock(&mutex);
    return 0;
}

static void mediacopier_copyerror(void *db, int code, uint64_t cqid, uint64_t fid, char remove)
{
    mediacopier_copy_progress_set(2);
    if (code != 0)
        ntfy_add_event_copy_error(0, code, cqid, fid);
    if (remove) {
        if (verbose > 2)
            MME_LOG(5, "mediacopier_copyerror", 2653, 3, "Removing cquid=%llu from copy queue", cqid);
        copyqueue_delete(db, cqid);
    }
}

int updatenowplaying_find_current_fid(void **db, uint64_t msid, char *mountpath, uint64_t *fid)
{
    char linkpath[4000];
    char resolved[4000];
    char *link;
    int size;
    int len;
    int n;
    int *ep;
    const char *fn = "updatenowplaying_find_current_fid";

    size = strlen(mountpath) + 20;
    link = alloca(size);
    if (link == 0) {
        MME_LOG(1, "updatenowplaying_find_current_fid", 41, 0, "Could not allocate memory for path calculation");
        return -1;
    }
    strcpy(link, mountpath);
    strcat(link, "/.FS_info./current");
    strcpy(linkpath, mountpath);
    strcat(linkpath, "/.FS_info./");
    len = strlen(linkpath);
    n = readlink(link, linkpath + len, sizeof linkpath - 1 - len);
    if (n <= 2 || strncmp(linkpath + len, "../", 3) != 0)
        return -1;
    linkpath[n + len] = 0;
    if (realpath(linkpath, resolved) == 0) {
        ep = &errno;
        MME_LOG(2, fn, 71, 0, "Could not resolve link to current file. linkpath='%s', errno=%d", linkpath, size = *ep);
        return -1;
    }
    n = strlen(mountpath);
    return sync_file_immediately(db, msid, resolved + n, fid);
}
