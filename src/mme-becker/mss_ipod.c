#include <alloca.h>
#include <dirent.h>
#include <sys/stat.h>
#include "sync.h"
#include "xml.h"

struct ipod_synced {
    uint64_t id;
    char synced;
};

struct ipod_folder {
    int id;
    char *name;
};

struct mss_probe_info {
    const char *mountpath;
    int slottype;
};

struct mss {
    uint64_t msid;
    int pad8[3];
    void **db;
};

extern struct ipod_folder ipod_folders[] __asm__("d_0822dd30");
extern struct ipod_synced ipod_synced[8] __asm__("d_0822dd60");

char *ipod_all = "All";
char *ipod_songs = "Songs";
char *ipod_music = "Music";
char *ipod_genres = "Genres";
char *ipod_artists = "Artists";
char *ipod_albums = "Albums";
char *ipod_track = "Track";
unsigned ipod_limit = 32;
char *ipod_none = "<none>";


int ipod_synced_clear(void) __asm__("FUN_08174ac0");
int ipod_synced_add(uint64_t id) __asm__("FUN_08174b00");
int ipod_synced_remove(uint64_t id) __asm__("FUN_08174b60");
int ipod_synced_set(uint64_t id, char synced) __asm__("FUN_08174bc0");
char ipod_synced_get(uint64_t id) __asm__("FUN_08174c20");
int ipod_folder_lookup(const char *name) __asm__("FUN_08174c80");
char *ipod_folder_name(int id) __asm__("FUN_08174d20");
int ipod_hexbyte(const char *s, char *out) __asm__("FUN_08174d80");
int ipod_demangle(const char *src, char *dst, unsigned size) __asm__("FUN_08174e20");
uint64_t check_make_folderid(struct sync_ctx *ms, uint64_t parentid, const char *path, const char *name) __asm__("FUN_08174ee0");
char *ipod_demangle_dup(void *ctx, const char *name) __asm__("FUN_08175340");
int do_file_pass1(struct sync_ctx *c, uint64_t folderid, const char *path, const char *filename, int *flag) __asm__("FUN_081753c0");

int do_file_pass2(struct sync_ctx *c, uint64_t folderid, const char *path, const char *filename, struct sync_file *md) __asm__("FUN_08175640");
int ipod_prune(struct sync_ctx *c) __asm__("FUN_08175820");

int do_ipod_folder(struct sync_ctx *c, uint64_t parentid, char *path, const char *name, int category, struct sync_file *md, int *flagp, char skip, unsigned pass) __asm__("FUN_08175a20");

int mmpl_folder_delete(void *db, uint64_t msid, uint64_t folderid);
int mmpl_folders_set_synced(void *db, uint64_t msid, int synced, int recursive, uint64_t folderid);
int sync_skip_file(const char *name);
int sync_stat(const char *path, struct dirent64 *d, struct stat64 *st);

extern char option_unknown_titles_null;

int conf_get_int_from_element_attr(void *e, const char *name, const char *attr, int *value, int def);

int ipod_synced_clear(void)
{
    unsigned i;

    for (i = 0; i < 8; i++) {
        ipod_synced[i].id = 0;
        ipod_synced[i].synced = 0;
    }
    return 0;
}

int ipod_synced_add(uint64_t id)
{
    unsigned i;

    for (i = 0; i < 8; i++) {
        if (ipod_synced[i].id == 0) {
            ipod_synced[i].id = id;
            ipod_synced[i].synced = 0;
            return 0;
        }
    }
    return -1;
}

int ipod_synced_remove(uint64_t id)
{
    unsigned i;

    for (i = 0; i < 8; i++) {
        if (ipod_synced[i].id == id) {
            ipod_synced[i].id = 0;
            ipod_synced[i].synced = 0;
            return 0;
        }
    }
    return -1;
}

int ipod_synced_set(uint64_t id, char synced)
{
    unsigned i;

    for (i = 0; i < 8; i++) {
        if (ipod_synced[i].id == id) {
            ipod_synced[i].synced = synced;
            return 0;
        }
    }
    return -1;
}

char ipod_synced_get(uint64_t id)
{
    unsigned i;

    for (i = 0; i < 8; i++) {
        if (ipod_synced[i].id == id)
            return ipod_synced[i].synced;
    }
    return 0;
}

int ipod_folder_lookup(const char *name)
{
    int i;

    if (name == NULL)
        return 0;
    for (i = 0; ipod_folders[i].id != 0; i++) {
        if (strcmp(ipod_folders[i].name, name) == 0)
            return ipod_folders[i].id;
    }
    return 0;
}

char *ipod_folder_name(int id)
{
    int i;

    for (i = 0; ipod_folders[i].id != 0; i++) {
        if (ipod_folders[i].id == id)
            return ipod_folders[i].name;
    }
    return ipod_none;
}

int ipod_hexbyte(const char *s, char *out)
{
    const char *p;
    char v;

    p = s;
    if (*p >= '0' && *p <= '9')
        v = (*p - '0') << 4;
    else if (*p >= 'A' && *p <= 'F')
        v = (*p - 'A' + 10) << 4;
    else if (*p >= 'a' && *p <= 'f')
        v = (*p - 'a' + 10) << 4;
    else
        return -1;
    p++;
    if (*p >= '0' && *p <= '9')
        v += *p - '0';
    else if (*p >= 'A' && *p <= 'F')
        v += *p - 'A' + 10;
    else if (*p >= 'a' && *p <= 'f')
        v += *p - 'a' + 10;
    else
        return -1;
    *out = v;
    return 0;
}

int ipod_demangle(const char *name, char *dst, unsigned size)
{
    char *d;
    unsigned n;
    int esc;
    const char *src;

    src = name;
    d = dst;
    n = 0;
    esc = 0;
    while (*src != '\0' && n < size - 1) {
        if (!esc) {
            if (*src == '%') {
                src++;
                if (ipod_hexbyte(src, d) == -1)
                    return -1;
                src++;
                d++;
                n++;
            } else if (*src == '~')
                esc = 1;
            else {
                *d = *src;
                d++;
                n++;
            }
        } else if (*src == '~')
            esc = 0;
        src++;
    }
    dst[n] = '\0';
    return 0;
}

uint64_t check_make_folderid(struct sync_ctx *ms, uint64_t parentid, const char *path, const char *name)
{
    uint64_t folderid;
    char *full;
    char *dname;
    int len;

    full = alloca(strlen(path) + strlen(name) + 2);
    if (full == NULL) {
        MME_LOG(2, "check_make_folderid", 302, 0, "Cannot allocate space for folder name: no memory.");
        return 0;
    }
    sprintf(full, "%s%s%s", path, name, *name == '\0' ? "" : "/");
    len = strlen(name) + 1;
    dname = alloca(len);
    if (dname == NULL) {
        MME_LOG(2, "check_make_folderid", 313, 0, "Cannot allocate space for folder name: no memory.");
        return 0;
    }
    if (ipod_demangle(name, dname, len) == -1) {
        MME_LOG(2, "check_make_folderid", 318, 0, "Error demangling iPod folder name \"%s\".", name);
        return 0;
    }
    if (mmpl_folderid_get_make(ms->db, ms->msid, full, dname, &folderid) == -1) {
        MME_LOG(2, "check_make_folderid", 326, 0, "Unable to make folder \"%s\" under path \"%s\".", name, path);
        return 0;
    }
    return folderid;
}

int mss_ipod_init(void)
{
    void *e;

    if (verbose > 1)
        MME_LOG(5, "mss_ipod_init", 337, 2, "Initializing MSS 'ipod'.");
    e = conf_get_element("Database/Synchronization/MSS/ipod");
    if (e != NULL)
        conf_get_int_from_element_attr(e, "synced_folders", "limit", (int *)&ipod_limit, 32);
    ipod_folders[0].id = 1;
    ipod_folders[0].name = ipod_music;
    ipod_folders[1].id = 2;
    ipod_folders[1].name = ipod_genres;
    ipod_folders[2].id = 3;
    ipod_folders[2].name = ipod_artists;
    ipod_folders[3].id = 4;
    ipod_folders[3].name = ipod_albums;
    ipod_folders[4].id = 0;
    ipod_folders[4].name = NULL;
    ipod_synced_clear();
    return 0;
}

int mss_ipod_mount(void)
{
    return 0;
}

int mss_ipod_umount(void)
{
    return 0;
}

int mss_ipod_getCapabilities(void *mss, uint64_t msid, uint64_t *caps)
{
    *caps |= 13;
    *caps |= 0x540;
    *caps |= 0x880;
    *caps |= 0x2000;
    *caps |= 0x4000;
    *caps |= 0x8000;
    return 0;
}

int mss_ipod_probe(void *mss, struct mss_probe_info *info, int **res)
{
    char path[4000];
    struct xml_node *x;
    char *v;
    int t;

    t = info->slottype;
    if (t != 4 && t != 0)
        return 0;
    x = xmlcreate();
    sprintf(path, "%s/.FS_info./info.xml", info->mountpath);
    if (xmlload(x, path) == -1 || (v = xmlgetdocfield(x, "media/device")) == NULL || strcmp("iPod", v) != 0) {
        xmldestroy(x);
        return 0;
    }
    xmldestroy(x);
    **res = 8;
    return 80;
}

char *ipod_demangle_dup(void *ctx, const char *name)
{
    char *d;
    int len;

    len = strlen(name) + 1;
    d = malloc(len);
    if (d == NULL)
        return NULL;
    if (ipod_demangle(name, d, len) == -1) {
        free(d);
        return NULL;
    }
    return d;
}

int do_file_pass1(struct sync_ctx *c, uint64_t folderid, const char *path, const char *filename, int *flag)
{
    struct sync_pass1 f;
    struct sql_arg args[3];
    void *res;
    uint64_t fid;
    uint64_t accurate;
    int rows;

    if (verbose > 3)
        MME_LOG(5, "do_file_pass1", 510, 4, "Entered for path \"%s\" and file \"%s\".", path, filename);
    memset(&f, 0, sizeof(f));
    f.ctx = (void *)((struct sync_thread *)c->thread)->status;
    if (!option_unknown_titles_null)
        f.f72 = ipod_demangle_dup((void *)path, filename);
    if (((struct sync_thread *)c->thread)->pad1f69 == 0) {
        args[0].idx = 1;
        args[0].type = 1;
        args[0].len = 8;
        args[0].data = &folderid;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &c->msid;
        args[2].idx = 3;
        args[2].type = 3;
        args[2].len = strlen(filename);
        args[2].data = (void *)filename;
        if (sql_exec(c->db, 0x12f, "SELECT fid,accurate  FROM library WHERE folderid=?1   AND msid=?2   AND filename=?3 LIMIT 1;", args, 3, &res) == -1) {
            MME_LOG(2, "do_file_pass1", 534, 0, "msid=%lld, file \"%s\" wasn't found in library", c->msid, path);
            return -1;
        }
        if ((rows = qdb_rows(res)) == 1) {
            fid = *(uint64_t *)qdb_cell(res, 0, 0);
            accurate = *(uint64_t *)qdb_cell(res, 0, 1);
            qdb_freeresult(res);
            res = NULL;
            f.fid = fid;
            f.msid = c->msid;
            f.folderid = folderid;
            f.f32 = 1;
            f.filename = strdup(filename);
            f.f64 = accurate;
            if (*flag) {
                f.type |= 1;
                *flag = 0;
            }
            goto add;
        }
        qdb_freeresult(res);
        res = NULL;
    }
    f.msid = c->msid;
    f.folderid = folderid;
    f.f32 = 1;
    f.filename = strdup(filename);
    if (*flag) {
        f.type |= 1;
        *flag = 0;
    }
add:
    if (sync_addFirstPassFile(&f) == -1)
        return 6;
    return 0;
}

int do_file_pass2(struct sync_ctx *c, uint64_t folderid, const char *path, const char *filename, struct sync_file *md)
{
    struct sync_file f;
    struct sql_arg args[2];
    void *res;
    char *msg;

    memset(&f, 0, sizeof(f));
    f.op = 2;
    f.ctx = (void *)((struct sync_thread *)c->thread)->status;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &folderid;
    args[1].idx = 2;
    args[1].type = 3;
    args[1].len = strlen(filename);
    args[1].data = (void *)filename;
    if (sql_exec(c->db, 0x127, "SELECT fid  FROM library WHERE folderid=?1   AND filename=?2 LIMIT 1;", args, 2, &res) == -1)
        return 6;
    if (qdb_rows(res) == 0) {
        qdb_freeresult(res);
        msg = qdb_geterrmsg(*(void **)c->db);
        MME_LOG(171, "do_file_pass2", 649, 0, "File ID for filename \"%s\" in folder %llu does not exist. (qdb error: %s)", filename, folderid, msg ? msg : "null");
        return 6;
    }
    f.fid = *(uint64_t *)qdb_cell(res, 0, 0);
    qdb_freeresult(res);
    f.msid = c->msid;
    f.last_sync = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
    if (md != NULL) {
        if (md->genre != NULL)
            f.genre = strdup(md->genre);
        if (md->artist != NULL)
            f.artist = strdup(md->artist);
        if (md->album != NULL)
            f.album = strdup(md->album);
    }
    if (sync_addSecondPassFile(&f) == -1)
        return 6;
    return 0;
}

int ipod_prune(struct sync_ctx *c)
{
    struct sql_arg args[2];
    void *res;
    uint64_t parentid;
    uint64_t folderid;
    uint64_t files;
    int excess;
    int rows;
    int rc;
    int i;

    excess = 0;
    if (ipod_synced_get(c->msid) != 0)
        return 0;
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &c->msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
    args[1].len = 8;
    args[1].data = &args[1].value;
    rc = sql_exec(c->db, 0x12e, "SELECT folderid,parentid,filecount  FROM folders WHERE msid=?1   AND synced!=0   AND filecount!=0   AND last_sync<?2 ORDER BY last_sync;", args, 2, &res);
    if (rc == -1)
        return -1;
    rows = qdb_rows(res);
    if (rows + 1 >= ipod_limit)
        excess = rows + 1 - ipod_limit;
    if (verbose > 4)
        MME_LOG(5, "ipod_prune", 732, 5, "iPod %llu has %d excess folders.", c->msid, excess);
    for (i = 0; i < rows && excess != 0; excess--, i++) {
        folderid = *(uint64_t *)qdb_cell(res, i, 0);
        parentid = *(uint64_t *)qdb_cell(res, i, 1);
        files = *(uint64_t *)qdb_cell(res, i, 2);
        if (verbose > 1)
            MME_LOG(5, "ipod_prune", 740, 2, "Deleting ipod msid %llu folder %llu (%llu files).", c->msid, folderid, files);
        rc = mmpl_folder_delete(c->db, c->msid, folderid);
        if (rc == -1)
            break;
        args[1].idx = 2;
        args[1].type = 1;
        args[1].len = 8;
        args[1].data = &parentid;
        rc = sql_exec(c->db, 0x128, "UPDATE folders   SET synced=0 WHERE msid=?1   AND folderid=?2;", args, 2, NULL);
        if (rc == -1)
            break;
    }
    qdb_freeresult(res);
    if (rc != -1)
        ipod_synced_set(c->msid, 1);
    return rc;
}

int do_ipod_folder(struct sync_ctx *c, uint64_t parentid, char *path, const char *name, int category, struct sync_file *md, int *flagp, char skip, unsigned pass)
{
    char buf[256];
    struct stat64 st;
    struct sql_arg args[4];
    uint64_t folderid;
    DIR *dir;
    char *relpath;
    char *end0;
    char *endp;
    unsigned filecount;
    int rc;
    struct dirent64 *d;
    int *e;
    int n;

    filecount = 0;
    rc = 0;
    relpath = path + strlen(c->mountpath);
    end0 = path + strlen(path);
    if (!skip) {
        switch (category) {
        case 0:
        case 1:
        case 5:
            break;
        case 2:
            if (md != NULL && ipod_demangle(name, buf, 256) == 0)
                md->genre = buf;
            break;
        case 3:
            if (md != NULL && ipod_demangle(name, buf, 256) == 0)
                md->artist = buf;
            break;
        case 4:
            if (md != NULL && ipod_demangle(name, buf, 256) == 0)
                md->album = buf;
            break;
        default:
            MME_LOG(2, "do_ipod_folder", 850, 0, "Invalid category of %d.", category);
            return 0x86;
        }
    }
    strncat(path, name, 4000 - strlen(path));
    endp = path + strlen(path);
    if (endp[-1] != '/') {
        *endp = '/';
        endp++;
        *endp = '\0';
    }
    if (verbose > 3)
        MME_LOG(5, "do_ipod_folder", 873, 4, "Doing folder \"%s\" on media store %llu (category %s).", path, c->msid, ipod_folder_name(category));
    folderid = mmpl_get_folderid(c->db, c->msid, relpath);
    if (folderid == 0) {
        MME_LOG(2, "do_ipod_folder", 881, 0, "Folder \"%s\" on media store %llu does not exist.", relpath, c->msid);
        *end0 = '\0';
        return 6;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &c->msid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &folderid;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].value = pass == 0 ? 1 : pass == 1 ? 2 : 4;
    args[2].len = 8;
    args[2].data = &args[2].value;
    if (sql_exec(c->db, 0x129, "UPDATE folders   SET synced=synced&(~?3) WHERE folderid=?2   AND msid=?1;", args, 3, NULL) == -1)
        return 6;
    if (ipod_limit != 0 && pass == 0 && ipod_prune(c) < 0) {
        *end0 = '\0';
        return 6;
    }
    dir = opendir(path);
    if (dir == NULL) {
        e = &errno;
        MME_LOG(2, "do_ipod_folder", 923, 0, "Failed to open directory '%s': %s (%d).", path, strerror(*e), *e);
        rc = !device_mountpath_valid(c->mountpath) ? 2 : 0x82;
        *end0 = '\0';
        return rc;
    }
    n = dircntl(dir, D_GETFLAG);
    if (n == -1) {
        if (verbose > 0) {
            e = &errno;
            MME_LOG(3, "do_ipod_folder", 945, 1, "Could not request stat information in folder \"%s\": %s (%d).", path, strerror(*e), *e);
        }
    } else if (dircntl(dir, D_SETFLAG, n | D_FLAG_STAT) == -1 && verbose > 0) {
        e = &errno;
        MME_LOG(3, "do_ipod_folder", 949, 1, "Could not request stat information for folder \"%s\": %s (%d).", path, strerror(*e), *e);
    }
    while ((d = readdir64(dir)) != NULL) {
        if (sync_thread_is_cancelled(c->thread)) {
            rc = 0x85;
            break;
        }
        if (sync_skip_file(d->d_name)) {
            if (verbose > 3)
                MME_LOG(5, "do_ipod_folder", 964, 4, "Skipping (file mask) \"%s\".", d->d_name);
            continue;
        }
        if (!skip && strcmp(d->d_name, ipod_all) == 0)
            continue;
        if (verbose > 4)
            MME_LOG(5, "do_ipod_folder", 975, 5, "Below \"%s\", found \"%s\".", path, d->d_name);
        strcat(path, d->d_name);
        if (sync_stat(path, d, &st) != 0) {
            if (verbose > 1)
                MME_LOG(3, "do_ipod_folder", 980, 2, "Unable to get filestat for \"%s\".", path);
            if (!device_mountpath_valid(c->mountpath)) {
                *endp = '\0';
                continue;
            }
            rc = 0x82;
            break;
        }
        *endp = '\0';
        if (S_ISDIR(st.st_mode)) {
            if (pass == 0 && check_make_folderid(c, folderid, relpath, d->d_name) == 0) {
                rc = 6;
                break;
            }
            if (!(((struct sync_thread *)c->thread)->flags & 0x4000))
                continue;
            rc = do_ipod_folder(c, folderid, path, d->d_name, category ? category + 1U : category, md, flagp, skip, pass);
            if (rc & 0x80)
                break;
        } else if (S_ISREG(st.st_mode)) {
            switch (pass) {
            case 0:
                rc = do_file_pass1(c, folderid, path, d->d_name, flagp);
                filecount++;
                break;
            case 1:
                if (!skip)
                    rc = do_file_pass2(c, folderid, path, d->d_name, md);
                break;
            case 2:
                break;
            }
            if (rc & 0x80)
                break;
        }
    }
    closedir(dir);
    if (rc == 0) {
        if (filecount != 0) {
            args[0].idx = 1;
            args[0].type = 1;
            args[0].len = 8;
            args[0].data = &folderid;
            args[1].idx = 2;
            args[1].type = 1;
            args[1].value = filecount;
            args[1].len = 8;
            args[1].data = &args[1].value;
            args[2].idx = 3;
            args[2].type = 1;
            args[2].value = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
            args[2].len = 8;
            args[2].data = &args[2].value;
            args[3].idx = 4;
            args[3].type = 1;
            args[3].value = 1;
            args[3].len = 8;
            args[3].data = &args[3].value;
            n = sql_exec(c->db, 0x12a, "UPDATE folders   SET synced=(synced|?4),last_sync=?3,filecount=?2 WHERE folderid=?1;", args, 4, NULL);
        } else
            n = mmpl_folders_set_synced(c->db, folderid, 0, pass == 0 ? 1 : pass == 1 ? 2 : 4, *(uint64_t *)((struct sync_thread *)c->thread)->pad10);
        if (n == -1)
            rc = 6;
    }
    *end0 = '\0';
    return rc;
}

int mss_ipod_pass(struct sync_ctx *c, unsigned pass)
{
    char path[4000];
    struct sync_file md;
    struct sql_arg args[5];
    uint64_t rootid;
    uint64_t musicid, genresid;
    int flag;
    uint64_t songsid;
    int synced;
    int rc;
    DIR *dir;
    struct dirent64 *d;

    musicid = 0;
    genresid = 0;
    songsid = 0;
    flag = 1;
    rc = 6;
    switch (pass) {
    case 0:
        synced = 1;
        break;
    case 1:
        synced = 2;
        break;
    default:
        MME_LOG(2, "mss_ipod_pass", 1137, 0, "Invalid pass requested (%d).", pass);
        return 4;
    cancelled:
        rc = 0x85;
        goto out;
    }
    if (verbose > 1)
        MME_LOG(5, "mss_ipod_pass", 1144, 2, "Attempting full device sync on iPod media store %llu (pass %d).", c->msid, pass);
    if (pass == 0)
        ipod_synced_add(c->msid);
    for (;;) {
    if (pass == 0) {
        rootid = check_make_folderid(c, 0, "/", "");
        if (rootid == 0)
            break;
    } else {
        rootid = mmpl_get_folderid(c->db, c->msid, "/");
        if (rootid == 0) {
            MME_LOG(2, "mss_ipod_pass", 1177, 0, "Root folder for media store \"%llu\" doesn't exist.", c->msid);
            break;
        }
    }
    sprintf(path, "/%s/", ipod_music);
    if (pass != 0) {
        musicid = mmpl_get_folderid(c->db, c->msid, path);
        if (musicid == 0) {
            MME_LOG(2, "mss_ipod_pass", 1199, 0, "Folder \"%s\" for media store \"%llu\" doesn't exist.", path, c->msid);
            break;
        }
    } else {
        musicid = check_make_folderid(c, rootid, "/", ipod_music);
        if (musicid == 0)
            break;
    }
    if (pass != 0) {
        strcat(path, ipod_genres);
        strcat(path, "/");
        genresid = mmpl_get_folderid(c->db, c->msid, path);
        if (genresid == 0) {
            MME_LOG(2, "mss_ipod_pass", 1224, 0, "Folder \"%s\" for media store \"%llu\" doesn't exist.", path, c->msid);
            break;
        }
    } else {
        genresid = check_make_folderid(c, musicid, path, ipod_genres);
        if (genresid == 0)
            break;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &rootid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].len = 8;
    args[1].data = &musicid;
    args[2].idx = 3;
    args[2].type = 1;
    args[2].len = 8;
    args[2].data = &genresid;
    args[3].idx = 4;
    args[3].type = 1;
    args[3].value = synced;
    args[3].len = 8;
    args[3].data = &args[3].value;
    if (sql_exec(c->db, 0x12b, "UPDATE folders   SET synced=(synced&(~?4)) WHERE folderid    IN (?1,?2,?3);", args, 4, NULL) == -1)
        break;
    snprintf(path, 4000, "%s/%s/%s", c->mountpath, ipod_music, ipod_genres);
    if (pass == 0) {
        rc = do_ipod_folder(c, genresid, path, "", 1, NULL, &flag, 0, pass);
    } else if (pass == 1) {
        memset(&md, 0, sizeof(md));
        md.msid = c->msid;
        md.last_sync = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
        rc = do_ipod_folder(c, genresid, path, "", 1, &md, NULL, 0, pass);
    } else {
        rc = do_ipod_folder(c, genresid, path, "", 1, NULL, NULL, 0, pass);
    }
    if (rc != 0)
        break;
    args[4].idx = 5;
    args[4].type = 1;
    args[4].value = *(uint64_t *)((struct sync_thread *)c->thread)->pad10;
    args[4].len = 8;
    args[4].data = &args[4].value;
    if (sql_exec(c->db, 0x12c, "UPDATE folders   SET synced=synced|?4,last_sync=?5 WHERE folderid    IN (?1,?2,?3);", args, 5, NULL) == -1)
        break;
    sprintf(path, "/%s/", ipod_music);
    if (pass != 0) {
        strcat(path, ipod_songs);
        strcat(path, "/");
        songsid = mmpl_get_folderid(c->db, c->msid, path);
        if (songsid == 0) {
            MME_LOG(2, "mss_ipod_pass", 1307, 0, "Folder \"%s\" for media store \"%llu\" doesn't exist.", path, c->msid);
            break;
        }
    } else {
        songsid = check_make_folderid(c, rootid, path, ipod_songs);
        if (songsid == 0)
            break;
    }
    if (pass == 0) {
        if (sync_thread_is_cancelled(c->thread))
            goto cancelled;
        if (verbose > 1)
            MME_LOG(5, "mss_ipod_pass", 1326, 2, "Attempting sync on iPod /Music/Songs/ media store %llu.", c->msid);
        snprintf(path, 4000, "%s/%s/%s", c->mountpath, ipod_music, ipod_songs);
        dir = opendir(path);
        if (dir == NULL) {
            MME_LOG(2, "mss_ipod_pass", 1334, 0, "Failed to open directory '%s'; can't find missed files: %s (%d).", path, strerror(errno), errno);
            break;
        }
        for (;;) {
            d = readdir64(dir);
            if (d == NULL)
                break;
            if (sync_thread_is_cancelled(c->thread)) {
                rc = 0x85;
                break;
            }
            if (sync_skip_file(d->d_name)) {
                if (verbose > 3)
                    MME_LOG(5, "mss_ipod_pass", 1349, 4, "SKIPPING (file mask) \"%s\".", d->d_name);
                continue;
            }
            rc = do_file_pass1(c, songsid, path, d->d_name, &flag);
            if (rc & 0x80)
                break;
        }
        closedir(dir);
        if (rc != 0)
            break;
    }
    args[0].idx = 1;
    args[0].type = 1;
    args[0].len = 8;
    args[0].data = &songsid;
    args[1].idx = 2;
    args[1].type = 1;
    args[1].value = synced;
    args[1].len = 8;
    args[1].data = &args[1].value;
    if (sql_exec(c->db, 0x12d, "UPDATE folders   SET synced=synced|?2 WHERE folderid=?1;", args, 2, NULL) == -1)
        break;
    rc = 0;
        break;
    }
out:
    if (pass == 0)
        ipod_synced_remove(c->msid);
    return rc;
}

int mss_ipod_directed_pass1(struct sync_ctx *c, const char *folder)
{
    uint64_t folderid;
    int flag;
    char *buf;
    int rc;
    unsigned len;
    const char *p;
    char *name;

    flag = 1;
    buf = NULL;
    len = 0;
    rc = 6;
    p = folder + strlen(folder) - 2;
    while (*p != '/') {
        p--;
        len++;
    }
    p++;
    name = alloca(len + 1);
    if (name == NULL) {
        MME_LOG(2, "mss_ipod_directed_pass1", 1413, 0, "Unable to allocate space for folder name.");
        return rc;
    }
    memcpy(name, p, len);
    name[len] = '\0';
    if (verbose > 1)
        MME_LOG(5, "mss_ipod_directed_pass1", 1421, 2, "Attempting directed sync on iPod media store %llu folder \"%s\" (name \"%s\").", c->msid, folder, name);
    ipod_synced_add(c->msid);
    do {
        if (mmpl_folderid_get_make(c->db, c->msid, folder, name, &folderid) != 0) {
            MME_LOG(2, "mss_ipod_directed_pass1", 1432, 0, "Unable to make folders for path \"%s\".", folder);
            break;
        }
        buf = malloc(4000);
        if (buf == NULL) {
            MME_LOG(2, "mss_ipod_directed_pass1", 1442, 0, "Error allocating %d bytes for path buffer.", 4000);
            break;
        }
        snprintf(buf, 3999, "%s", c->mountpath);
        rc = do_ipod_folder(c, folderid, buf, folder, ipod_folder_lookup(folder), NULL, &flag, 1, 0);
    } while (0);
    if (buf != NULL)
        free(buf);
    ipod_synced_remove(c->msid);
    return rc;
}

int mss_ipod_directed_pass2(struct sync_ctx *c, const char *folder, uint64_t folderid)
{
    char path[4000];

    if (snprintf(path, sizeof(path), "%s", c->mountpath) >= sizeof(path)) {
        MME_LOG(2, "mss_ipod_directed_pass2", 1477, 0, "iPod mountpath of \"%s\" too long; cannot sync.", c->mountpath);
        return 4;
    }
    if (verbose > 1)
        MME_LOG(5, "mss_ipod_directed_pass2", 1483, 2, "Attempting directed sync pass2 on iPod media store %llu folder \"%s\".", c->msid, path);
    return do_ipod_folder(c, folderid, path, folder, 0, NULL, NULL, 1, 1);
}

int mss_ipod_sync(struct sync_ctx *c, int stage)
{
    const char *folder;
    uint64_t folderid;

    if (sync_thread_is_cancelled(c->thread))
        return 0x85;
    if (stage == 2)
        return 0;
    folder = sync_target_folder_get(c->thread);
    if (folder != NULL) {
        if (stage == 0)
            return mss_ipod_directed_pass1(c, folder);
        folderid = mmpl_get_folderid(c->db, c->msid, folder);
        if (folderid == 0) {
            MME_LOG(2, "mss_ipod_sync", 1532, 0, "No folder ID found for \"%s\".", folder);
            return 6;
        }
        return mss_ipod_directed_pass2(c, folder, folderid);
    }
    return mss_ipod_pass(c, stage);
}

int mss_ipod_getid(void *ms, const char *mountpath, char *buf, unsigned size)
{
    char path[4000];
    struct xml_node *x;
    int rc;
    const char *v;

    x = xmlcreate();
    sprintf(path, "%s/.FS_info./info.xml", mountpath);
    rc = xmlload(x, path);
    if (rc == -1) {
        xmldestroy(x);
        return rc;
    }
    if ((v = xmlgetdocfield(x, "media/serial")) == NULL && (v = xmlgetdocfield(x, "media/name")) == NULL)
        v = "iPod-unknown";
    memccpy(buf, v, 0, size - 1);
    buf[size - 1] = '\0';
    xmldestroy(x);
    return 0;
}

int mss_ipod_getname(struct sync_ctx *c, char *buf)
{
    char path[4000];
    struct xml_node *x;
    int rc;
    const char *v;

    x = xmlcreate();
    sprintf(path, "%s/.FS_info./info.xml", c->mountpath);
    rc = xmlload(x, path);
    if (rc == -1) {
        xmldestroy(x);
        return rc;
    }
    v = xmlgetdocfield(x, "media/name");
    if (v == NULL)
        strcpy(buf, "iPod");
    else
        strcpy(buf, v);
    xmldestroy(x);
    return 0;
}

const char *mss_ipod_getgraphtype(void)
{
    return "mediafs_2wire";
}
