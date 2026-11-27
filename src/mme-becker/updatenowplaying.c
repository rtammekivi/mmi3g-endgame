#include "mmeint.h"

struct md {
    uint64_t ftype;
    uint64_t f8;
    uint64_t f16;
    uint64_t copyright;
    uint64_t f32;
    uint64_t year;
    uint64_t discnum;
    uint64_t f56;
    uint64_t tracknum;
    uint64_t bitrate;
    uint64_t f80;
    uint64_t num_channels;
    uint64_t samplerate;
    uint64_t f104;
    char title[1024];
    char artist[1024];
    char album[1024];
    char genre[1024];
    char composer[1024];
    char description[1024];
};

struct mds_plugin {
    int pad[5];
    int (*get_metadata)(void *db, struct md *md, const char *path);
};

char *qdb_geterrmsg(void *hdl);
int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_mprintf(const char *fmt, ...);
int mme_util_getLowerCaseExtension(char *ext, const char *path, int size);
int browse_getpath(void *db, uint64_t bid, char *path, int size);
void *getMssPlugin(const char *name);
struct mds_plugin *getMdsPlugin(void *db, void *mss, int type, char *ext, uint64_t msid, int flags);

static int updatenowplaying_browse(void **db, uint64_t ccid, int flags, uint64_t bid) __asm__("FUN_081c5d60");

static int updatenowplaying_library(void **db, uint64_t ccid, uint64_t fid) __asm__("FUN_081c5ca0");

static int updatenowplaying_library(void **db, uint64_t ccid, uint64_t fid)
{
    struct sql_arg args[2];
    char *err;

    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &fid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &ccid;
    if (sql_exec(db, 117, "UPDATE nowplaying    SET fid=?1,       msid=(SELECT msid FROM library WHERE fid=?1),        ftype=(SELECT ftype FROM library WHERE fid=?1),        copyright=(SELECT copyright FROM library WHERE fid=?1),        year=(SELECT year FROM library WHERE fid=?1),        size=(SELECT size FROM library WHERE fid=?1),        discnum=(SELECT discnum FROM library WHERE fid=?1),        tracknum=(SELECT tracknum FROM library WHERE fid=?1),        bitrate=(SELECT bitrate FROM library WHERE fid=?1),        samplerate=(SELECT samplerate FROM library WHERE fid=?1),        num_channels=(SELECT num_channels FROM library WHERE fid=?1),        artist=(SELECT artist FROM library INNER JOIN library_artists ON library_artists.artist_id = library.artist_id WHERE fid=?1),        album=(SELECT album FROM library INNER JOIN library_albums ON library_albums.album_id = library.album_id WHERE fid=?1),        title=(SELECT title FROM library WHERE fid=?1),        genre=(SELECT genre FROM library INNER JOIN library_genres ON library_genres.genre_id = library.genre_id WHERE fid=?1),        composer=(SELECT composer FROM library INNER JOIN library_composers ON library_composers.composer_id = library.composer_id WHERE fid=?1),        category=(SELECT category FROM library INNER JOIN library_categories ON library_categories.category_id = library.category_id WHERE fid=?1),        description=(SELECT description FROM library WHERE fid=?1),        copied_fid=(SELECT copied_fid FROM library_extra WHERE fid=?1),        filename=(SELECT filename FROM library WHERE fid=?1)  WHERE ccid=?2;", args, 2, 0) == -1) {
        err = qdb_geterrmsg(*db);
        MME_LOG(171, "updatenowplaying_library", 116, 0, "Could not update nowplaying table (qdb error: %s)", err ? err : "null");
        return -1;
    }
    return 0;
}

#define QDB_ERROR(line, fmt, args...) do { \
        char *err = qdb_geterrmsg(*db); \
        mme_log(171, "updatenowplaying_browse", line, 0, fmt, ##args, err ? err : "null"); \
    } while (0)

static int updatenowplaying_browse(void **db, uint64_t ccid, int flags, uint64_t bid)
{
    struct md md;
    char ext[8];
    char path[4000];
    char fullpath[4000];
    char mountpath[4000];
    char name[256];
    char infoxml[4000];
    uint64_t msid;
    void *res;
    void *mss;
    struct mds_plugin *mds;
    int type;
    char *title;
    char *artist;
    char *album;
    char *genre;
    char *composer;
    char *description;
    int rc;

    if (browse_getpath(db, bid, path, sizeof path) == -1) {
        MME_LOG(2, "updatenowplaying_browse", 142, 0, "Could not update the now playing table for bid=%lld", bid);
        return -1;
    }
    if (qdb_statement(*db, "SELECT mediastores.storage_type, mediastores.mountpath, mediastores.msid, mediastores.mssname FROM mediastores  INNER JOIN browse ON browse.msid = mediastores.msid  WHERE browse.bid=%lld;", bid) == -1) {
        QDB_ERROR(152, "Could not get storage type (qdb error: %s)");
        return -1;
    }
    res = qdb_getresult(*db);
    if (res == 0) {
        QDB_ERROR(157, "Could not get storage type (qdb error: %s)");
        return -1;
    }
    if (qdb_rows(res) != 1) {
        MME_LOG(2, "updatenowplaying_browse", 161, 0, "Could not get storage type");
        qdb_freeresult(res);
        return -1;
    }
    type = *(int *)qdb_cell(res, 0, 0);
    strncpy(mountpath, qdb_cell(res, 0, 1), sizeof mountpath);
    sprintf(fullpath, "%s/%s", (char *)qdb_cell(res, 0, 1), path);
    msid = *(uint64_t *)qdb_cell(res, 0, 2);
    mss = getMssPlugin(qdb_cell(res, 0, 3));
    qdb_freeresult(res);
    if (mss == 0) {
        MME_LOG(1, "updatenowplaying_browse", 173, 0, "Could not get mss for msid %llu", msid);
        return -1;
    }
    memset(&md, 0, sizeof md);
    if (type == 8) {
        mds = getMdsPlugin(db, mss, type, 0, msid, 0);
        if (mds == 0) {
            MME_LOG(2, "updatenowplaying_browse", 187, 0, "Could not get plugin");
            return -1;
        }
        sprintf(infoxml, "%s/.FS_info./info.xml", mountpath);
        if (mds->get_metadata == 0) {
            MME_LOG(2, "updatenowplaying_browse", 193, 0, "Could not get file's metadata");
            return -1;
        }
        if (mds->get_metadata(db, &md, infoxml) == -1) {
            MME_LOG(2, "updatenowplaying_browse", 198, 0, "Could not get file's metadata");
            return -1;
        }
    } else {
        mme_util_getLowerCaseExtension(ext, path, 5);
        mds = getMdsPlugin(db, mss, type, ext, msid, 0);
        if (mds == 0) {
            MME_LOG(2, "updatenowplaying_browse", 206, 0, "Could not get plugin");
            return -1;
        }
        if (mds->get_metadata == 0) {
            MME_LOG(2, "updatenowplaying_browse", 211, 0, "Could not get file's metadata");
            return -1;
        }
        if (mds->get_metadata(db, &md, fullpath) == -1) {
            MME_LOG(2, "updatenowplaying_browse", 216, 0, "Could not get file's metadata");
            return -1;
        }
    }
    if ((flags & 1) == 0 && md.title[0] != 0) {
        strncpy(name, md.title, sizeof name - 1);
        name[sizeof name - 1] = 0;
        if (qdb_statement(*db, "UPDATE browse   SET name='%q' WHERE bid=%llu;", name, bid) == -1) {
            QDB_ERROR(248, "Error updating name in browse table for browse ID %llu: (qdb error: %s)", bid);
        }
    }
    if (md.title[0] != 0)
        title = qdb_mprintf("'%q'", md.title);
    else
        title = qdb_mprintf("(SELECT name FROM browse WHERE bid=%lld)", bid);
    if (title == 0) {
        MME_LOG(2, "updatenowplaying_browse", 261, 0, "Could not allocate memory");
        return -1;
    }
    if (md.artist[0] != 0)
        artist = qdb_mprintf("'%q'", md.artist);
    else
        artist = qdb_mprintf("(SELECT unknown_artist FROM languages WHERE active=1)");
    if (artist == 0) {
        MME_LOG(2, "updatenowplaying_browse", 273, 0, "Could not allocate memory");
        free(title);
        return -1;
    }
    if (md.album[0] != 0)
        album = qdb_mprintf("'%q'", md.album);
    else
        album = qdb_mprintf("(SELECT unknown_album FROM languages WHERE active=1)");
    if (album == 0) {
        MME_LOG(2, "updatenowplaying_browse", 286, 0, "Could not allocate memory");
        free(title);
        free(artist);
        return -1;
    }
    if (md.genre[0] != 0)
        genre = qdb_mprintf("'%q'", md.genre);
    else
        genre = qdb_mprintf("(SELECT unknown_genre FROM languages WHERE active=1)");
    if (genre == 0) {
        MME_LOG(2, "updatenowplaying_browse", 300, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        return -1;
    }
    if (md.composer[0] != 0)
        composer = qdb_mprintf("'%q'", md.composer);
    else
        composer = qdb_mprintf("(SELECT unknown_composer FROM languages WHERE active=1)");
    if (composer == 0) {
        MME_LOG(2, "updatenowplaying_browse", 315, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        free(genre);
        return -1;
    }
    if (md.description[0] != 0)
        description = qdb_mprintf("'%q'", md.description);
    else
        description = qdb_mprintf("''");
    if (description == 0) {
        MME_LOG(2, "updatenowplaying_browse", 329, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        free(genre);
        free(composer);
        return -1;
    }
    rc = qdb_statement(*db, "UPDATE nowplaying SET fid=0, msid=%lld, ftype=%lld, copyright=%lld, year=%lld, discnum=%lld, tracknum=%lld, samplerate=%lld, bitrate=%lld, num_channels=%lld, filename='%q', title=%s, genre=%s, artist=%s, album=%s, composer=%s, description=%s WHERE ccid=%lld;", msid, md.ftype, md.copyright, md.year, md.discnum, md.tracknum, md.samplerate, md.bitrate, md.num_channels, path, title, genre, artist, album, composer, description, ccid);
    free(title);
    free(genre);
    free(artist);
    free(album);
    free(composer);
    free(description);
    do {
        if (rc == -1) {
            char *err = qdb_geterrmsg(*db);

            mme_log(171, "updatenowplaying_browse", 380, 0, "Could not update nowplaying table (qdb error: %s)", err ? err : "null");
            return -1;
        }
    } while (0);
    return 0;
}

#define SQL_ARG(arg, i, t, l, d) { \
        struct sql_arg *a_ = (arg); \
        a_->idx = (i); \
        a_->type = (t); \
        a_->len = (l); \
        a_->data = (d); \
    }

int updatenowplaying_metadata(void *db, uint64_t ccid, struct md *md)
{
    struct sql_arg args[13];

    SQL_ARG(&args[0], 1, 1, 8, &md->year);
    SQL_ARG(&args[1], 2, 1, 8, &md->discnum);
    SQL_ARG(&args[2], 3, 1, 8, &md->tracknum);
    SQL_ARG(&args[3], 4, 6, 0, 0);
    SQL_ARG(&args[4], 5, 6, 0, 0);
    SQL_ARG(&args[5], 6, 6, 0, 0);
    SQL_ARG(&args[6], 7, 6, 0, 0);
    SQL_ARG(&args[7], 8, 6, 0, 0);
    SQL_ARG(&args[8], 9, 6, 0, 0);
    if (md->title[0] != 0)
        SQL_ARG(&args[3], 4, 3, strlen(md->title), md->title);
    if (md->genre[0] != 0)
        SQL_ARG(&args[4], 5, 3, strlen(md->genre), md->genre);
    if (md->artist[0] != 0)
        SQL_ARG(&args[5], 6, 3, strlen(md->artist), md->artist);
    if (md->album[0] != 0)
        SQL_ARG(&args[6], 7, 3, strlen(md->album), md->album);
    if (md->composer[0] != 0)
        SQL_ARG(&args[7], 8, 3, strlen(md->composer), md->composer);
    if (md->description[0] != 0)
        SQL_ARG(&args[8], 9, 3, strlen(md->description), md->description);
    SQL_ARG(&args[9], 10, 1, 8, &ccid);
    SQL_ARG(&args[10], 11, 1, 8, &md->bitrate);
    SQL_ARG(&args[11], 12, 1, 8, &md->samplerate);
    SQL_ARG(&args[12], 13, 1, 8, &md->num_channels);
    return sql_exec(db, 156, "UPDATE nowplaying   SET year=?1,       discnum=?2,       tracknum=?3,       samplerate=?12,       bitrate=?11,       num_channels=?13,       title=coalesce(?4,(SELECT title FROM nowplaying WHERE ccid=?10)),       genre=coalesce(?5,(SELECT genre FROM library_genres WHERE genre_id=1)),       artist=coalesce(?6,(SELECT artist FROM library_artists WHERE artist_id=1)),       album=coalesce(?7,(SELECT album FROM library_albums WHERE album_id=1)),       composer=coalesce(?8,(SELECT composer FROM library_composers WHERE composer_id=1)),       description=coalesce(?9,(SELECT description FROM nowplaying where ccid=?10)) WHERE ccid=?10;", args, 13, 0);
}

int sync_fid_get_metadata(void *db, uint64_t fid, struct md *md, uint64_t *msid);

static int updatenowplaying_dynamic(void *db, uint64_t ccid, uint64_t fid) __asm__("FUN_081c6840");

static int updatenowplaying_dynamic(void *db, uint64_t ccid, uint64_t fid)
{
    struct md md;
    struct sql_arg args[16];
    uint64_t msid;
    char *title;
    char *artist;
    char *album;
    char *genre;
    char *composer;
    char *description;
    int rc;

    memset(&md, 0, sizeof md);
    rc = sync_fid_get_metadata(db, fid, &md, &msid);
    if (rc == -1)
        return rc;
    title = 0;
    if (md.title[0] != 0)
        title = strdup(md.title);
    if (md.artist[0] != 0)
        artist = qdb_mprintf("'%q'", md.artist);
    else
        artist = qdb_mprintf("(SELECT unknown_artist FROM languages WHERE active=1)");
    if (artist == 0) {
        MME_LOG(2, "updatenowplaying_dynamic", 480, 0, "Could not allocate memory");
        free(title);
        return -1;
    }
    if (md.album[0] != 0)
        album = qdb_mprintf("'%q'", md.album);
    else
        album = qdb_mprintf("(SELECT unknown_album FROM languages WHERE active=1)");
    if (album == 0) {
        MME_LOG(2, "updatenowplaying_dynamic", 493, 0, "Could not allocate memory");
        free(title);
        free(artist);
        return -1;
    }
    if (md.genre[0] != 0)
        genre = qdb_mprintf("'%q'", md.genre);
    else
        genre = qdb_mprintf("(SELECT unknown_genre FROM languages WHERE active=1)");
    if (genre == 0) {
        MME_LOG(2, "updatenowplaying_dynamic", 507, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        return -1;
    }
    if (md.composer[0] != 0)
        composer = qdb_mprintf("'%q'", md.composer);
    else
        composer = qdb_mprintf("(SELECT unknown_composer FROM languages WHERE active=1)");
    if (composer == 0) {
        MME_LOG(2, "updatenowplaying_dynamic", 522, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        free(genre);
        return -1;
    }
    if (md.description[0] != 0)
        description = qdb_mprintf("'%q'", md.description);
    else
        description = qdb_mprintf("''");
    if (description == 0) {
        MME_LOG(2, "updatenowplaying_dynamic", 536, 0, "Could not allocate memory");
        free(title);
        free(artist);
        free(album);
        free(genre);
        free(composer);
        return -1;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &md.ftype;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = &md.copyright;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].len = 8;
    args[3].data = &md.year;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].len = 8;
    args[4].data = &md.discnum;
    args[5].idx = 6;
    args[5].type = 1;
    args[5].len = 8;
    args[5].data = &md.tracknum;
    args[6].idx = 7;
    args[6].type = 1;
    args[6].len = 8;
    args[6].data = &md.samplerate;
    args[7].idx = 8;
    args[7].type = 1;
    args[7].len = 8;
    args[7].data = &md.bitrate;
    args[8].idx = 9;
    args[8].type = 1;
    args[8].len = 8;
    args[8].data = &md.num_channels;
    do {
        if (title != 0) {
            args[9].idx = 10;
            args[9].type = 3;
            args[9].len = strlen(title);
            args[9].data = title;
        } else {
            args[9].idx = 10;
            args[9].type = 6;
            args[9].len = 0;
            args[9].data = 0;
        }
    } while (0);
    args[10].idx = 11;
    args[10].type = 3;
    args[10].len = strlen(genre);
    args[10].data = genre;
    args[11].idx = 12;
    args[11].type = 3;
    args[11].len = strlen(artist);
    args[11].data = artist;
    args[12].idx = 13;
    args[12].type = 3;
    args[12].len = strlen(album);
    args[12].data = album;
    args[13].idx = 14;
    args[13].type = 3;
    args[13].len = strlen(composer);
    args[13].data = composer;
    args[14].idx = 15;
    args[14].type = 3;
    args[14].len = strlen(description);
    args[14].data = description;
    args[15].idx = 16;
    args[15].type = 1;
    args[15].len = 8;
    args[15].data = &ccid;
    rc = sql_exec(db, 157, "UPDATE nowplaying    SET fid=0,       msid=?1,        ftype=?2,        copyright=?3,        year=?4,        discnum=?5,        tracknum=?6,        samplerate=?7,        bitrate=?8,        num_channels=?9,        filename='',        title=?10,        genre=?11,        artist=?12,        album=?13,        composer=?14,        description=?15  WHERE ccid=?16;", args, 16, 0);
    free(title);
    free(genre);
    free(artist);
    free(album);
    free(composer);
    free(description);
    if (rc == -1)
        return -1;
    return 0;
}

int updatenowplaying(void *db, uint64_t ccid, uint64_t id, int playmode, int flags)
{
    int rc;

    if (playmode == 0) {
        if (flags & 1)
            rc = updatenowplaying_dynamic(db, ccid, id);
        else
            rc = updatenowplaying_library(db, ccid, id);
    } else if (playmode == 1) {
        rc = updatenowplaying_browse(db, ccid, flags, id);
    } else {
        MME_LOG(2, "updatenowplaying", 614, 0, "Unknown playmode");
        return -1;
    }
    return rc;
}
