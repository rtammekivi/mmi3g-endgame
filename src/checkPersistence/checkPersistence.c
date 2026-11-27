#include "qnx.h"

struct config {
    char *path;
    char *device;
    char *length;
    char *pst_backup;
    char *pst_path;
    char *fsc_path;
    char *fsc_backup;
    char *splash_backup;
    char *splash;
    int timeout;
    int copy;
};

char *mount_opts[] = { "path", "device", "timeout", "length", NULL };
char *backup_opts[] = { "PSTBackup", "PSTPath", "FSCPath", "FSCBackup", "Splashscreen", "SplashscreenBackup", NULL };

static int make_link(const char *src, const char *dst)
{
    int ret;
    char cmd[256];

    ret = 0;
    snprintf(cmd, 255, "ln -s %s %s", src, dst);
    ret = system(cmd) == 0;
    return ret;
}

static int make_dir(const char *path)
{
    int ret;
    int err;

    ret = -1;
    ret = mkdir(path, 0755);
    if (ret != 0) {
        err = errno;
        printf("checkPersistence: Error creating folder '%s', errno=%d\n", path, err);
    }
    return ret;
}

static void make_dirs(const char *base)
{
    char path[256];
    char *p;

    if (base != NULL) {
        p = path + strlen(base);
        strcpy(path, base);
        *p = '/';
        p++;
        strcpy(p, "bundledata");
        make_dir(path);
        strcpy(p, "syslog");
        make_dir(path);
        strcpy(p, "syslog/core");
        make_dir(path);
        strcpy(p, "syslog/irc");
        make_dir(path);
        strcpy(p, "syslog/errlog");
        make_dir(path);
        strcpy(p, "navi");
        make_dir(path);
        strcpy(p, "navi/db");
        make_dir(path);
        strcpy(p, "navi/flash");
        make_dir(path);
        strcpy(p, "navi/nobss");
        make_dir(path);
        strcpy(p, "TraceScopes");
        make_dir(path);
        strcpy(p, "FSC");
        make_dir(path);
    }
}

static int restore_splash(const char *src, const char *dst, int copy)
{
    int fd;
    int ret;
    char cmd[256];

    fd = open(src, O_RDONLY);
    ret = 0;
    if (fd == -1) {
        if (errno == ENOENT)
            fprintf(stderr, "checkPersistence: ERROR: No backup of splashscreen found ('%s')\n", src);
    } else if (copy) {
        snprintf(cmd, 255, "%s %s %s", "cp -V", src, dst);
        system(cmd);
        ret = 1;
    } else {
        ret = make_link(src, dst);
    }
    return ret;
}

static int restore_persistence(const char *src, const char *dst)
{
    int fd;
    int ret;
    char cmd[256];

    fd = open(src, O_RDONLY);
    ret = 0;
    if (fd == -1) {
        if (errno == ENOENT)
            fprintf(stderr, "checkPersistence: ERROR: No backup of persistency found ('%s')\n", src);
    } else {
        snprintf(cmd, 255, "%s %s %s", "cp -V", src, dst);
        system(cmd);
        ret = 1;
    }
    return ret;
}

static int restore_fsc(const char *src, const char *dst)
{
    int fd;
    int ret;
    char cmd[256];

    fd = open(src, O_RDONLY);
    ret = 0;
    if (fd == -1) {
        if (errno == ENOENT)
            fprintf(stderr, "checkPersistence: ERROR: No backup of FSC found ('%s')\n", src);
    } else {
        snprintf(cmd, 255, "cp -V %s/* %s", src, dst);
        ret = system(cmd) == 0;
    }
    return ret;
}

int main(int argc, char *argv[])
{
    int c;
    int idx;
    int n;
    char *opts;
    char *value;
    struct config cfg;
    int ret;
    int timeout;
    int fd;
    char cmd[256];
    int rc;

    n = 0;
    memset(&cfg, 0, sizeof(cfg));
    ret = 1;
    while ((c = getopt(argc, argv, "p:b:c")) != -1) {
        switch (c) {
        case 'p':
            opts = optarg;
            while (*opts) {
                idx = getsubopt(&opts, mount_opts, &value);
                if (value == NULL) {
                    n = -1;
                } else {
                    switch (idx) {
                    case 0:
                        cfg.path = value;
                        n++;
                        break;
                    case 1:
                        cfg.device = value;
                        n++;
                        break;
                    case 2:
                        cfg.timeout = strtol(value, NULL, 10);
                        n++;
                        break;
                    case 3:
                        cfg.length = value;
                        n++;
                        break;
                    default:
                        fprintf(stderr, "checkPersistence: unknown argument '%s'\n", value);
                        n = -1;
                        break;
                    }
                }
            }
            break;
        case 'b':
            opts = optarg;
            while (*opts) {
                idx = getsubopt(&opts, backup_opts, &value);
                if (value == NULL) {
                    n = -1;
                } else {
                    switch (idx) {
                    case 0:
                        cfg.pst_backup = value;
                        n++;
                        break;
                    case 1:
                        cfg.pst_path = value;
                        n++;
                        break;
                    case 2:
                        cfg.fsc_path = value;
                        n++;
                        break;
                    case 3:
                        cfg.fsc_backup = value;
                        n++;
                        break;
                    case 4:
                        cfg.splash = value;
                        n++;
                        break;
                    case 5:
                        cfg.splash_backup = value;
                        n++;
                        break;
                    default:
                        fprintf(stderr, "checkPersistence: unknown argument '%s'\n", value);
                        n = -1;
                        break;
                    }
                }
            }
        case 'c':
            cfg.copy = 1;
            break;
        }
    }
    if (n < 10) {
        fprintf(stderr, "checkPersistence: not enough arguments provided\n", argc);
        exit(1);
    }
    timeout = cfg.timeout;
    while (timeout > 0)
        timeout -= timeout - sleep(timeout);
    fd = open(cfg.path, O_RDONLY);
    if (fd == -1) {
        if (errno == ENOENT) {
            fprintf(stderr, "checkPersistence: %s has not been mounted by devf-generic after %d seconds: formatting %s\n",
                    cfg.path, cfg.timeout, cfg.device);
            snprintf(cmd, 256, "flashctl -e -f -m -v -l %s -n %s -p %s", cfg.length, cfg.path, cfg.device);
            rc = system(cmd);
            char status[100] = { 0 };
            char echo[256];
            if (rc == 0) {
                fprintf(stderr, "checkPersistence: formatting with '%s' successfull\n", cmd);
                make_dirs(cfg.path);
                if (restore_persistence(cfg.pst_backup, cfg.pst_path)) {
                    fprintf(stderr, "checkPersistence: success restoring neccessary data in %s\n", cfg.path);
                    strcat(status, "|HMI");
                } else {
                    fprintf(stderr, "checkPersistence: ERROR restoring neccessary data from %s\n", cfg.pst_backup);
                }
                if (restore_fsc(cfg.fsc_backup, cfg.fsc_path)) {
                    fprintf(stderr, "checkPersistence: success restoring FSC data from %s\n", cfg.fsc_backup);
                    strcat(status, "|FSC");
                } else {
                    fprintf(stderr, "checkPersistence: ERROR restoring FSC data from %s\n", cfg.fsc_backup);
                }
                if (restore_splash(cfg.splash_backup, cfg.splash, cfg.copy)) {
                    fprintf(stderr, "checkPersistence: success restoring splashscreen from %s\n", cfg.splash_backup);
                    strcat(status, "|Splash");
                } else {
                    fprintf(stderr, "checkPersistence: ERROR restoring splashscreen from %s\n", cfg.splash_backup);
                }
            } else {
                fprintf(stderr, "checkPersistence: error formatting with '%s'...\n", cmd);
                strcat(status, "FAILED");
            }
            snprintf(echo, 256, "echo '%s' > /tmp/efs-persist_formatted", status);
            system(echo);
        }
    } else {
        ret = 0;
    }
    return ret;
}
