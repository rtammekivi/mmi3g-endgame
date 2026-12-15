#ifndef HBSRVSTR_H
#define HBSRVSTR_H

#include "qnx.h"

typedef struct {
    int cmd;
    int action;
    int package;
} starter_cmd;

typedef struct {
    unsigned requested;
    unsigned state;
    char name[256];
    unsigned entryAction;
    char entryArg[256];
    unsigned exitAction;
    char exitArg[256];
} package_info;

typedef struct {
    unsigned package;
    unsigned char blocking;
    char rest[0x30b];
} package_info_blk;

typedef struct {
    int reserved[3];
    int interval;
} interface_check;

typedef struct {
    unsigned package;
    unsigned index;
    char name[0xf4];
    interface_check check;
} interface_info;

typedef struct {
    unsigned major;
    unsigned minor;
    unsigned reserved[2];
} core_version;

typedef struct {
    unsigned short minor;
    unsigned short major;
} __attribute__((aligned(4))) config_id;

#define DCMD_HBSRVSTR_GET_CORE_VERSION      __DIOF(_DCMD_MISC, 1, core_version)
#define DCMD_HBSRVSTR_GET_CONFIG_ID         __DIOF(_DCMD_MISC, 3, config_id)
#define DCMD_HBSRVSTR_GET_PACKAGE_COUNT     __DIOF(_DCMD_MISC, 4, int)
#define DCMD_HBSRVSTR_GET_INTERFACE_COUNT   __DIOF(_DCMD_MISC, 5, int)
#define DCMD_HBSRVSTR_COMMAND               __DIOT(_DCMD_MISC, 6, starter_cmd)
#define DCMD_HBSRVSTR_GET_PACKAGE_INFO      __DIOTF(_DCMD_MISC, 7, package_info)
#define DCMD_HBSRVSTR_GET_INTERFACE_INFO    __DIOTF(_DCMD_MISC, 8, interface_info)
#define DCMD_HBSRVSTR_WAIT_ALL_PACKAGES     __DIOF(_DCMD_MISC, 9, unsigned)
#define DCMD_HBSRVSTR_GET_PACKAGE_INFO_BLK  __DIOTF(_DCMD_MISC, 11, package_info_blk)

const char *packageStateNames[] = {
    "IDLE", "STARTING", "RESTARTING", "STARTED_ERROR", "RUN", "TERMINATED_NORMAL", "TERMINATED_ERROR", "STOP",
    "SHUTDOWN", "DONE", "INVALID"
};
const char *interfaceStateNames[] = { "IDLE", "AVAIL", "NOT_AVAIL", "INVALID" };
const char *stateNames[] = { "IDLE", "STARTING", "RUN", "STOP", "INVALID" };
const char *entryActionNames[] = { "NONE", "CHANGE WORKING DIRECTORY to", "REDIRECT STDIO to", "GOTO BACKGROUND" };
const char *exitActionNames[] = { "IGNORE (let run)", "send SIGTERM", "send SIGKILL" };
const char *restartNames[] = {
    "IGNORE (don't restart)", "IGNORE (keep interfaces)", "RESTART WHEN NO ERROR", "RESTART ON ERROR",
    "RESTART ALWAYS", "SHUTDOWN SYSTEM"
};
const char *startModeNames[] = {
    "BACKGROUND", "BACKGROUND (silent)", "FOREGROUND", "FOREGROUND (silent)", "DAEMON MODE", "DAEMON MODE (silent)",
    "DETACHED DAEMON MODE", "DETACHED DAEMON MODE (silent)"
};

#endif
