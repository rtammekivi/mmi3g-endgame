#include "mediacopier.h"
#include <sys/stat.h>

int mmpl_ms_getmountpath_bymsid(void *db, uint64_t msid, char *path, int size);
uint64_t mmpl_get_rootfolderid(void *db, uint64_t msid);
uint64_t mmpl_mk_folder(void *db, uint64_t msid, const char *name, uint64_t parentid, const char *path, struct stat64 *st);

#define option_dynamic_columns ((char *)0x0823a620)
#define msg_could_not_lock_mutex ((const char *)0x0821e948)
#define msg_could_not_unlock_mutex ((const char *)0x0821e968)

static uint64_t mediacopier_getdestfolderid(void *db, uint64_t msid, const char *basepath) __asm__("FUN_081c1e60");

static uint64_t mediacopier_getdestfolderid(void *db, uint64_t msid, const char *basepath)
{
    char path[4000];
    char name[4000];
    struct stat64 st;
    struct stat64 *sp;
    uint64_t folderid;
    uint64_t parentid;
    const char *p;
    const char *s;
    int len;
    int n;

    if (db == 0 || msid == 0 || basepath == 0)
        return 0;
    if (basepath[0] != '/' || basepath[strlen(basepath) - 1] != '/') {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getdestfolderid", 882, 1, "Invalid basepath '%s', must be in format '/xxxxx/' ", basepath);
        return 0;
    }
    folderid = mmpl_get_folderid(db, msid, basepath);
    if (folderid != 0) {
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getdestfolderid", 887, 1, "Destination folderid %llu already exists", folderid);
        return folderid;
    }
    if (mmpl_ms_getmountpath_bymsid(db, msid, path, 3999) == -1) {
        MME_LOG(2, "mediacopier_getdestfolderid", 895, 0, "Could not get mountpath for msid %llu", msid);
        return 0;
    }
    len = strlen(path);
    strcat(path, "/");
    parentid = mmpl_get_rootfolderid(db, msid);
    if (parentid == 0) {
        MME_LOG(2, "mediacopier_getdestfolderid", 905, 0, "Could not get root folder for msid %llu", msid);
        return 0;
    }
    p = basepath + 1;
    while ((s = strchr(p, '/')) != 0) {
        n = s - p;
        strncat(path, p, n + 1);
        strncpy(name, p, n);
        name[n] = 0;
        p = s + 1;
        folderid = mmpl_get_folderid(db, msid, path + len);
        if (folderid != 0) {
            if (verbose > 0)
                MME_LOG(5, "mediacopier_getdestfolderid", 927, 1, "Subfolder %s already exists", path);
            parentid = folderid;
            continue;
        }
        if (mkdir(path, 0777) == -1 && errno != EEXIST) {
            MME_LOG(2, "mediacopier_getdestfolderid", 937, 0, "mkdir '%s' failed with error: %s", path, strerror(errno));
            return 0;
        }
        sp = 0;
        if (option_dynamic_columns[0]) {
            stat64(path, &st);
            sp = &st;
        }
        folderid = parentid = mmpl_mk_folder(db, msid, name, parentid, path + len, sp);
        if (folderid == 0) {
            MME_LOG(2, "mediacopier_getdestfolderid", 953, 0, "Could not add folder '%s' to database", path + len);
            return 0;
        }
        if (verbose > 0)
            MME_LOG(5, "mediacopier_getdestfolderid", 957, 1, "Created subfolder %s", path);
    }
    return folderid;
}

int mediacopier_get_status(struct mediacopier_status *st)
{
    if (pthread_mutex_lock(&mc_current.mutex) != 0) {
        MME_LOG(1, "mediacopier_get_status", 966, 0, msg_could_not_lock_mutex, errno);
        return -1;
    }
    *st = mc_current.status;
    if (pthread_mutex_unlock(&mc_current.mutex) != 0) {
        MME_LOG(1, "mediacopier_get_status", 973, 0, msg_could_not_unlock_mutex, errno);
        return -1;
    }
    return 0;
}

int mediacopier_setmode(int mode)
{
    int rc = -1;

    if (pthread_mutex_lock(&mutex) != 0) {
        MME_LOG(1, "mediacopier_setmode", 985, 0, msg_could_not_lock_mutex, errno);
        return -1;
    }
    if (mediacopier_Enabled) {
        MME_LOG(2, "mediacopier_setmode", 990, 0, "Must disable mediacopier before changing modes");
        errno = EAGAIN;
    } else {
        mediacopier_mode = mode;
        if (verbose > 0)
            MME_LOG(5, "mediacopier_setmode", 994, 1, "Set copymode = %d", mode);
        rc = 0;
    }
    pthread_mutex_unlock(&mutex);
    return rc;
}

int mediacopier_getmode(int *mode)
{
    *mode = mediacopier_mode;
    return 0;
}

char *illegal_dir_chars = "\\?*<>|/\":";
char *illegal_file_chars = "?*<>|\":";

char *replace_illegal_char(char *s, int dir)
{
    const char *illegal;
    char *p;

    illegal = dir ? illegal_dir_chars : illegal_file_chars;
    MME_VLOG(4, 5, "replace_illegal_char", 1037, 5, "Checking %s for the following illegal characters (%s)", s, illegal);
    while ((p = strpbrk(s, illegal)) != 0) {
        if (p == 0) {
            MME_VLOG(4, 5, "replace_illegal_char", 1041, 5, "No more illegal characters found");
            break;
        }
        MME_VLOG(4, 5, "replace_illegal_char", 1045, 5, "Found illegal character %c changing it to _", *p);
        *p = '_';
    }
    MME_VLOG(4, 5, "replace_illegal_char", 1049, 5, "New String Contents : %s", s);
    return s;
}
