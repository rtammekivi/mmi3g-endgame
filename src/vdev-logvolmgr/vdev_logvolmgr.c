#include <errno.h>
#include <process.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/slog.h>
#include "io_resmgr.h"
#include "lvm.h"
#include "lvm_slog.h"
#include "lvm_term.h"
#include "res_callback.h"
#include "res_env.h"
#include "res_filedb.h"
#include "res_filedef.h"
#include "res_list.h"
#include "res_package.h"
#include "res_storagedev.h"
#include "vdev_logvolmgr.h"

extern char *__progname;
extern unsigned char slog_level __asm__("d_0806e4c4");

void lvm_slogi(int code, int severity, int count, ...)
{
    va_list ap;

    if (severity <= slog_level) {
        va_start(ap, count);
        if (slogi(code, severity, count, ap) == -1)
            perror("Fatal: Could not write slog event");
        va_end(ap);
    }
}

void lvm_slogb(int code, int severity, void *data, int size)
{
    if (severity <= slog_level) {
        if (slogb(code, severity, data, size) == -1)
            perror("Fatal: Could not write slog event");
    }
}

void lvm_vslog(int code, int severity, const char *fmt, va_list ap)
{
    int len = strlen(__progname);
    char *text;
    int ret;

    if (severity <= slog_level) {
        text = malloc(len + strlen(fmt) + 3);
        if (text != NULL) {
            strcpy(text, __progname);
            text[len] = ':';
            text[len + 1] = ' ';
            strcpy(text + len + 2, fmt);
            ret = vslogf(code, severity, text, ap);
            free(text);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void lvm_slog(int code, int severity, const char *fmt, ...)
{
    int len = strlen(__progname);
    va_list ap;
    char *text;
    int ret;

    if (severity <= slog_level) {
        text = malloc(len + strlen(fmt) + 3);
        if (text != NULL) {
            strcpy(text, __progname);
            text[len] = ':';
            text[len + 1] = ' ';
            strcpy(text + len + 2, fmt);
            va_start(ap, fmt);
            ret = vslogf(code, severity, text, ap);
            va_end(ap);
            free(text);
            if (ret == -1)
                perror("Fatal: Could not write slog event");
        }
    }
}

void lvm_slog_error(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_ERROR, fmt, ap);
    va_end(ap);
}

void lvm_slog_warning(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_WARNING, fmt, ap);
    va_end(ap);
}

void lvm_slog_info(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    lvm_vslog(LVM_SLOG_CODE, _SLOG_INFO, fmt, ap);
    va_end(ap);
}

void lvm_slog_started(void)
{
    lvm_slog(LVM_SLOG_STARTED | LVM_SLOG_CODE, _SLOG_INFO, "process started PID=0x%08X", getpid());
}

void lvm_slog_terminated(void)
{
    lvm_slog(LVM_SLOG_TERMINATED | LVM_SLOG_CODE, _SLOG_INFO, "process terminated PID=0x%08X", getpid());
}

int lvm_check_utilities_present(void)
{
    int ret = 0;

    if (lvm_utilities[0].path != NULL && access(lvm_utilities[0].path, X_OK) != 0) {
        LVM_TRACE(LVM_LOG_ERROR, 146, "WARNING: utility %s is missing\n", lvm_utilities[0].path);
        ret = -1;
    }
    return ret;
}

void lvm_exit(int status)
{
    if (lvm_running)
        io_resmgr_cleanup();
    lvm_slog_terminated();
    exit(status);
}

void lvm_on_signal(int signo)
{
    lvm_slog(LVM_SLOG_SIGNAL | LVM_SLOG_CODE, _SLOG_INFO, "Got Signal (%d)", signo);
    if (lvm_running)
        io_resmgr_cleanup();
    lvm_slog_terminated();
    exit(0);
}

static inline const char *lvm_ident(const char *name)
{
    int len = strlen(name);
    const char *p = lvm_ident_text;
    const char *end = p + LVM_IDENT_SIZE;

    while (p < end && *p != '\0') {
        if (strncmp(p, name, len) == 0 && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return "?";
}

int main(int argc, char **argv)
{
    int c;
    int i;

    lvm_slog_started();
    lvm_slog_info("Label: %s QNX: %s Built: %s", lvm_ident("PLABEL"), lvm_ident("QNX_LABEL"), lvm_ident("DATE"));
    for (i = 0; lvm_signals[i] != 0; i++) {
        if (signal(lvm_signals[i], lvm_on_signal) == SIG_ERR)
            lvm_slog_error("Could not attach signal %d (entry %d) errno %d <%s>", lvm_signals[i], i, errno, strerror(errno));
    }
    printf("vdev-logvolmgr: process starting\n");
    while ((c = getopt(argc, argv, "fvtscrlmhkUHDRAbC:S:dK:p:M:zQTP:n:B:auW:w:jiJL:gEY:")) != -1) {
        switch (c) {
        case 'f':
            res_env_set_global(0x4000000);
            break;
        case 'v':
            if (lvm_loglevel > 0)
                lvm_loglevel--;
            break;
        case 't':
            lvm_term_run();
            exit(0);
        case 'c':
            res_env_set_global(4);
            break;
        case 'r':
            res_env_set_global(8);
            break;
        case 'l':
            res_env_set_global(1);
            break;
        case 'm':
            if (freopen("/hbsystem/multicore/navi/p", "w", stdout) == NULL) {
                printf("Failed to redirect stdout to multicore\n");
                lvm_exit(-3);
            }
            break;
        case 'h':
            res_env_set_global(0x400);
            break;
        case 'k':
            res_env_set_global(0x80);
            break;
        case 'U':
            res_env_set_global(0x10);
            break;
        case 'H':
            res_env_set_global(0x100);
            break;
        case 'D':
            res_env_set_global(0x20);
            break;
        case 'R':
            res_env_set_global(0x1000);
            break;
        case 'A':
            res_env_set_global(0x8000);
            break;
        case 'b':
            res_env_set_global(2);
            break;
        case 'M':
            if (freopen(optarg, "w", stdout) == NULL) {
                printf("Failed to redirect stdout to %s\n", optarg);
                lvm_exit(-3);
            }
            break;
        case 'z':
            res_env_set_global(0x4000);
            break;
        case 'S':
            res_env_set_script(optarg);
            res_env_set_global(0x800);
            break;
        case 'O':
            res_env_set_option(atoi(optarg));
            break;
        case 'd':
            res_env_set_global(0x40);
            break;
        case 'p':
            if (optarg != NULL) {
                res_env_set_persistent_types(optarg);
            } else {
                printf("Invalid persistent types.\n");
                exit(-1);
            }
            break;
        case 'P':
            if (optarg != NULL) {
                res_env_set_persistency_dir(optarg);
            } else {
                printf("Invalid persistency directory.\n");
                exit(-1);
            }
            break;
        case 'C':
            res_env_set_checkpoint_dir(optarg);
            break;
        case 'K':
            if (optarg != NULL)
                res_env_set_key(optarg);
            break;
        case 'Q':
            res_env_set_global(0x10000);
            break;
        case 'I':
            res_env_set_global(0x2000);
            break;
        case 'n':
            res_env_set_limit(strtoull(optarg, NULL, 0));
            break;
        case 'B':
            if (optarg != NULL)
                res_env_set_acios_db(optarg);
            break;
        case 'a':
            res_env_set_global(0x20000);
            break;
        case 'u':
            if (optarg != NULL)
                res_env_set_global(0x40000);
            break;
        case 'i':
            res_env_set_global(0x200000);
            LVM_TRACE(LVM_LOG_ERROR, 380, "Won't install unscrambled packages.\n");
            break;
        case 'W':
            if (optarg != NULL) {
                const char *list = optarg;
                int n = strlen(list);

                do {
                    if (n > 0)
                        n--;
                    if (list[n] == 'p') {
                        res_env_set_global(0x80000);
                        LVM_TRACE(LVM_LOG_ERROR, 400, "Will reject unscrambled packages.\n");
                    }
                    if (list[n] == 'f') {
                        res_env_set_global(0x100000);
                        LVM_TRACE(LVM_LOG_ERROR, 406, "Will reject unscrambled filedefs.\n");
                    }
                } while (n > 0);
            }
            break;
        case 'w':
            if (optarg != NULL) {
                res_env_clear_global(0x80);
                res_env_set_repair_devices(optarg);
            }
            break;
        case 'j':
            res_env_set_global(0x400000);
            break;
        case 'J':
            res_env_set_global(0x800000);
            break;
        case 'L':
            if (optarg != NULL)
                res_env_set_dbc_utility(optarg);
            break;
        case 'g':
            res_env_set_global(0x1000000);
            break;
        case 'E':
            res_env_set_global(0x2000000);
            break;
        case 'Y':
            if (optarg != NULL)
                res_env_set_sync_mode(strtol(optarg, NULL, 0));
            break;
        default:
            printf("Invalid option specified (%c)\n", c);
            exit(-2);
        }
    }
    if (access("/mnt/lvm/comif/console", R_OK) == 0) {
        LVM_TRACE(LVM_LOG_ERROR, 473, "vdev-logvolmgr is already running.\n");
        exit(-10);
    }
    lvm_running = 1;
    res_list_init();
    res_storagedev_init(res_cb_on_object_create);
    res_filedb_init(res_cb_on_object_create);
    res_package_init(res_cb_on_object_create);
    res_filedef_init(res_cb_on_object_create);
    res_env_startup();
    io_resmgr_start("/mnt/lvm");
    for (;;)
        sleep(10);
}
