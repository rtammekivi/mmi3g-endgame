#include <devctl.h>
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "trace.h"

#ifdef __USAGE
%C flashFile

flashFile:
 INIC flash file (e.g. *.ipf)
#endif

#define DCMD_FLASH_START __DION(_DCMD_MISC, 1)
#define DCMD_FLASH_STOP __DION(_DCMD_MISC, 2)
#define DCMD_FLASH_PROGRAM __DION(_DCMD_MISC, 3)
#define DCMD_FLASH_LOAD __DIOT(_DCMD_MISC, 4, char[200])
#define DCMD_FLASH_PROGRESS __DIOTF(_DCMD_MISC, 5, unsigned char)

#define FLASH_FINISHED 200
#define FLASH_ERROR 201

#undef TRACE
#undef TRACE_ERROR
#undef TRACE_INFO
#define TRACE(lvl, fmt, args...) \
    { \
        if (TRACE_DEFAULT->level > (lvl)) { \
            printf("%08u: ", traceGetTime(TRACE_DEFAULT)); \
            printf(fmt , ## args); \
        } \
    }

#define TRACE_ERROR(fmt, args...) TRACE(TRACE_LEVEL_ERROR, fmt , ## args)
#define TRACE_INFO(fmt, args...) TRACE(TRACE_LEVEL_INFO, fmt , ## args)

static void signalHandler(int sig);
static void cleanup(int status);
static const char *getInfo(const char *key);

static int signals[] = { SIGTERM, SIGINT, SIGHUP, SIGALRM, SIGSEGV, SIGBUS, SIGABRT, 0 };
static char flashFile[200] = "";
static int fd = -1;
static const char *signalName;
Trace *TRACE_DEFAULT;

const char _QNX_info_inic_flasher[256] =
    "NAME=inic-flasher\0"
    "DATE=2006/10/17_09-41-57_UTC\0"
    "HOST=OEKAP84H\0"
    "USER=TLink\0"
    "PLABEL=PL_qnx_inic-flasher_06422A\0"
    "QNX_VERSION=630\0"
    "QNX_LABEL=RL_qnx_os_630SP2_PSP8_TDK11_06222A\0"
    "GCC_VERSION=2.95.3\0"
    "CPU=sh";

int main(int argc, char *argv[])
{
    int i;
    int ret;
    unsigned char progress;

    for (i = 0; signals[i] != 0; i++)
        signal(signals[i], SIG_IGN);
    for (i = 0; signals[i] != 0; i++)
        signal(signals[i], signalHandler);

    TRACE_DEFAULT = traceInit(20001, 0, 1);
    if (TRACE_DEFAULT == NULL) {
        perror("Unable to create trace instance\n");
        exit(-1);
    }
    traceSetLevel(TRACE_DEFAULT, 7);

    TRACE_INFO("Label: %s\n", getInfo("PLABEL"));
    TRACE_INFO("QNX  : %s\n", getInfo("QNX_LABEL"));
    TRACE_INFO("Built: %s\n", getInfo("DATE"));

    if (argv[optind] != NULL) {
        strcpy(flashFile, argv[optind]);
        fd = open("/dev/inic/flasher", O_RDWR);
        if (fd < 0) {
            TRACE_ERROR("Error in opening flash driver (%s)\n", strerror(errno));
            fd = -1;
        } else if ((ret = devctl(fd, DCMD_FLASH_START, NULL, 0, NULL)) != EOK) {
            TRACE_ERROR("Error in starting flash process (%s)\n", strerror(errno));
        } else {
            TRACE_INFO("Flash process started\n");
            if ((ret = devctl(fd, DCMD_FLASH_LOAD, flashFile, strlen(flashFile) + 1, NULL)) != EOK) {
                TRACE_ERROR("Error in loading flash file '%s' (%s)\n", flashFile, strerror(errno));
            } else {
                TRACE_INFO("Flash file loaded\n");
                if (devctl(fd, DCMD_FLASH_PROGRAM, NULL, 0, NULL) != EOK) {
                    TRACE_ERROR("Error in programming flash (%s)\n", strerror(errno));
                } else {
                    progress = 10;
                    TRACE_INFO("Flash programming initiated\n");
                    while (1) {
                        if (devctl(fd, DCMD_FLASH_PROGRESS, &progress, 1, NULL) != EOK) {
                            TRACE_ERROR("Error in checking flash progress (%s)\n", strerror(errno));
                            break;
                        }
                        if (progress == FLASH_FINISHED) {
                            TRACE_INFO("Flash process finished\n");
                            break;
                        }
                        if (progress == FLASH_ERROR) {
                            TRACE_INFO("Flash process error\n");
                            break;
                        }
                        TRACE_INFO("Flash progress: %u\n", progress);
                        progress += 10;
                        if (progress > 100)
                            progress = 100;
                    }
                }
            }
            if (devctl(fd, DCMD_FLASH_STOP, NULL, 0, NULL) != EOK) {
                TRACE_ERROR("Error in stopping flash process (%s)\n", strerror(errno));
            } else {
                TRACE_INFO("Flash process stopped\n");
            }
        }
    }
    cleanup(0);
    return 1;
}

static void signalHandler(int sig)
{
    switch (sig) {
    case SIGTERM:
        signalName = "SIGTERM";
        break;
    case SIGINT:
        signalName = "SIGINT";
        break;
    case SIGHUP:
        signalName = "SIGHUP";
        break;
    case SIGALRM:
        signalName = "SIGALRM";
        break;
    case SIGSEGV:
        signalName = "SIGSEGV";
        break;
    case SIGBUS:
        signalName = "SIGBUS";
        break;
    case SIGABRT:
        signalName = "SIGABRT";
        break;
    default:
        signalName = "?";
        break;
    }
    TRACE_ERROR("Got hit with signal %d (%s)\n", sig, signalName);
    if (sig == SIGSEGV || sig == SIGBUS)
        signal(sig, SIG_DFL);
    else if (sig == SIGALRM)
        cleanup(1);
    else
        cleanup(0);
}

static void cleanup(int status)
{
    if (fd != -1)
        close(fd);
    exit(status);
}

static const char *getInfo(const char *key)
{
    int len;
    const char *p;
    const char *end;

    len = strlen(key);
    p = _QNX_info_inic_flasher;
    end = p + sizeof(_QNX_info_inic_flasher);
    while (p < end && *p) {
        if (!strncmp(p, key, len) && p[len] == '=')
            return p + len + 1;
        p += strlen(p) + 1;
    }
    return "?";
}
