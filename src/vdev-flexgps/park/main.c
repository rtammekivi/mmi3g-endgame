#define THREAD_POOL_PARAM_T dispatch_context_t
#include <errno.h>
#include <stdarg.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/neutrino.h>
#include <sys/trace.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/slog.h>
#include "flexgps.h"

#define HB_SLOG_CODE(minor) ((minor) << 20 | 20001)

void hb_slogf(int code, int severity, const char *fmt, ...);
void hb_error(const char *fmt, ...);
void hb_info(const char *fmt, ...);

struct FlexGPS_SioCfg {
    int debugOn;
    int waitMs;
    int resetMode;
};

extern const char _QNX_info[256] __asm__("s_08085458");
extern const char s_ProcessStarted[] __asm__("s_080855a0");
extern const char s_ProcessTerminated[] __asm__("s_080855bc");
extern const char s_Version[] __asm__("s_080855dc");
extern const char s_rb[] __asm__("s_08085610");

extern int signals[] __asm__("d_0808d724");
extern char *FlexGPS_DevPath __asm__("d_0808d720");
extern char *FlexGPS_DevNames[] __asm__("d_0808d6e4");
extern char *FlexGPS_SioName __asm__("d_08092c80");
extern char *FlexGPS_DbgName __asm__("d_08092c84");
extern char *FlexGPS_CfgName __asm__("d_08092d38");
extern char *FlexGPS_ConfigFile __asm__("d_0808e634");
extern int DbgLvl __asm__("d_08092c78");
extern struct FlexGPS_SioCfg FlexGPS_SioCfg __asm__("d_08092c58");
extern resmgr_connect_funcs_t FlexGPS_ConnectFuncs __asm__("d_0808e63c");
extern resmgr_io_funcs_t FlexGPS_IoFuncs __asm__("d_0808e660");
extern iofunc_attr_t FlexGPS_Attr[2] __asm__("d_08092c88");

void hb_signal_handler(int sig);
int FlexGPS_ParseOptions(int argc, char *argv[]) __asm__("FUN_0804c720");
int initFlexGPS(int fd, int (*bootMode)(int), int (*resetPin)(int), int resetMode, FILE *cfg) __asm__("FUN_08047ae0");
int GPS_SetGPSBootMode(int mode);
int GPS_ResetPinActivate(int on);
int gpsSioOpen(const char *name);
int gpsDevCreate(int fd, int dbgfd);
int ldc(const char *name);
const char **FlexGPS_getVersionInfo(void);
void FlexGPS_setTimestampCallback(int (*cb)(void));
int TimeAccess_ms(void) __asm__("FUN_0804c220");
int TimeAccess_Info(int fd, const char *who);
void *FlexGPS_DbgReopen(void *arg) __asm__("FUN_0804e260");
int flexgps_io_open(resmgr_context_t *ctp, io_open_t *msg, iofunc_attr_t *attr, void *extra);
int flexgps_io_read(resmgr_context_t *ctp, io_read_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_0804baa0");
int flexgps_io_write(resmgr_context_t *ctp, io_write_t *msg, iofunc_ocb_t *ocb);
int flexgps_io_devctl(resmgr_context_t *ctp, io_devctl_t *msg, iofunc_ocb_t *ocb) __asm__("FUN_0804a9e0");
int flexgps_io_close_ocb(resmgr_context_t *ctp, void *reserved, iofunc_ocb_t *ocb);

static void hb_process_started(void)
{
    hb_slogf(HB_SLOG_CODE(1), _SLOG_INFO, s_ProcessStarted, getpid());
    return;
}

static void hb_process_terminated(void)
{
    hb_slogf(HB_SLOG_CODE(2), _SLOG_INFO, s_ProcessTerminated, getpid());
    return;
}

static const char *hb_version(void)
{
    return s_Version;
}

static void hb_exit(int status)
{
    hb_process_terminated();
    exit(status);
}

static const char *hb_get_info(const char *key)
{
    size_t len;
    const char *p;
    const char *end;

    if (key != NULL) {
        len = strlen(key);
        p = _QNX_info;
        end = p + sizeof(_QNX_info);
        while (p < end && *p) {
            if (!strncmp(p, key, len) && p[len] == '=')
                return p + len + 1;
            p += strlen(p) + 1;
        }
    }
    return "?";
}

int main(int argc, char *argv[])
{
    thread_pool_attr_t pool_attr;
    resmgr_attr_t resmgr_attr;
    pthread_attr_t attr;
    int dbgLvl;
    FILE *cfg = NULL;
    dispatch_t *dpp;
    char **names;
    dispatch_context_t *ctp;
    thread_pool_t *tpp;
    const char **v;
    int i;
    int id;
    int fd;

    hb_process_started();
    hb_info("Label: %s QNX: %s built: %s Version: %s", hb_get_info("PLABEL"), hb_get_info("QNX_LABEL"),
            hb_get_info("DATE"), hb_version());
    for (i = 0; signals[i]; i++) {
        if (signal(signals[i], hb_signal_handler) == SIG_ERR)
            hb_error(" Could not attach signal %d (entry %d) errno %d <%s>", signals[i], i, errno, strerror(errno));
    }
    if ((FlexGPS_SioName = calloc(128, 1)) == NULL) {
        hb_error("Cannot allocate memory for GPS sio devicename");
        hb_exit(1);
    }
    if ((FlexGPS_DbgName = malloc(128)) == NULL) {
        hb_error("Cannot allocate memory for debug channel devicename");
        hb_exit(1);
    }
    if ((FlexGPS_CfgName = calloc(128, 1)) == NULL) {
        hb_error("Cannot allocate memory for gps config file devicename");
        hb_exit(1);
    }
    if ((FlexGPS_ConfigFile = calloc(128, 1)) == NULL) {
        hb_error("Cannot allocate memory for gps dynamic config file devicename");
        hb_exit(1);
    }
    if (FlexGPS_ParseOptions(argc, argv) != 0) {
        hb_error("Error in command line options");
        hb_exit(1);
    }
    if (*FlexGPS_CfgName == 0) {
        hb_error("No GPS config file specified");
    } else {
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "vdev-flexgps open GPS config file");
        cfg = fopen(FlexGPS_CfgName, s_rb);
        if (cfg == NULL) {
            hb_error("Cannot open gps configuration file <%s> reason <%s>", FlexGPS_CfgName, strerror(errno));
            hb_exit(1);
        }
        hb_error("vdev-flexgps GPS config file %s opened handel = %d ", FlexGPS_CfgName, cfg);
        TraceEvent(_NTO_TRACE_INSERTUSRSTREVENT, 0, "vdev-flexgps GPS config file opened");
    }
    if (DbgLvlInfo + 3 < DbgLvl)
        DbgLvl = DbgLvlInfo + 3;
    DbgLvl = DbgLvlInfo - DbgLvl + 3;
    if (access(FlexGPS_DevPath, F_OK) == 0) {
        hb_error(" unable to start Gps driver - drivers pathname %s still exist", FlexGPS_DevPath);
        printf("vdev-flexpgs: unable to start Gps driver - drivers pathname %s still exist\n", FlexGPS_DevPath);
        hb_exit(1);
    }
    fd = open(FlexGPS_DbgName, O_RDWR, 0);
    if (fd == -1) {
        DbgFd = fileno(stdout);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$ERR open debug device %s errno (%d)", FlexGPS_DbgName, errno);
        hb_error("ERROR open specified debug device %s - DEBUG MESSAGES WERE DISABLED", FlexGPS_DbgName);
        dbgLvl = DbgLvl;
        DbgLvl = DbgLvlInfo + 99;
        if (pthread_attr_init(&attr) != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS $ERR on pthread_attr_init attr_Connect_Debug_Device errno=- %d - %s\n", errno,
                      strerror(errno));
            return 1;
        }
        if (pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED) != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 3,
                      "FlexGPS $ERR on pthread_attr_setdetachstate attr_Connect_Debug_Device errno=- %d - %s\n",
                      errno, strerror(errno));
            return 1;
        }
        if (pthread_create(NULL, &attr, FlexGPS_DbgReopen, &dbgLvl) != 0) {
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: $ERR on pthread_create - %d - %s\n", errno,
                      strerror(errno));
            return 1;
        }
    } else {
        DbgFd = fd;
        DbgLvlOut(fd, DbgLvlInfo + 1, "\nFlexGPS opened debug device '%s' as %d\n", FlexGPS_DbgName, fd);
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Debuglevel verbose %d (default is %d)\n", DbgLvl, 1);
    }
    if (strcmp(FlexGPS_DbgName, "/dev/null") == 0) {
        DbgLvl = DbgLvlInfo + 99;
        hb_info("No debug channel specified - DEBUG MESSAGES WERE DISABLED");
    } else {
        printf("Debug filehandle = %X\n", DbgFd);
        printf("For further debug messages have a look at multicore output consoles '%s'\n", FlexGPS_DbgName);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Debuglevel LVL_ERR\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 2, "Debuglevel LVL_ERR_LOW\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 2, "Debuglevel LVL_WARN\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Debuglevel LVL_WARN_LOW\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 3, "Debuglevel LVL_INFO_HIGH\n");
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "Debuglevel LVL_INFO\n");
    DbgLvlOut(DbgFd, DbgLvlInfo, "Debuglevel LVL_INFO_LOW\n");
    v = FlexGPS_getVersionInfo();
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "FlexGPS_Drv Version = ");
    if (v != NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s  FlexGPS built @ %s, %s\n", v[0], v[1], v[2]);
        hb_info("%s  FlexGPS built @ %s, %s", v[0], v[1], v[2]);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, "  Additional: \n");
        for (i = 3; i < 11; i += 2) {
            if (v[i] != NULL && v[i + 1] != NULL) {
                DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s %s\n", v[i], v[i + 1]);
                hb_info("Driver uses %s %s", v[i], v[i + 1]);
            }
        }
        for (i = 11; v[i] != NULL; i++)
            DbgLvlOut(DbgFd, DbgLvlInfo + 1, "%s\n", v[i]);
        DbgLvlOut(DbgFd, DbgLvlInfo + 1, " |Ende\n");
    } else {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "$E unbekannt (errno = %d, Strings = %p)", errno, v);
        hb_info("$E unbekannt (errno = %d, Strings = %p)", errno, NULL);
    }
    if (*FlexGPS_ConfigFile != 0 && ldc(FlexGPS_ConfigFile) != 0)
        hb_error("Dynamic configuration specified but couldn't be loaded; proceeding anyway.\n");
    fd = gpsSioOpen(FlexGPS_SioName);
    if (fd == -1 || fd == 0) {
        hb_error(" Error Unable to open Gps serial port %s", FlexGPS_SioName);
        hb_exit(1);
    }
    if (gpsDevCreate(fd, DbgFd) != 0) {
        hb_error(" Error unable to configure Gps serail port");
        hb_exit(1);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: Gps sio configured - OK\n");
    if (initFlexGPS(fd, GPS_SetGPSBootMode, GPS_ResetPinActivate, FlexGPS_SioCfg.resetMode, cfg) != 0) {
        hb_error("Error on initFlexGPS - %d - %s", errno, strerror(errno));
        hb_exit(1);
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: initFlexGPS - OK\n");
    if ((dpp = dispatch_create()) == NULL) {
        hb_error(" Error unable to allocate dispatch handle");
        hb_process_terminated();
        return 1;
    }
    resmgr_attr.flags = 0;
    resmgr_attr.nparts_max = 3;
    resmgr_attr.msg_max_size = 512;
    resmgr_attr.other_func = NULL;
    resmgr_attr.reserved[0] = 0;
    resmgr_attr.reserved[1] = 0;
    resmgr_attr.reserved[2] = 0;
    resmgr_attr.reserved[3] = 0;
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &FlexGPS_ConnectFuncs, _RESMGR_IO_NFUNCS, &FlexGPS_IoFuncs);
    FlexGPS_IoFuncs.devctl = flexgps_io_devctl;
    FlexGPS_IoFuncs.read = flexgps_io_read;
    FlexGPS_IoFuncs.write = flexgps_io_write;
    names = FlexGPS_DevNames;
    FlexGPS_ConnectFuncs.open = flexgps_io_open;
    FlexGPS_IoFuncs.close_ocb = flexgps_io_close_ocb;
    for (i = 0; i < 2; i++) {
        iofunc_attr_init(&FlexGPS_Attr[i], S_IFCHR | 0666, NULL, NULL);
        id = resmgr_attach(dpp, &resmgr_attr, *names++, _FTYPE_ANY, 0, &FlexGPS_ConnectFuncs, &FlexGPS_IoFuncs,
                           &FlexGPS_Attr[i]);
    }
    if (id == -1) {
        hb_error(" Error unable to attach device name");
        hb_process_terminated();
        return 1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: Attached device Path =%s\n", FlexGPS_DevPath);
    memset(&pool_attr, 0, sizeof(pool_attr));
    pool_attr.handle = dpp;
    pool_attr.context_alloc = dispatch_context_alloc;
    pool_attr.block_func = dispatch_block;
    pool_attr.unblock_func = dispatch_unblock;
    pool_attr.handler_func = dispatch_handler;
    pool_attr.context_free = dispatch_context_free;
    pool_attr.lo_water = 1;
    pool_attr.hi_water = 6;
    pool_attr.increment = 1;
    pool_attr.maximum = 50;
    if ((tpp = thread_pool_create(&pool_attr, POOL_FLAG_EXIT_SELF)) == NULL) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s: Unable to initialize thread pool.", argv[0]);
        return 1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "initialize thread pool - OK");
    tpp->flags &= ~POOL_FLAG_EXIT_SELF;
    if (thread_pool_start(tpp) == -1) {
        DbgLvlOut(DbgFd, DbgLvlInfo + 3, "%s: thread_pool_start: ", argv[0]);
        return 1;
    }
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "threas pool start - OK");
    DbgLvlOut(DbgFd, DbgLvlInfo + 1, "vdev-flexpgs: now running...\n");
    FlexGPS_setTimestampCallback(TimeAccess_ms);
    TimeAccess_Info(DbgFd, "FlexGPS main()");
    free(FlexGPS_SioName);
    free(FlexGPS_DbgName);
    free(FlexGPS_CfgName);
    ctp = dispatch_context_alloc(dpp);
    for (;;) {
        if ((ctp = dispatch_block(ctp)) == NULL)
            hb_error("dispatch_block failed: %s", strerror(errno));
        if (dispatch_handler(ctp) != 0)
            break;
    }
    hb_error("dispatch_handler: %s ", strerror(errno));
    hb_process_terminated();
    return 0;
}
