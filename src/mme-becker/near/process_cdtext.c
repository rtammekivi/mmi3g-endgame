#include <alloca.h>
#include <fcntl.h>
#include <unistd.h>
#include <devctl.h>
#include "mmeint.h"

#define cdtext_rating (*(int *)0x08228164)
#define cdtext_genres ((char **)0x08228168)
#define DCMD_CAM_CDROM_TEXT 0x51f20c41

int conf_get_int_from_element_attr(void *e, const char *name, const char *attr, int *value, int def);
int process_cdtext(struct sync_ctx *c, int query);

int cdtext_init(void)
{
    void *e;

    if (verbose > 1)
        mme_log(5, "cdtext_init", 26, 2, "Initializing MDS 'cdtext'.");
    if ((e = conf_get_element("Database/Synchronization/MDS")) != 0)
        conf_get_int_from_element_attr(e, "cdtext", "rating", &cdtext_rating, 80);
    return 1;
}

int cdtext_getRating(void *db, void *mss, int type, uint64_t msid)
{
    struct sync_ctx c;
    int rating = 0;

    if (cdtext_rating == 0)
        return 0;
    if (type == 1) {
        c.db = db;
        c.mountpath = 0;
        c.msid = msid;
        c.storagetype = 1;
        c.thread = 0;
        if (process_cdtext(&c, 1) == 0)
            rating = cdtext_rating;
    }
    return rating;
}

int cdtext_updateMediastoreMetaData(struct sync_ctx *c)
{
    return process_cdtext(c, 0);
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

struct cdtext_trackinfo {
    int first;
    unsigned ntracks;
    int start[100];
    int length[100];
    char pad[800];
};

struct cdtext_pack {
    unsigned char type;
    unsigned char track;
    unsigned char seq;
    unsigned char flags;
    char text[12];
    unsigned char crc[2];
};

struct cdtext {
    unsigned short len;
    unsigned char res[2];
    struct cdtext_pack pack[255];
};

struct cdtext_thread {
    char pad[16];
    uint64_t stamp;
    char pad24[0x1f5c - 24];
    int status;
};

int audiocd_trackinfo_get(const char *path, struct cdtext_trackinfo *ti, void *toc);
int audiocd_check_dts(const char *path);
int convert_to_utf8(const char *in, char *out, unsigned short inlen, unsigned short outlen, const char *hint);
uint64_t mmpl_lib_lookupField(void *db, int field, const char *value);
int sql_lock(void *db, int mode);
int sql_commit(void *db);
int sql_rollback(void *db);
int mmpl_audiocd_getfolderid(void *db, uint64_t msid, uint64_t *folderid, int *filecount);
int mmpl_audiocd_updatefilecnt(void *db, uint64_t folderid, int count);
int mmpl_audiocd_updatetrk(void *db, uint64_t msid, int trk, struct cd_metadata md, const char *mdtitle, int duration, int size, int accurate, int dts, int *notify, uint64_t time, int id, uint64_t folderid, int *filecnt, int count);
int qdb_rows(void *res);
int qdb_freeresult(void *res);
void *qdb_cell(void *res, int row, int col);

int process_cdtext(struct sync_ctx *c, int query)
{
    struct sql_arg args[2];
    short *idx[15];
    char *str[15];
    struct cdtext_trackinfo ti;
    void *res;
    uint64_t folderid;
    int count;
    int flag;
    int filecnt;
    int fd;
    uint64_t album;
    uint64_t artist;
    uint64_t genre;
    int n;
    int step;
    int trk;
    unsigned curtype;
    short *offs;
    char *tstart;
    char *tend;
    char *pos;
    struct cdtext *buf;
    char *utf8;
    uint64_t stamp;
    void *db;
    char *mountpath;
    int rc;
    int dts;
    int i;
    int pk;
    unsigned t;
    int j;
    int k;
    int r;
    int first;
    unsigned track;
    unsigned dbcs;
    char *s;
    char *g;
    char *p;

    fd = -1;
    curtype = 127;
    buf = NULL;
    utf8 = NULL;
    stamp = 0;
    db = c->db;
    mountpath = (char *)c->mountpath;
    rc = 4;
    folderid = 0;
    count = 0;
    filecnt = 0;
    first = 0;
    if (c->thread && sync_thread_is_cancelled(c->thread))
        return 5;
    if (c->thread)
        stamp = ((struct cdtext_thread *)c->thread)->stamp;
    for (i = 0; i < 15; i++)
        idx[i] = NULL;
    if (mountpath == NULL) {
        mountpath = alloca(256);
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = c;
        if (sql_exec(db, 0x102, "SELECT mountpath FROM mediastores WHERE msid=?1 AND identifier NOTNULL LIMIT 1;", args, 1, &res) == -1) {
            mme_log(2, "process_cdtext", 175, 0, "Error getting info for media store %llu: no result:", c->msid);
            goto out;
        }
        if (qdb_rows(res) != 1) {
            mme_log(2, "process_cdtext", 180, 0, "Error getting info for media store %llu: no rows.", c->msid);
            qdb_freeresult(res);
            goto out;
        }
        memccpy(mountpath, qdb_cell(res, 0, 0), 0, 256);
        qdb_freeresult(res);
    }
    if ((buf = malloc(sizeof(*buf))) == NULL)
        goto out;
    if ((utf8 = malloc(0x2ee1)) == NULL)
        goto out;
    if (audiocd_trackinfo_get(mountpath, &ti, 0) == -1)
        goto fail;
    if ((fd = open(mountpath, O_RDONLY)) == -1) {
        mme_log(2, "process_cdtext", 203, 0, "CD-TEXT: Could not open: %s, (%s)", mountpath, strerror(errno));
        goto out;
    }
    if (ti.first > 100)
        goto out;
    memset(buf, 0, sizeof(*buf));
    if ((r = devctl(fd, DCMD_CAM_CDROM_TEXT, buf, sizeof(*buf), NULL)) != 0) {
        mme_log(2, "process_cdtext", 215, 0, "devctl(DCMD_CAM_CDROM_TEXT) status=%d (%s)", r, strerror(r));
        goto out;
    }
    if (buf->len == 0 || buf->len > 255)
        goto out;
    if (query) {
        rc = 0;
        goto out;
    }
    n = 0;
    tstart = NULL;
    tend = NULL;
    offs = NULL;
    pos = NULL;
    for (pk = 0; pk < buf->len; pk++) {
        if (c->thread && sync_thread_is_cancelled(c->thread)) {
            rc = 5;
            goto out;
        }
        if ((buf->pack[pk].flags & 0x70) >> 4)
            break;
        if (buf->pack[pk].type > 0x87 && buf->pack[pk].type != 0x8e)
            continue;
        if (buf->pack[pk].seq != pk - first || buf->pack[pk].type < curtype)
            break;
        if (buf->pack[pk].type != curtype) {
            if (pos && n)
                goto out;
            if ((offs = malloc(0x1068)) == NULL)
                break;
            tstart = (char *)offs + 0xc8;
            tend = tstart + 0xfa0;
            for (j = 0; j < 100; j++)
                offs[j] = -1;
            n = 0;
            pos = tstart;
            curtype = buf->pack[pk].type;
            idx[curtype - 0x80] = offs;
            str[curtype - 0x80] = pos;
        }
        s = buf->pack[pk].text;
        track = buf->pack[pk].track;
        if (n == 0) {
            for (j = 0; s[j] == 0; )
                if (++j > 11)
                    break;
            if (j == 12)
                continue;
        }
        dbcs = buf->pack[pk].flags >> 7;
        step = dbcs + 1;
        for (j = 0; j < 12; j += step) {
            if (n == 0) {
                offs[track] = pos - tstart;
                if (s[j] == '\t' && (!dbcs || s[j + 1] == '\t')) {
                    k = offs[track - 1];
                    r = offs[track] - k;
                    if (pos + r >= tend)
                        goto out;
                    memcpy(pos, tstart + k, r);
                    pos += r;
                    continue;
                }
            }
            if (dbcs ? pos + n + 1 >= tend : pos + n >= tend)
                goto out;
            pos[n++] = s[j];
            if (dbcs)
                pos[n++] = s[j + 1];
            if ((curtype != 0x87 || ((j != 0 || dbcs) && j != 1)) && s[j] == 0 && (!dbcs || s[j + 1] == 0)) {
                pos += n;
                n = 0;
                track++;
                while (step + j <= 11 && s[step + j] == 0 && (!dbcs || s[j + 3] == 0)) {
                    j += step;
                    track++;
                }
            }
        }
        if (n > 159)
            n = 160 - step;
    }
    if (pos && n)
        goto out;
    rc = 0;
    album = 1;
    if (idx[0] && idx[0][0] != -1) {
        s = str[0] + idx[0][0];
        if (convert_to_utf8(s, utf8, strlen(s), 0x2ee1, "iso8859-1") != -1)
            s = utf8;
        else if (verbose > 0)
            mme_log(3, "process_cdtext", 412, 1, "CD-TEXT: Error converting album string to UTF8");
        album = mmpl_lib_lookupField(db, 1, s);
        if (*s) {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].len = 8;
            args[0].data = c;
            args[1].idx = 2;
            args[1].type = 3;
            args[1].len = strlen(s);
            args[1].data = s;
            if (sql_exec(db, 0x103, "UPDATE mediastores   SET name=?2 WHERE msid=?1;", args, 2, 0) == -1)
                goto fail2;
        }
    }
    if (c->thread && sync_thread_is_cancelled(c->thread))
        rc = 5;
    if (rc)
        goto out;
    flag = 1;
    artist = 1;
    genre = 1;
    dts = audiocd_check_dts(mountpath);
    if ((r = sql_lock(db, 3)) < 0) {
        mme_log(2, "process_cdtext", 456, 0, "CD-TEXT: Could not lock DB: %s, (%s)", mountpath, strerror(errno));
        goto fail;
    }
    if (mmpl_audiocd_getfolderid(db, c->msid, &folderid, &count) == -1)
        goto fail2;
    trk = 1;
    for (t = 1; t <= ti.ntracks; t++) {
        if (c->thread && sync_thread_is_cancelled(c->thread)) {
            if ((r = mmpl_audiocd_updatefilecnt(db, folderid, filecnt)) < 0) {
                mme_log(2, "process_cdtext", 477, 0, "CD-TEXT: Could not update filecount: %s, (%s)", mountpath, strerror(errno));
                sql_rollback(db);
                rc = 6;
            } else {
                if ((r = sql_commit(db)) < 0) {
                    mme_log(2, "process_cdtext", 485, 0, "CD-TEXT: Could not commit DB: %s, (%s)", mountpath, strerror(errno));
                    sql_rollback(db);
                }
                rc = 5;
            }
            goto out;
        }
        if (idx[1]) {
            k = t;
            if (idx[1][t] == -1 || str[1][idx[1][t]] == 0) {
                k = 0;
                if (idx[1][0] == -1)
                    k = -1;
            }
            if (k != -1) {
                s = str[1] + idx[1][k];
                if (convert_to_utf8(s, utf8, strlen(s), 0x2ee1, "iso8859-1") != -1)
                    s = utf8;
                else if (verbose > 0)
                    mme_log(3, "process_cdtext", 513, 1, "CD-TEXT: Error converting artist string to UTF8");
                artist = mmpl_lib_lookupField(db, 0, s);
            }
        }
        g = "Unknown Genre";
        if (idx[7]) {
            k = t;
            if (idx[7][t] == -1) {
                k = 0;
                if (idx[7][0] == -1)
                    k = -1;
            }
            if (k != -1) {
                p = str[7] + idx[7][k];
                if (p[2] == 0 && p[0] == 0 && p[1] > 1 && p[1] < 29)
                    g = cdtext_genres[p[1] - 2];
                else if (p[2] != 0)
                    g = p + 2;
                genre = mmpl_lib_lookupField(db, 2, g);
            }
        }
        if (idx[0] && idx[0][t] != -1) {
            s = str[0] + idx[0][t];
            if (convert_to_utf8(s, utf8, strlen(s), 0x2ee1, "iso8859-1") != -1)
                s = utf8;
            else if (verbose > 0)
                mme_log(3, "process_cdtext", 588, 1, "CD-TEXT: Error converting title string to UTF8");
        } else
            s = NULL;
        if (ti.length[t - 1] > 0)
            r = mmpl_audiocd_updatetrk(db, c->msid, trk, (struct cd_metadata){ 1900, album, genre, artist, 1, 1, 1, 1 }, s,
                                       ti.start[t - 1], ti.length[t - 1], 1, dts, &flag, stamp,
                                       ((struct cdtext_thread *)c->thread)->status, folderid, &filecnt, count);
        if (r == -1) {
            rc = 6;
            break;
        }
        trk++;
    }
    if ((r = mmpl_audiocd_updatefilecnt(db, folderid, filecnt)) < 0) {
        mme_log(2, "process_cdtext", 614, 0, "CD-TEXT: Could not update filecount: %s, (%s)", mountpath, strerror(errno));
        sql_rollback(db);
        goto fail2;
    }
    if ((r = sql_commit(db)) < 0) {
        mme_log(2, "process_cdtext", 626, 0, "CD-TEXT: Could not commit DB: %s, (%s)", mountpath, strerror(errno));
        sql_rollback(db);
        goto fail;
    }
    goto out;
fail2:
    rc = 6;
    goto out;
fail:
    rc = 6;
out:
    if (fd != -1)
        close(fd);
    for (i = 0; i < 15; i++)
        if (idx[i])
            free(idx[i]);
    if (buf)
        free(buf);
    if (utf8)
        free(utf8);
    return rc;
}
