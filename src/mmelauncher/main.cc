/* cflags: -fno-zero-initialized-in-bss -Os -ffunction-sections -fno-exceptions -fno-builtin -fno-strict-aliasing -fno-crossjumping -fno-rerun-cse-after-loop -finline-limit=30 */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/slog.h>
#include <fcntl.h>
#include <unistd.h>
#include <libgen.h>
#include <devctl.h>
#include <sys/statvfs.h>
#include <sys/dcmd_blk.h>
#include <pthread.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/select.h>
#include <process.h>
#include "config.h"

#define BUILD 58


extern const char state_done[] = "MMELAUNCHER_STATE_DONE";
extern const char state_busy[] = "MMELAUNCHER_STATE_BUSY";
extern const char state_idle[] = "MMELAUNCHER_STATE_IDLE";
extern const int what_reset_database = 1;
extern const int what_reset_complete = 2;
extern const int what_hdd_mode = 4;
extern const int what_restart = 3;

cfg_entry *cfg = NULL;
dispatch_context_t *ctp = NULL;
unsigned hdd_mode = 0;
int reserved = 0;
int state = 0;
int busy = 0;
unsigned verbosity = 0;

char hdd_flags[200];
char mountpoint[200];
char status_buf[1024];
resmgr_connect_funcs_t connect_funcs;
resmgr_io_funcs_t io_funcs;
iofunc_attr_t attr;

int supervise(void);

void mlog(const int flags, int code, const char *fmt, ...)
{
    va_list ap;
    int sev = _SLOG_INFO;
    int doit = 0;


    va_start(ap, fmt);
    unsigned char f = flags;
    if (f & 0x20) {
        sev = _SLOG_WARNING;
        doit = 1;
    }
    if (f & 0x40) {
        sev = _SLOG_ERROR;
        doit = 1;
    }
    if ((f & 0xf) == 0)
        doit = 1;
    if ((flags & 1) && verbosity)
        doit = 1;
    if (((flags & 2) && verbosity > 1) || doit)
        vslogf(_SLOG_SETCODE(20002, code + 500), sev, fmt, ap);
    va_end(ap);
}

void time_now(struct timespec *start, struct timespec *now)
{
    if ((start && now) != 0) {
        if (clock_gettime(CLOCK_MONOTONIC, start))
            mlog(64, 0, "clock_gettime: %s. Ignored!", strerror(errno));
        memcpy(now, start, sizeof *start);
    }
}

double elapsed(struct timespec *start, struct timespec *now)
{
    double d = 0;

    if ((start && now) != 0) {
        if (clock_gettime(CLOCK_MONOTONIC, now))
            mlog(64, 0, "clock_gettime: %s. Ignored!", strerror(errno));
        else
            d = (unsigned)(now->tv_sec - start->tv_sec) + (now->tv_nsec - start->tv_nsec) / 1e9;
    }
    return d;
}

int run_cmd(const char *cmd, char *buf, int size)
{
    struct stat st;
    char path[200];
    int ret = 0;
    FILE *fp;

    if (cmd == NULL)
        return 1;
    mlog(18, 0, "Executing: '%s'", cmd);
    path[0] = 0;
    sscanf(cmd, "%s", path);
    if (path[0] == '/' && stat(path, &st)) {
        mlog(64, 0, "Could not stat: '%s'. Error: %s", path, strerror(errno));
        ret = 1;
    } else if ((fp = popen(cmd, "r")) != NULL) {
        if ((buf == NULL || size == 0) != 0) {
            while (getc(fp) != EOF)
                ;
        } else {
            int n = 1;
            char *p = buf;
            int left = size;
            int warn = 1;

            memset(buf, 0, size);
            while ((n != 0 && left != 0) != 0) {
                n = fread(p, 1, left, fp);
                left -= n;
                p += n;
            }
            if (n != 0) {
                while (getc(fp) != EOF) {
                    if (warn) {
                        warn = 0;
                        mlog(32, 0, "Warning: popen pipe buffer full. Lost some chars!");
                    }
                }
            }
        }
        int rc;
        do
            rc = pclose(fp);
        while (errno == EINTR);
        if (rc == -1) {
            mlog(64, 0, "pclose: %s", strerror(errno));
            exit(1);
        }
    } else {
        mlog(64, 0, "Could not execute: '%s'. Error: %s", cmd, strerror(errno));
        ret = 1;
    }
    return ret;
}

int sql_exec(const char *db, const char *sql, char *buf, int size)
{
    char cmd[1024];

    sprintf(cmd, "%s -d%s \"%s\"", cfg[K_QDBC_EXE].value.s, db, sql);
    mlog(18, 0, "Executing sql: '%s'", sql);
    return run_cmd(cmd, buf, size);
}

int check_integrity(const char *db)
{
    char buf[500];
    char a[10], b[10], c[10];
    char *p;
    int ok = 1;

    mlog(17, 0, "Checking database integrity (%s)", db);
    if (sql_exec(db, "PRAGMA integrity_check", buf, sizeof buf)) {
        mlog(32, 0, "Pragma check failed on %s!", db);
        ok = 0;
    } else {
        p = strstr(buf, "+integrity_check+");
        if (p && sscanf(p + 18, "%9[0]:%9[\t ]%9s", a, b, c) == 3) {
            mlog(18, 0, "parsed: %s", c);
            if (strcmp(c, "|ok|") == 0) {
                mlog(18, 0, "PRAGMA integrity_check ok");
                goto done;
            }
        }
        mlog(32, 0, "Pragma check failed on %s!", db);
        ok = 0;
    done:;
    }
    return ok;
}

int db_version(const char *db)
{
    char buf[100];
    char *p;
    int ret = -1;

    if (sql_exec(db, "SELECT version FROM main._qdb_info_ LIMIT 1", buf, sizeof buf) == 0) {
        mlog(18, 0, "result: '%s'", buf);
        p = strchr(buf, '|');
        if (p)
            return atol(p + 1);
    }
    return ret;
}

void stop_proc(char *name)
{
    char cmd[100];

    if (name) {
        mlog(16, 0, "Stopping %s", name);
        sprintf(cmd, "slay -v -f -s SIGTERM %s", basename(name));
        if (run_cmd(cmd, NULL, 0))
            mlog(64, 0, "Could not stop %s", name);
    }
}

int mkdir_p(const char *path, mode_t mode)
{
    char buf[500];
    struct stat st;
    const char *p;
    int ok = 1;

    if (path) {
        memset(buf, 0, sizeof buf);
        do {
            p = strchr(path + strlen(buf) + 1, '/');
            if (p)
                strncpy(buf, path, p - path);
            else
                strcpy(buf, path);
            mlog(18, 0, "Testing: %s", buf);
            if (stat(buf, &st) == -1) {
                mlog(18, 0, "Creating: %s", buf);
                if (mkdir(buf, mode)) {
                    ok = 0;
                    p = NULL;
                }
            }
        } while (p);
    } else {
        ok = 0;
    }
    return ok;
}

int make_dirs(void)
{
    struct stat st;
    register int ok __asm__("r10") = 1;

    if (cfg[K_MME_DB1].value.s && stat(cfg[K_MME_DB1].value.s, &st) == -1) {
        mlog(17, 0, "Creating %s", cfg[K_MME_DB1].value.s);
        if (mkdir_p(cfg[K_MME_DB1].value.s, 0777) == 0) {
            ok = 0;
            mlog(64, 0, "Could not create %s: %s", cfg[K_MME_DB1].value.s, strerror(errno));
        }
    }
    if (cfg[K_MME_DB2].value.s && stat(cfg[K_MME_DB2].value.s, &st) == -1) {
        mlog(17, 0, "Creating %s", cfg[K_MME_DB2].value.s);
        if (mkdir_p(cfg[K_MME_DB2].value.s, 0777) == 0) {
            ok = 0;
            mlog(64, 0, "Could not create %s: %s", cfg[K_MME_DB2].value.s, strerror(errno));
        }
    }
    return ok;
}

int run_upgrade(const char *db, int version)
{
    char cmd[1024];
    int ok = 1;

    if (cfg[K_SCRIPT_PATH].value.s) {
        sprintf(cmd, "%s/mmelauncher_upgrade_%s_%d.sh", cfg[K_SCRIPT_PATH].value.s, db, version);
        if (run_cmd(cmd, NULL, 0))
            ok = 0;
    }
    return ok;
}

int count_tokens(const char *s)
{
    char *d;
    char *p;
    int n;

    if (s == NULL)
        return 0;
    d = strdup(s);
    n = 0;
    for (p = strtok(d, " "); p; p = strtok(NULL, " "))
        n++;
    free(d);
    return n;
}

struct hddmgr_remount {
    int flags;
    int reserved[3];
    char path[256];
};

int remount(int rw, const char *path)
{
    struct hddmgr_remount msg;
    int fd;
    int rc;
    int ok = 0;

    if (path) {
        do
            fd = open(cfg[K_HDDMGR_DEVICE].value.s, O_RDWR);
        while (errno == EINTR);
        if (fd == -1) {
            mlog(64, 0, "Could not open %s", cfg[K_HDDMGR_DEVICE].value.s);
            ok = 0;
        } else {
            msg.flags = rw == 0;
            strcpy(msg.path, path);
            mlog(18, 0, "Re-mounting %s - mountFlags: %d", path, msg.flags);
            do
                rc = devctl(fd, 0xc1100568, &msg, sizeof msg, NULL);
            while (rc == EINTR);
            ok = 1;
            if (rc) {
                mlog(32, 0, "HDDMgr devctl() failed");
                ok = 0;
            }
            close(fd);
        }
    }
    return ok;
}


int check_mount(const char *dev, const char *const exe, const char *const params)
{
    char cmd[1024];
    struct statvfs sv;
    int ok = 1;
    char *mp = NULL;
    int fd;
    int rc;

    if (dev) {
        mlog(17, 0, "check mount: '%s'", dev);
        memset(mountpoint, 0, sizeof mountpoint);
        do
            fd = open(dev, O_RDONLY);
        while (errno == EINTR);
        if (fd == -1) {
            mlog(32, 0, "Could not access %s: %s", dev, strerror(errno));
        } else {
            do
                rc = devctl(fd, DCMD_FSYS_MOUNTED_ON, mountpoint, 256, NULL);
            while (errno == EINTR);
            if (rc) {
                mlog(64, 0, "devctl: %s", strerror(errno));
            } else {
                mlog(17, 0, "%s is mounted on %s", dev, mountpoint);
                do
                    rc = fstatvfs(fd, &sv);
                while (errno == EINTR);
                if (rc == -1) {
                    mlog(17, 0, "fstatvfs reported error: %s", strerror(errno));
                    mountpoint[0] = 0;
                } else {
                    mlog(18, 0, "%s is: %d = %s", mountpoint, sv.f_fsid, sv.f_basetype);
                    if (strncmp(sv.f_basetype, "qnx", 3))
                        mountpoint[0] = 0;
                }
            }
            close(fd);
        }
        mp = mountpoint[0] ? mountpoint : NULL;
    }
    if ((mp && exe && params) != 0) {
        mlog(17, 0, "formatting %s", mp);
        sprintf(cmd, "%s %s %s", exe, params, mp);
        if (run_cmd(cmd, NULL, 0)) {
            mlog(64, 0, "Could not execute: %s", cmd);
            ok = 0;
        }
    } else {
        mlog(64, 0, "Could not format %s", dev);
        ok = 0;
    }
    return ok;
}

int unlink_file(const char *dir, const char *name)
{
    char path[1024];
    int ok = 1;

    sprintf(path, "%s/%s", dir, name);
    if (unlink(path) && errno != ENOENT) {
        ok = 0;
        mlog(64, 0, "Could not unlink %s. %s", path, strerror(errno));
    }
    return ok;
}

int delete_db_files(const char *dir)
{
    int ok = 1;

    if (dir) {
        mlog(17, 0, "Deleting database files in %s", dir);
        if (!unlink_file(dir, "mme"))
            ok = 0;
        if (!unlink_file(dir, "mme_library"))
            ok = 0;
        if (!unlink_file(dir, "mme_custom"))
            ok = 0;
        if (!unlink_file(dir, ".mme"))
            ok = 0;
        if (!unlink_file(dir, "_mme"))
            ok = 0;
    }
    return ok;
}


int format_dbs(void)
{
    int ok = 1;
    int fd;

    delete_db_files(cfg[K_MME_DB].value.s);
    if (cfg[K_DB_RECOVERY_METHOD].value.i == 1) {
        mlog(17, 0, "formatting MME databases...");
        if (cfg[K_MME_DB1].value.s) {
            if (!check_mount(cfg[K_MME_DB1].value.s, cfg[K_DINIT_DB1_EXE].value.s, cfg[K_DINIT_DB1_PARAMS].value.s))
                ok = 0;
        }
        if (cfg[K_MME_DB2].value.s) {
            if (!check_mount(cfg[K_MME_DB2].value.s, cfg[K_DINIT_DB2_EXE].value.s, cfg[K_DINIT_DB2_PARAMS].value.s))
                ok = 0;
        }
        if (!make_dirs())
            ok = 0;
    }
    if (cfg[K_DB_RECOVERY_METHOD].value.i == 2) {
        delete_db_files(cfg[K_MME_DB1].value.s);
        delete_db_files(cfg[K_MME_DB2].value.s);
    }
    remount(0, cfg[K_MME_DB1].value.s);
    remount(0, cfg[K_MME_DB2].value.s);
    fd = open("/HBpersistence/rm_qdb_backup_flag", O_RDONLY);
    if (fd != -1 && hdd_mode) {
        close(fd);
        mlog(16, 0, "Found db removal flag file - discarding db backup");
        unlink("/HBpersistence/rm_qdb_backup_flag");
    }
    return ok;
}

extern "C" int pathmgr_symlink(const char *path, const char *symlink);

struct hddmgr_status {
    int state;
    int reserved;
    unsigned flags;
    int reserved2[2];
};

static inline int get_expected(int *main_ver, int *lib_ver)
{
    char cmd[52];
    char name[144];
    char buf[500];
    int ver;
    char *p;
    int ok = 1;

    *main_ver = 0;
    *lib_ver = 0;
    memset(buf, 0, sizeof buf);
    sprintf(cmd, "%s -V 2>&1", cfg[K_MME_EXE].value.s);
    if (run_cmd(cmd, buf, sizeof buf)) {
        mlog(32, 0, "Could not get expected versions from the MME");
        ok = 0;
        *main_ver = -1;
        *lib_ver = -1;
    } else {
        for (p = buf; (p = strstr(p, "Database")) != NULL; p++) {
            if (sscanf(p, "Database:%s expected:%d", name, &ver) == 2) {
                if (strcmp(name, "main") == 0)
                    *main_ver = ver;
                if (strcmp(name, "mme_library") == 0)
                    *lib_ver = ver;
            }
        }
    }
    return ok;
}

static inline int wait_fd(int fd)
{
    fd_set fds;
    struct timeval tv;

    tv.tv_sec = 2;
    tv.tv_usec = 0;
    FD_ZERO(&fds);
    FD_SET(fd, &fds);
    return select(fd + 1, NULL, NULL, &fds, &tv);
}

int supervise(void)
{
    struct timespec start, now;
    int mme_retry = 0;
    int ok;
    int hdd;

    time_now(&start, &now);
    ok = 1;
    hdd_mode = 0;
    if (cfg[K_CHECK_HDD_AVAILABILITY].value.i == 1) {
        struct hddmgr_status st;
        struct timespec hs, hn;
        int timeout;
        int fd;
        int rc;

        hdd = 1;
        timeout = cfg[K_HDD_TIMEOUT].value.i;
        memset(&st, 0, sizeof st);
        mlog(18, 0, "Checking HDD availability...");
        fd = -1;
        time_now(&hs, &hn);
        while (fd < 0 && timeout - (int)(hn.tv_sec - hs.tv_sec) > 0) {
            do
                fd = open(cfg[K_HDDMGR_DEVICE].value.s, O_RDWR);
            while (errno == EINTR);
            if (fd < 0) {
                mlog(32, 0, "Could not open %s", cfg[K_HDDMGR_DEVICE].value.s);
                if (usleep(200000)) {
                    mlog(64, 0, "usleep: %s", strerror(errno));
                    exit(1);
                }
            }
            if (clock_gettime(CLOCK_MONOTONIC, &hn))
                mlog(64, 0, "clock_gettime: %s", strerror(errno));
        }
        if (fd < 0) {
            mlog(32, 0, "Could not open %s. Assuming HDD is not available.", cfg[K_HDDMGR_DEVICE].value.s);
            hdd = 0;
        } else {
            mlog(17, 0, "Opened %s", cfg[K_HDDMGR_DEVICE].value.s);
            while ((timeout - (int)(hn.tv_sec - hs.tv_sec) > 0) & (hdd != 2)) {
                do
                    rc = devctl(fd, 0x40140550, &st, sizeof st, NULL);
                while (rc == EINTR);
                if (rc == 0) {
                    const char *name = "";
                    unsigned f;

                    switch (st.state) {
                    case 0:
                        name = "attached";
                        break;
                    case 1:
                        name = "detached";
                        break;
                    case 2:
                        name = "suspended";
                        break;
                    case 3:
                        name = "malfunction";
                        break;
                    case 4:
                        name = "initializing";
                        break;
                    case -1:
                        name = "unknown";
                        break;
                    }
                    f = st.flags;
                    memset(hdd_flags, 0, sizeof hdd_flags);
                    if (f & 1)
                        strcat(hdd_flags, "UTEMP,");
                    if ((f >> 1) & 1)
                        strcat(hdd_flags, "OTEMP,");
                    if ((f >> 2) & 1)
                        strcat(hdd_flags, "UHEIGHT,");
                    if ((f >> 3) & 1)
                        strcat(hdd_flags, "OHEIGHT,");
                    if ((f >> 4) & 1)
                        strcat(hdd_flags, "TEMP_GRAD,");
                    if ((f >> 5) & 1)
                        strcat(hdd_flags, "DIAG_WARN,");
                    if ((f >> 6) & 1)
                        strcat(hdd_flags, "DIAG_CRIT,");
                    if ((f >> 7) & 1)
                        strcat(hdd_flags, "DIAG_SMART,");
                    if ((f >> 8) & 1)
                        strcat(hdd_flags, "MALFUNC_CONNECTION,");
                    if ((f >> 9) & 1)
                        strcat(hdd_flags, "MALFUNC_EIDE_ACCESS,");
                    if ((f >> 10) & 1)
                        strcat(hdd_flags, "MALFUNC_SMART_ACCESS,");
                    if ((f >> 11) & 1)
                        strcat(hdd_flags, "DETACHED_CONDITIONS,");
                    if ((f >> 12) & 1)
                        strcat(hdd_flags, "DISK_CHECKING,");
                    if ((f >> 13) & 1)
                        strcat(hdd_flags, "CHECKING_ERROR,");
                    if ((f >> 14) & 1)
                        strcat(hdd_flags, "DEBUG_MODE,");
                    mlog(18, 0, "HDD is in state: %s - flags %s", name, hdd_flags);
                    if (st.state == 0)
                        hdd = 2;
                } else {
                    mlog(32, 0, "HDDMgr devctl() failed");
                }
                if (hdd != 2) {
                    int n;

                    do
                        n = wait_fd(fd);
                    while (errno == EINTR);
                    switch (n) {
                    case -1:
                        mlog(32, 0, "Select: Error: %s", strerror(errno));
                        break;
                    case 0:
                        mlog(34, 0, "Select: Timeout");
                        break;
                    }
                }
                if (clock_gettime(CLOCK_MONOTONIC, &hn))
                    mlog(64, 0, "clock_gettime: %s", strerror(errno));
            }
            close(fd);
        }
        if (fd >= 0 && st.state == 0)
            mlog(17, 0, "HDD available after %f seconds", elapsed(&hs, &hn));
        else
            mlog(32, 0, "HDD did not become available within %d seconds", cfg[K_HDD_TIMEOUT].value.i);
        hdd_mode = hdd == 2;
        int q = hdd == 2;
        __asm__ ("" : : "r" (hdd), "r" (timeout));
        if (q) {
            struct stat sl, sr;

            if (cfg[K_MME_MEDIA_REAL].value.s && stat(cfg[K_MME_MEDIA_REAL].value.s, &sr) == -1) {
                mlog(17, 0, "Creating %s", cfg[K_MME_MEDIA_REAL].value.s);
                if (mkdir_p(cfg[K_MME_MEDIA_REAL].value.s, 0777) == 0)
                    goto mkfail;
            }
            if (stat(cfg[K_MME_MEDIA_LINK].value.s, &sl) == -1) {
                mlog(18, 0, "Creating symlink %s -> %s", cfg[K_MME_MEDIA_LINK].value.s,
                     cfg[K_MME_MEDIA_REAL].value.s);
                if (pathmgr_symlink(cfg[K_MME_MEDIA_REAL].value.s, cfg[K_MME_MEDIA_LINK].value.s) == -1) {
                    mlog(64, 0, "Could not create symlink %s -> %s. Error: %s. Entering error state!",
                         cfg[K_MME_MEDIA_LINK].value.s, cfg[K_MME_MEDIA_REAL].value.s, strerror(errno));
                    ok = 0;
                }
            } else {
                mlog(18, 0, "File/Symlink exists: %s", cfg[K_MME_MEDIA_LINK].value.s);
            }
            goto linked;
        mkfail:
            mlog(64, 0, "Could not create %s: %s", cfg[K_MME_MEDIA_REAL].value.s, strerror(errno));
            ok = 0;
        linked:
            if (cfg[K_QDB_DB_ON_HDD].value.i == 1) {
                if (make_dirs() == 0)
                    ok = 0;
            }
        }
    }
    if (cfg[K_QDB_DB_ON_HDD].value.i == 0) {
        if (make_dirs() == 0)
            ok = 0;
    }
    if (ok == 0) {
        mlog(64, 0, "Basic file system setup error. Running in no-hdd mode");
        hdd_mode = ok;
    }
    {
        int fd = open("/HBpersistence/rm_qdb_backup_flag", O_RDONLY);

        if (fd != -1 && hdd_mode) {
            close(fd);
            mlog(16, 0, "Found db removal flag file - discarding db backup");
            if (format_dbs() == 0) {
                mlog(64, 0, "Error removing database");
                state = 3;
                return 0;
            }
        }
    }
    do {
        int rc;

            int integ_retry;
            int custom_retry;
            (void)&integ_retry;
            (void)&custom_retry;

            if (cfg[K_QDB_START_BY_SRVSTARTER].value.i == 0) {
                integ_retry = 0;
                custom_retry = 0;
                for (;;) {
                    int n;
                    int i;

                    {
                        char *params;
                        char *tok;
                        int rc;
                        struct stat sq;

                        mlog(17, 0, "Starting QDB");
                        if (hdd_mode)
                            params = strdup(cfg[K_QDB_HDD_PARAMS].value.s);
                        else
                            params = strdup(cfg[K_QDB_NOHDD_PARAMS].value.s);
                        mlog(18, 0, "starting %s with params '%s'", cfg[K_QDB_EXE].value.s, params);
                        n = count_tokens(params);
                        n += 2;
                        char *args[n];
                        tok = strtok(params, " ");
                        args[0] = strdup(cfg[K_QDB_EXE].value.s);
                        for (i = 1; i < n - 1; i++) {
                            args[i] = strdup(tok);
                            tok = strtok(NULL, " ");
                        }
                        args[n - 1] = NULL;
                        rc = spawnv(P_WAIT, cfg[K_QDB_EXE].value.s, args);
                        mlog(18, 0, "QDB exit code %d", rc >> 8);
                        for (i = 0; i < n; i++) {
                            if (args[i]) {
                                free(args[i]);
                                args[i] = NULL;
                            }
                        }
                        free(params);
                        i = 1;
                        n = 0;
                        do {
                            if (stat("/dev/qdb/mme", &sq) == 0 && stat("/dev/qdb/_mme", &sq) == 0 &&
                                stat("/dev/qdb/mme_library", &sq) == 0) {
                                mlog(18, 0, "QDB devices found");
                                i = 0;
                            }
                            if (usleep(200000)) {
                                mlog(64, 0, "usleep: %s", strerror(errno));
                                exit(1);
                            }
                            n++;
                        } while ((n < 25) & (i == 1));
                        if (i == 1)
                            mlog(64, 0, "Could not find QDB devices");
                    }
                    if (i == 1) {
                        mlog(64, 0, "The QDB could not be started! Entering error state!");
                        state = 3;
                        goto fail;
                    }
                    mlog(16, 0, "QDB started successfully");
                    if (cfg[K_CHECK_DB_INTEGRITY].value.i && hdd_mode) {
                        struct timespec is, in;

                        time_now(&is, &in);
                        if (check_integrity("mme") && check_integrity("mme_library") && check_integrity("_mme") &&
                            ({ int r_ = check_integrity("mme_custom"); __asm__ ("" : : "r" (n)); r_; })) {
                            mlog(18, 0, "Integrity check time: %lf seconds", elapsed(&is, &in));
                            integ_retry = 0;
                        } else {
                            mlog(32, 0, "DB Integrity check failed - deleting db");
                            stop_proc(cfg[K_QDB_EXE].value.s);
                            if (format_dbs() == 0) {
                                mlog(64, 0, "Got errors while discading MME databases. Entering error state!");
                                state = 3;
                                goto fail;
                            }
                            if (integ_retry) {
                                mlog(64, 0, "Still DB integrity failure after database discard. Entering error state!");
                                state = 3;
                                goto fail;
                            }
                            integ_retry = 1;
                            goto again;
                        }
                    }
                    {
                        cfg_entry **pc;
                        register int x_ __asm__ ("r10");
                        __asm__ ("" : "=r" (pc) : "0" (&cfg));
                        if ((*pc)[K_CHECK_CUSTOM_VERSION].value.i && hdd_mode) {
                            __asm__ ("" : "=r" (x_));
                            __asm__ ("" : : "r" (x_));
                            int good = 1;
                            int v = db_version("mme_custom");

                            mlog(32, 0, "%s version detected:%d expected:%d", "mme_custom", v, (*pc)[K_DB_CUSTOM_VERSION].value.i);
                            if ((*pc)[K_DB_CUSTOM_VERSION].value.i < v) {
                                mlog(32, 0, "Downgrade routines not available");
                                good = 0;
                            } else if ((*pc)[K_DB_CUSTOM_VERSION].value.i != v) {
                                if ((*pc)[K_ON_DB_VERSION_MISMATCH].value.i == 1) {
                                    struct timespec cs, cn;
                                    int i;

                                    time_now(&cs, &cn);
                                    for (i = v; i < (*pc)[K_DB_CUSTOM_VERSION].value.i;) {
                                        mlog(17, 0, "%s", "mme_custom");
                                        i++;
                                        if (run_upgrade("mme_custom", i) == 0) {
                                            mlog(32, 0, "DB Upgrade failed!");
                                            good = 0;
                                            break;
                                        }
                                    }
                                    mlog(18, 0, "Update custom database time: %lf sec", elapsed(&cs, &cn));
                                } else {
                                    good = 0;
                                }
                            }
                            if (!good) {
                                {
                                    int *pk;
                                    cfg_entry **pcf;
                                    __asm__ ("" : "=r" (pk), "=r" (pcf) : "0" (&K_QDB_EXE), "1" (&cfg));
                                    stop_proc((*pcf)[*pk].value.s);
                                }
                                if (format_dbs() == 0) {
                                    mlog(64, 0, "Got errors while discading MME databases. Entering error state!");
                                    state = 3;
                                    goto fail;
                                }
                                if (custom_retry) {
                                    mlog(64, 0, "Still DB integrity failure after database discard Entering error state!");
                                    state = 3;
                                    goto fail;
                                }
                                custom_retry = 1;
                            } else {
                                custom_retry = 0;
                            }
                        }
                    }
                again:
                    if (integ_retry || custom_retry)
                        continue;
                    goto ok;
                }
        fail:
                return 0;
        ok:
                if (busy)
                    usleep(1000000);
            } else {
                cfg[K_QDB_START_BY_SRVSTARTER].value.i = 0;
            }
        {
            char *params;
            int n, i;
            char *tok;

            mlog(17, 0, "Starting MME");
            if (hdd_mode)
                params = strdup(cfg[K_MME_HDD_PARAMS].value.s);
            else
                params = strdup(cfg[K_MME_NOHDD_PARAMS].value.s);
            mlog(18, 0, "starting %s with params '%s'", cfg[K_MME_EXE].value.s, params);
            n = count_tokens(params);
            n += 2;
            char *args[n];
            tok = strtok(params, " ");
            args[0] = strdup(cfg[K_MME_EXE].value.s);
            for (i = 1; i < n - 1; i++) {
                args[i] = strdup(tok);
                tok = strtok(NULL, " ");
            }
            args[n - 1] = NULL;
            rc = spawnv(P_WAIT, cfg[K_MME_EXE].value.s, args) >> 8;
            mlog(18, 0, "MME exit code %d", rc);
            for (i = 0; i < n; i++) {
                if (args[i]) {
                    free(args[i]);
                    args[i] = NULL;
                }
            }
            free(params);
        }
        switch (rc) {
        case 2: {
            int good = 0;

            mlog(32, 0, "MME reports DB version mismatch - upgrading DBs");
            if (cfg[K_SCRIPT_PATH].value.s) {
                int det_main, det_lib;
                int exp_main, exp_lib;

                good = 1;
                det_main = db_version("mme");
                det_lib = db_version("mme_library");
                if (get_expected(&exp_main, &exp_lib) == 0) {
                    good = 0;
                } else {
                    mlog(32, 0, "%s version detected:%d expected:%d", "mme", det_main, exp_main);
                    mlog(32, 0, "%s version detected:%d expected:%d", "mme_library", det_lib, exp_lib);
                    if (exp_main < det_main) {
                        mlog(33, 0, "Downgrade routines not available for %s", "mme");
                        good = 0;
                    }
                    if (exp_lib < det_lib) {
                        mlog(33, 0, "Downgrade routines not available for %s", "mme_library");
                        good = 0;
                    } else if (good) {
                        struct timespec ms, mn;
                        int i;

                        time_now(&ms, &mn);
                        for (i = det_main; i < exp_main;) {
                            mlog(17, 0, "%s", "mme");
                            i++;
                            if (run_upgrade("mme", i) == 0)
                                good = 0;
                        }
                        for (i = det_lib; i < exp_lib;) {
                            mlog(17, 0, "%s", "mme_library");
                            i++;
                            if (run_upgrade("mme_library", i) == 0)
                                good = 0;
                        }
                        mlog(18, 0, "Update MME database time: %lf seconds", elapsed(&ms, &mn));
                    }
                }
                if (!good)
                    mlog(32, 0, "DB Upgrade failed");
            }
            if (!good) {
                stop_proc(cfg[K_QDB_EXE].value.s);
                if (format_dbs() == 0) {
                    state = 3;
                    return 0;
                }
                if (mme_retry) {
                    mlog(64, 0, "MME could not be started - even after DB discard Entering error state!");
                    state = 3;
                    return 0;
                }
                mme_retry = 1;
            }
            break;
        }
        case 0:
            mlog(16, 0, "MME started successfully");
            goto started;
        default:
            mlog(32, 0, "MME returned exit code: %d", rc);
            stop_proc(cfg[K_QDB_EXE].value.s);
            if (format_dbs() == 0) {
                state = 3;
                return 0;
            }
            if (mme_retry) {
                mlog(64, 0, "MME could not be started - even after DB discard Entering error state!");
                state = 3;
                return 0;
            }
            mme_retry = 1;
            break;
        }
    } while (mme_retry);
started:
    if (state != 3)
        mlog(18, 0, "Start QDB/MME time: %lf seconds", elapsed(&start, &now));
    return state != 3;
}

void *worker(void *arg)
{
    char cmd[1024];
    char cmd2[1024];
    struct timespec start, now;
    int ok;
    int rc;
    int what = 0;
    char *dev, *exe, *params;

    if (arg)
        what = *(int *)arg;
    time_now(&start, &now);
    stop_proc(cfg[K_MME_EXE].value.s);
    stop_proc(cfg[K_QDB_EXE].value.s);
    if (what == 4) {
        delete_db_files(cfg[K_MME_DB].value.s);
    } else {
        if (what == 1 || what == 2) {
            if (!format_dbs())
                state = 3;
        }
        if (what == 2) {
            ok = 1;
            rc = 1;
            if (cfg[K_REMOUNT_HDD].value.i)
                rc = remount(0, cfg[K_MME_MEDIA_REAL].value.s);
            if (rc != 0) {
                if (cfg[K_DB_RECOVERY_METHOD].value.i == 1) {
                    mlog(17, 0, "formatting media database...");
                    if (cfg[K_MME_MEDIA_REAL].value.s) {
                        dev = cfg[K_MME_MEDIA_DEV].value.s;
                        exe = cfg[K_DINIT_MEDSTORE_EXE].value.s;
                        params = cfg[K_DINIT_MEDSTORE_PARAMS].value.s;
                        if ((dev && exe && params) != 0) {
                            mlog(17, 0, "formatting media partition %s", dev);
                            sprintf(cmd2, "%s %s %s", exe, params, dev);
                            if (run_cmd(cmd2, NULL, 0) == 0)
                                goto formatted;
                            mlog(64, 0, "Could not execute: %s", cmd2);
                        } else {
                            mlog(64, 0, "Could not format %s", dev);
                        }
                        mlog(64, 0, "Could not format: %s this could be a hardware problem!!!!",
                             cfg[K_MME_MEDIA_REAL].value.s);
                        ok = 0;
                    }
                }
            formatted:
                if (cfg[K_DB_RECOVERY_METHOD].value.i == 2) {
                    mlog(17, 0, "removing media database...");
                    sprintf(cmd, "rm -rf %s/*", cfg[K_MME_MEDIA_REAL].value.s);
                    if (run_cmd(cmd, NULL, 0)) {
                        mlog(64, 0, "Could not execute: %s", cmd);
                        ok = 0;
                    }
                }
            } else {
                mlog(64, 0, "Could not remount %s to r/w - Discard Mediastore was not possible",
                     cfg[K_MME_MEDIA_REAL].value.s);
                ok = 0;
            }
            if (cfg[K_REMOUNT_HDD].value.i)
                remount(1, cfg[K_MME_MEDIA_REAL].value.s);
            if (!ok)
                state = 3;
        }
    }
    busy = 1;
    if (state != 3 && supervise())
        mlog(18, 0, "Overall restart QDB/MME time (with DB/mediastore reset): %lf seconds", elapsed(&start, &now));
    busy = 0;
    if (state != 3)
        state = 2;
    return NULL;
}


int io_read(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb)
{
    int status;
    int nbytes;
    int nparts = 0;

    if ((ctp == NULL || msg == NULL || ocb == NULL) != 0)
        return EOK;
    if ((status = iofunc_read_verify(ctp, msg, ocb, NULL)) != EOK)
        return status;
    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return ENOSYS;
    if (ocb->offset == 0)
        sprintf(status_buf, "mmelauncher build %d\nstate: %s\nhdd: %d\n", BUILD, state_names[state], hdd_mode);
    nbytes = strlen(status_buf) - ocb->offset + 1;
    if (nbytes > msg->i.nbytes)
        nbytes = msg->i.nbytes;
    if (nbytes > 0) {
        SETIOV(ctp->iov, status_buf + ocb->offset, nbytes);
        _IO_SET_READ_NBYTES(ctp, nbytes);
        nparts = 1;
        ocb->offset += nbytes;
    } else {
        _IO_SET_READ_NBYTES(ctp, 0);
    }
    if (msg->i.nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_ATIME;
    return _RESMGR_NPARTS(nparts);
}

#define DCMD_RESET_DATABASE __DION(_DCMD_MISC, 1)
#define DCMD_RESET_COMPLETE __DION(_DCMD_MISC, 2)
#define DCMD_REQUESTSTATUS __DIOF(_DCMD_MISC, 3, struct mmelauncher_status)
#define DCMD_HDD_MODE __DIOT(_DCMD_MISC, 4, int)
#define DCMD_RESTART __DION(_DCMD_MISC, 5)
#define DCMD_SET_VERBOSITY __DIOT(_DCMD_MISC, 6, int)

struct mmelauncher_status {
    int state;
    int hdd;
};

int io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    struct mmelauncher_status *st;
    int v;
    int h;

    if ((ctp == NULL || msg == NULL || ocb == NULL) != 0)
        return ENOSYS;
    if (msg->i.dcmd != DCMD_REQUESTSTATUS && state == 1)
        return EAGAIN;
    switch ((unsigned)msg->i.dcmd) {
    case DCMD_RESET_DATABASE:
        mlog(18, 0, "Received cmd DCMD_RESET_DATABASE");
        state = 1;
        if (pthread_create(NULL, NULL, worker, (void *)&what_reset_database)) {
            state = 3;
            return EIO;
        }
        break;
    case DCMD_RESET_COMPLETE:
        mlog(18, 0, "Received cmd DCMD_RESET_COMPLETE");
        state = 1;
        if (pthread_create(NULL, NULL, worker, (void *)&what_reset_complete)) {
            state = 3;
            return EIO;
        }
        break;
    case DCMD_REQUESTSTATUS:
        st = (struct mmelauncher_status *)_DEVCTL_DATA(msg->o);
        mlog(18, 0, "Received cmd DCMD_REQUESTSTATUS");
        st->state = state;
        if (hdd_mode)
            h = 1;
        else
            h = 0;
        st->hdd = h;
        memset(&msg->o, 0, sizeof msg->o);
        msg->o.nbytes = sizeof *st;
        return _RESMGR_PTR(ctp, &msg->o, sizeof msg->o + sizeof *st);
    case DCMD_HDD_MODE:
        mlog(18, 0, "Received cmd DCMD_HDD_MODE");
        v = *(int *)_DEVCTL_DATA(msg->i);
        switch (v) {
        case 0:
            mlog(16, 0, "Disabling HDD mode. (DCMD_HDD_MODE)");
            cfg[K_CHECK_HDD_AVAILABILITY].value.i = v;
            break;
        case 1:
            mlog(16, 0, "Enabling HDD mode. (DCMD_HDD_MODE)");
            cfg[K_CHECK_HDD_AVAILABILITY].value.i = v;
            break;
        default:
            return EINVAL;
        }
        state = 1;
        if (pthread_create(NULL, NULL, worker, (void *)&what_hdd_mode)) {
            state = 3;
            return EIO;
        }
        break;
    case DCMD_RESTART:
        mlog(18, 0, "Received cmd DCMD_RESTART");
        state = 1;
        if (pthread_create(NULL, NULL, worker, (void *)&what_restart)) {
            state = 3;
            return EIO;
        }
        break;
    case DCMD_SET_VERBOSITY:
        mlog(18, 0, "Received cmd DCMD_SET_VERBOSITY");
        verbosity = *(int *)_DEVCTL_DATA(msg->i);
        break;
    default:
        mlog(32, 0, "Received unknown command (%08x)", msg->i.dcmd);
        return ENOSYS;
    }
    return EOK;
}


int main(int argc, char **argv)
{
    resmgr_attr_t rattr;
    dispatch_t *dpp;
    const char *file;
    int print;
    register int bad __asm__("r10");
    int ok;
    int c;
    const char *name;

    if (argv == NULL)
        return 1;
    bad = 0;
    print = 0;
    file = NULL;
    mlog(16, 0, "%s starting (build %d). pid = %d", argv[0], BUILD, getpid());
    cfg_init(&cfg);
    while ((c = getopt(argc, argv, "c:vp")) != -1) {
        switch (c) {
        case 'c':
            file = optarg;
            break;
        case 'v':
            verbosity++;
            break;
        case 'p':
            print = 1;
            break;
        default:
            bad = 1;
            break;
        }
    }
    if (bad)
        goto usage;
    if (file == NULL) {
usage:
        name = argv[0];
        printf("%s - MME launcher/supervisor and database integrity checker (build %d)\n", name, BUILD);
        printf("%s [options]\n", name);
        printf("Options:\n");
        printf("   -c <filename> : config file\n");
        printf("   -v [-v]       : verbose logging. More -v's increase the verbosity\n");
        printf("   -p            : print all configured options\n");
        printf("\n\n");
        return 1;
    }
    if (!cfg_read(file, &cfg)) {
        mlog(64, 0, "Could not parse config file %s", file);
        exit(1);
    }
    if (print)
        cfg_print(&cfg);
    ok = 1;
    if (!cfg[K_QDB_EXE].value.s || !cfg[K_QDB_HDD_PARAMS].value.s || !cfg[K_QDB_NOHDD_PARAMS].value.s ||
        !cfg[K_MME_EXE].value.s || !cfg[K_MME_HDD_PARAMS].value.s || !cfg[K_MME_NOHDD_PARAMS].value.s ||
        !cfg[K_QDBC_EXE].value.s) {
        fprintf(stderr, "Path/Params to QDB/MME executables are not set in the config file! Exiting...\n");
        ok = 0;
    }
    if (!cfg[K_MME_DB].value.s) {
        fprintf(stderr, "Path to QDB runtime database is not set in the config file! Exiting...\n");
        ok = 0;
    }
    if ((cfg[K_CHECK_DB_INTEGRITY].value.i || cfg[K_CHECK_CUSTOM_VERSION].value.i) &&
        !cfg[K_MME_DB1].value.s && !cfg[K_MME_DB2].value.s) {
        fprintf(stderr, "Paths to QDB databases are not set in the config file but DB checking is enabled! Exiting...\n");
        ok = 0;
    }
    if (cfg[K_CHECK_HDD_AVAILABILITY].value.i == 1 &&
        (!cfg[K_QDB_HDD_PARAMS].value.s || !cfg[K_MME_HDD_PARAMS].value.s || !cfg[K_HDDMGR_DEVICE].value.s)) {
        fprintf(stderr, "Params for NO_HDD startup or HDD Manager device are not set in the config file! Exiting...\n");
        ok = 0;
    }
    if (cfg[K_DB_RECOVERY_METHOD].value.i == 1 &&
        (!cfg[K_DINIT_MEDSTORE_EXE].value.s || !cfg[K_DINIT_DB1_EXE].value.s || !cfg[K_DINIT_DB2_EXE].value.s ||
         !cfg[K_DINIT_MEDSTORE_PARAMS].value.s || !cfg[K_DINIT_DB1_PARAMS].value.s ||
         !cfg[K_DINIT_DB2_PARAMS].value.s)) {
        fprintf(stderr, "Path/Params for dinit are not set in the config file! Exiting...\n");
        ok = 0;
    }
    if (cfg[K_CHECK_HDD_AVAILABILITY].value.i == 1 &&
        (!cfg[K_MME_MEDIA_LINK].value.s || !cfg[K_MME_MEDIA_REAL].value.s)) {
        fprintf(stderr, "Paths to media files are not set in the config file! Exiting...\n");
        ok = 0;
    }
    if (!cfg[K_SCRIPT_PATH].value.s) {
        fprintf(stderr, "The path to the update scripts is not set in the config file! Exiting...\n");
        ok = 0;
    }
    if (!ok)
        exit(1);
    supervise();
    if ((dpp = dispatch_create()) == NULL) {
        mlog(64, 0, "Unable to allocate dispatch handle.");
    } else {
        memset(&rattr, 0, sizeof rattr);
        rattr.nparts_max = 1;
        rattr.msg_max_size = 2048;
        iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs, _RESMGR_IO_NFUNCS, &io_funcs);
        io_funcs.read = io_read;
        io_funcs.devctl = io_devctl;
        iofunc_attr_init(&attr, S_IFNAM | 0666, NULL, NULL);
        attr.nbytes = 256;
        if (resmgr_attach(dpp, &rattr, "/dev/mmelauncher", _FTYPE_ANY, 0, &connect_funcs, &io_funcs, &attr) == -1) {
            mlog(64, 0, "Unable to attach name.");
        } else {
            ctp = dispatch_context_alloc(dpp);
            goto run;
        }
    }
    mlog(64, 0, "Could not create interface %s. Exiting now!", "/dev/mmelauncher");
    {
        void (*quit)(int) = exit;
        quit(1);
    }
run:
    if ((ctp = dispatch_block(ctp)) == NULL) {
        mlog(64, 0, "dispatch_block error. Exiting now!");
        exit(1);
    }
    mlog(18, 0, "Message received");
    dispatch_handler(ctp);
    goto run;
}
