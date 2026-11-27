#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <pthread.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/dcmd_blk.h>
#include "mmeint.h"

struct fs_db {
    uint64_t msid;
    int pad8;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    char pad1c[0x5a8 - 0x1c];
    void *hdl;
    char pad5ac[0xb3c - 0x5ac];
    char busy;
    volatile char cancel;
    char mountpath[1];
};

struct fs_ctx {
    int pad0;
    int pad4;
    struct fs_db *db;
    char path[4000];
    int padfac;
    int64_t bid;
    uint64_t ntfy;
    uint64_t stype;
};

struct fs_entry {
    uint64_t msid;
    uint64_t parent;
    uint64_t btype;
    char *filesysname;
    char *name;
};

int qdb_statement(void *hdl, const char *fmt, ...);
void *qdb_getresult(void *hdl);
int qdb_rows(void *res);
void *qdb_cell(void *res, int row, int col);
int qdb_freeresult(void *res);
char *qdb_geterrmsg(void *hdl);

int fs_must_check_db(struct fs_ctx *c) __asm__("FUN_0817d100");
int fs_bid_needresync(void *hdl, int64_t bid, const char *path) __asm__("FUN_0817d1e0");
int fs_file_in_db(struct fs_ctx *c, const char *name) __asm__("FUN_0817d400");
int fs_hex2char(const char *s, char *out) __asm__("FUN_0817d4e0");
int fs_unescape(const char *src, char *dst, unsigned size) __asm__("FUN_0817d580");
char *fs_name_decode(const char *name) __asm__("FUN_0817d640");
int fs_commitcache(void *hdl, struct fs_entry *cache, int n);
int fs_freecache(void *hdl, struct fs_entry *cache, int n);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);
int browse_skip_file(const char *name);
int ntfy_add_event(uint64_t id, int cls, int type, void *data, int len);

int fs_init(void)
{
    return 1;
}

int fs_getRating(void *db, int type)
{
    if (type == 2 || type == 8)
        return 50;
    return 0;
}

int fs_getCapabilities(void *db, uint64_t msid, uint64_t *caps)
{
    *caps |= 0x10000000;
    return 1;
}

int fs_must_check_db(struct fs_ctx *c)
{
    void *res;
    int rc;

    rc = qdb_statement(c->db->hdl, "SELECT 1 FROM browse WHERE parent=%lld LIMIT 1;", c->bid);
    if (rc == -1) {
        MME_LOG(2, "must_check_db", 108, 0, "Could not check browse table for bid %lld", c->bid);
        return -1;
    }
    res = qdb_getresult(c->db->hdl);
    if (res == NULL) {
        MME_LOG(2, "must_check_db", 115, 0, "Could not extract browse table result for bid %lld", c->bid);
        return -1;
    }
    rc = qdb_rows(res) > 0;
    qdb_freeresult(res);
    return rc;
}

int fs_bid_needresync(void *hdl, int64_t bid, const char *path)
{
    void *res;
    char *err;
    int fd;
    int nfiles;
    int64_t count;

    if (qdb_statement(hdl, "SELECT COUNT(bid) FROM browse WHERE parent=%lld;", bid) == -1) {
        do {
            err = qdb_geterrmsg(hdl);
            mme_log(171, "browse_bid_needresync", 141, 0, "Could not check browse table for bid %lld (qdb error: %s)", bid, err ? err : "null");
        } while (0);
        return 1;
    }
    res = qdb_getresult(hdl);
    if (res == NULL) {
        do {
            err = qdb_geterrmsg(hdl);
            mme_log(171, "browse_bid_needresync", 148, 0, "Could not extract browse table result for bid %lld (qdb error: %s)", bid, err ? err : "null");
        } while (0);
        return 1;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        return 1;
    }
    count = *(int64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    fd = open64(path, O_RDONLY);
    if (fd == -1) {
        MME_LOG(2, "browse_bid_needresync", 162, 0, "Could not open directory %s", path);
        return 1;
    }
    if (devctl(fd, 0x216, NULL, 0, &nfiles) != 0) {
        if (verbose > 6)
            MME_LOG(5, "browse_bid_needresync", 169, 7, "DCMD_FSYS_DIR_NFILES ernno (%s), proceeding manually on %s", strerror(errno), path);
        close(fd);
        return 1;
    }
    close(fd);
    if (verbose > 8)
        MME_LOG(5, "browse_bid_needresync", 179, 9, "Found %lld entries in DB, %d from filesystem", count, nfiles);
    if (nfiles - 2 == count)
        return 0;
    return 1;
}

int fs_file_in_db(struct fs_ctx *c, const char *name)
{
    void *res;
    int rc;

    rc = qdb_statement(c->db->hdl, "SELECT 1 FROM browse WHERE parent=%lld AND filesysname='%q' LIMIT 1;", c->bid, name);
    if (rc == -1) {
        MME_LOG(2, "file_in_db", 203, 0, "Could check state of file %s", name);
        return -1;
    }
    res = qdb_getresult(c->db->hdl);
    if (res == NULL) {
        MME_LOG(2, "file_in_db", 209, 0, "Could get results for for %s", name);
        return -1;
    }
    rc = qdb_rows(res) > 0;
    qdb_freeresult(res);
    return rc;
}

int fs_hex2char(const char *s, char *out)
{
    int c;
    char hi;

    c = *s;
    if ((unsigned char)(c - '0') <= 9)
        hi = (c - '0') << 4;
    else if ((unsigned char)(*s - 'A') <= 5)
        hi = (*s - 'A' + 10) << 4;
    else if (*s >= 'a' && *s <= 'f')
        hi = (*s - 'a' + 10) << 4;
    else
        return -1;
    s++;
    c = *s;
    if ((unsigned char)(c - '0') <= 9)
        hi += c - '0';
    else if ((unsigned char)(*s - 'A') <= 5)
        hi += *s - 'A' + 10;
    else if (*s >= 'a' && *s <= 'f')
        hi += *s - 'a' + 10;
    else
        return -1;
    *out = hi;
    return 0;
}

int fs_unescape(const char *src, char *dst, unsigned size)
{
    const char *p = src;
    char *q = dst;
    unsigned n = 0;
    int quoted = 0;

    while (*p != '\0' && n < size - 1) {
        if (!quoted) {
            if (*p == '%') {
                p++;
                if (fs_hex2char(p, q) == -1)
                    return -1;
                p++;
                q++;
                n++;
            } else if (*p == '~') {
                quoted = 1;
            } else {
                *q = *p;
                q++;
                n++;
            }
        } else {
            if (*p == '~')
                quoted = 0;
        }
        p++;
    }
    dst[n] = '\0';
    return 0;
}

char *fs_name_decode(const char *name)
{
    char *s;
    char *p;
    int digits = 1;

    s = strdup(name);
    if (s == NULL)
        return NULL;
    for (p = s + strlen(s); --p > s; ) {
        if (digits && *p == '~') {
            fs_unescape(name, s, strlen(s) + 1);
            return s;
        }
        if (*p == '.') {
            *p = '\0';
            break;
        }
        if (!isdigit(*p))
            digits = 0;
    }
    return s;
}

void *fs_list(void *arg)
{
    char dir[4000];
    char full[4000];
    struct stat64 st;
    struct fs_entry cache[100];
    struct statvfs64 vfs;
    struct sql_arg sarg;
    struct fs_fileflags ff;
    void *res;
    struct timespec start;
    struct timespec now;
    int check;
    DIR *dirp = NULL;
    struct fs_ctx *j = arg;
    struct dirent64 *de;
    int ncache;
    int fast = 0;
    uint64_t nentries = 0;
    int notipod = 0;
    uint64_t btype;
    int rc;
    int flags;
    int resync;
    int indb;
    int fd;
    int *e;

    memset(cache, 0, sizeof *cache);
    strncpy(full, j->path, sizeof full);
    sprintf(j->path, "%s/%s", j->db->mountpath, full);
    if (qdb_statement(j->db->hdl, "SELECT btype FROM browse WHERE bid=%lld;", j->bid) == -1) {
        MME_LOG(2, "fs_list", 398, 0, "Could not browse msid %lld.  Error executing statement", j->db->msid);
        goto out;
    }
    res = qdb_getresult(j->db->hdl);
    if (res == NULL) {
        MME_LOG(2, "fs_list", 404, 0, "Could not browse msid %lld.  Error executing statement", j->db->msid);
        goto out;
    }
    if (qdb_rows(res) != 1) {
        qdb_freeresult(res);
        MME_LOG(2, "fs_list", 410, 0, "Could not browse msid %lld.  Could not find entry %lld", j->db->msid, j->bid);
        goto out;
    }
    btype = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    if (btype == 0)
        goto out;
    dirp = opendir(j->path);
    if (dirp == NULL)
        goto out;
    resync = fs_bid_needresync(j->db->hdl, j->bid, j->path);
    if (resync != 1)
        goto out;
    flags = dircntl(dirp, D_GETFLAG);
    if (flags == -1) {
        if (verbose > 0)
            MME_LOG(3, "fs_list", 434, 1, "Could not request stat information in dirent %s.  %s", j->path, strerror(errno));
    } else if (dircntl(dirp, D_SETFLAG, flags | D_FLAG_STAT) == -1) {
        if (verbose > 0)
            MME_LOG(3, "fs_list", 440, 1, "Could not request stat information for dir %s. (%s)", j->path, strerror(errno));
    }
    if (strncmp(j->db->mountpath, "/fs/ipod", 9))
        notipod = 1;
    if (notipod == 0) {
        memset(&vfs, 0, sizeof vfs);
        if (statvfs64(j->db->mountpath, &vfs) == -1)
            MME_LOG(2, "fs_list", 460, 0, "msid=%lld, Unable to statvfs '%s'", j->db->msid, j->db->mountpath);
    }
    check = fs_must_check_db(j);
    if (check < 0)
        goto out;
    if (check != 0) {
        if (verbose > 2)
            MME_LOG(5, "fs_list", 477, 3, "msid %llu has storage_type %llu.", j->db->msid, j->stype);
        if (j->stype == 8) {
            fast = 1;
            sarg.idx = 1;
            sarg.type = 1;
            sarg.len = 8;
            sarg.data = &j->bid;
            if (sql_exec(&j->db->hdl, 0x100, "SELECT COUNT(bid) FROM browse WHERE parent = ?1;", &sarg, 1, &res) == -1) {
                MME_LOG(2, "fs_list", 488, 0, "Could not browse msid %llu.  Error executing statement", j->db->msid);
                goto out;
            }
            if (qdb_rows(res) != 1) {
                qdb_freeresult(res);
                MME_LOG(2, "fs_list", 494, 0, "Could not browse msid %llu.  Could not find entry %llu", j->db->msid, j->bid);
                goto out;
            }
            nentries = *(uint64_t *)qdb_cell(res, 0, 0);
            qdb_freeresult(res);
            if (verbose > 2)
                MME_LOG(5, "fs_list", 500, 3, "parent bid %llu has %llu entries in the browse table.", j->bid, nentries);
        }
    }
    strcpy(dir, j->path);
    ncache = 0;
    clock_gettime(CLOCK_REALTIME, &start);
    while ((de = readdir64(dirp)) != NULL) {
        clock_gettime(CLOCK_REALTIME, &now);
        if (ncache > 0 && (ncache > 99 || (uint64_t)now.tv_sec * 1000000000 + now.tv_nsec - ((uint64_t)start.tv_sec * 1000000000 + start.tv_nsec) > 200000000)) {
            if (fs_commitcache(j->db->hdl, cache, ncache) == -1)
                goto out;
            start = now;
            ncache = 0;
            ntfy_add_event(j->ntfy, 16, 12, &j->bid, 8);
        }
        if (j->db->cancel == 1)
            goto out;
        if (browse_skip_file(de->d_name)) {
            if (verbose > 2)
                MME_LOG(5, "fs_list", 544, 3, "SKIPPING (file mask) '%s'", de->d_name);
            continue;
        }
        if (check) {
            if (fast) {
                if (nentries-- != 0)
                    continue;
                check = 0;
            } else {
                indb = fs_file_in_db(j, de->d_name);
                if (indb == -1)
                    goto out;
                if (indb == 1)
                    continue;
            }
        }
        sprintf(full, "%s/%s", dir, de->d_name);
        if (!notipod && (rc = strncmp(vfs.f_basetype, "dos", 3)) == 0 && (fd = open64(full, O_RDWR | O_WRONLY)) != -1) {
            memset(&ff, 0, sizeof ff);
            if (devctl(fd, DCMD_FSYS_FILE_FLAGS, &ff, sizeof ff, NULL) == 0) {
                if (ff.bits[1] & 8) {
                    if (verbose > 0)
                        MME_LOG(5, "fs_list", 582, 1, "SKIPPING [VOLLABEL] '%s'", full);
                    close(fd);
                    continue;
                }
                if (ff.bits[1] & 4) {
                    if (verbose > 0)
                        MME_LOG(5, "fs_list", 588, 1, "SKIPPING [SYSTEM] '%s'", full);
                    close(fd);
                    continue;
                }
            }
            close(fd);
        }
        if (sync_stat(full, de, &st) != 0) {
            e = &errno;
            if (*e == ENOENT && stat64(j->path, &st) != 0 && *e == ENOENT) {
                if (verbose > 0)
                    MME_LOG(3, "fs_list", 618, 1, "File inaccessible %s: %s.", full, strerror(*e));
                goto out;
            }
            continue;
        }
        if (S_ISDIR(st.st_mode))
            btype = 1;
        else if (S_ISREG(st.st_mode))
            btype = 0;
        else
            continue;
        cache[ncache].msid = j->db->msid;
        cache[ncache].parent = j->bid;
        cache[ncache].btype = btype;
        cache[ncache].filesysname = strdup(de->d_name);
        cache[ncache].name = fs_name_decode(de->d_name);
        ncache++;
    }
    fs_commitcache(j->db->hdl, cache, ncache);
out:
    pthread_mutex_lock(&j->db->mutex);
    j->db->busy = 0;
    pthread_cond_broadcast(&j->db->cond);
    pthread_mutex_unlock(&j->db->mutex);
    ntfy_add_event(j->ntfy, 16, 16, &j->bid, 8);
    if (dirp)
        closedir(dirp);
    free(j);
    return NULL;
}

int fs_commitcache(void *hdl, struct fs_entry *cache, int n)
{
    int i = 0;
    int rc;
    char *err;

    if (n == 0)
        return 1;
    rc = qdb_statement(hdl, "BEGIN EXCLUSIVE");
    if (rc == -1) {
        MME_LOG(1, "fs_commitcache", 668, 0, "Could not begin transaction.  %s", qdb_geterrmsg(hdl));
        fs_freecache(hdl, cache, n);
        return -1;
    }
    for (; i < n && rc != -1; i++) {
        if (cache[i].name)
            rc = qdb_statement(hdl, "INSERT INTO browse(msid, parent, btype, name, filesysname) VALUES(%lld, %lld, %lld, '%q', '%q');", cache[i].msid, cache[i].parent, cache[i].btype, cache[i].name, cache[i].filesysname);
        else
            rc = qdb_statement(hdl, "INSERT INTO browse(msid, parent, btype, filesysname) VALUES(%lld, %lld, %lld, '%q');", cache[i].msid, cache[i].parent, cache[i].btype, cache[i].filesysname);
        if (rc == -1) {
            err = qdb_geterrmsg(hdl);
            MME_LOG(171, "fs_commitcache", 693, 0, "Could not insert %s. (qdb error: %s)", cache[i].filesysname, err ? err : "null");
        }
    }
    rc = qdb_statement(hdl, "COMMIT;");
    if (rc == -1)
        MME_LOG(1, "fs_commitcache", 698, 0, "Could not commit transaction");
    fs_freecache(hdl, cache, n);
    return rc;
}

int fs_freecache(void *hdl, struct fs_entry *cache, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        if (cache[i].filesysname)
            free(cache[i].filesysname);
        if (cache[i].name)
            free(cache[i].name);
    }
    memset(cache, 0, sizeof *cache);
    return 1;
}

int fs_button(void)
{
    return 1;
}

struct browser_ops {
    const char *name;
    int version;
    int (*init)(void);
    int (*getRating)(void *db, int type);
    int (*getCapabilities)(void *db, uint64_t msid, uint64_t *caps);
    void *(*list)(void *arg);
    int (*button)(void);
};

const struct browser_ops mme_browsers_fs = {"fs", 0x100, fs_init, fs_getRating, fs_getCapabilities, fs_list, fs_button};
