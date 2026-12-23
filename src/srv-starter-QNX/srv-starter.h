#ifndef SRV_STARTER_H
#define SRV_STARTER_H

#include <stdio.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/siginfo.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define NOTIFY_NO_CHANGE (-1)
#define NOTIFY_PATHSPACE_CHANGED (-2)
#define NOTIFY_CHILD_DEATH (-3)
#define NOTIFY_DAEMON_DEATH (-4)
#define NOTIFY_REQUEST_PACKAGES (-5)
#define NOTIFY_TIMEOUT_IF_WATCH (-6)

typedef struct {
    int priority;
    int observe;
    unsigned verbose;
    int debug;
    int status;
    FILE *dbg;
    FILE *err;
} config_t;

extern config_t config __asm__("d_0804e0bc");

typedef struct {
    int action;
    char *param;
} action_t;

typedef struct {
    int state;
    int checkState;
    char *name;
    int checkInterval;
    int restarts;
    int process;
    int number;
} interface_t;

typedef struct {
    int state;
    int request;
    int pid;
    int startCount;
    char *name;
    char *args;
    char *resArgs;
    unsigned startParam;
    int onTerminate;
    int shutdown;
    int prio;
    unsigned *requires;
    unsigned requiresCount;
    unsigned *provides;
    unsigned providesCount;
    unsigned *environment;
    unsigned environmentCount;
    int number;
} process_t;

typedef struct {
    int state;
    int request;
    char *name;
    action_t entry;
    action_t exit;
    unsigned *processes;
    unsigned processCount;
    unsigned running;
    int number;
    unsigned *requires;
    unsigned requiresCount;
} package_t;

typedef struct {
    char *name;
    char *label;
    char *value;
    int number;
} environment_t;

typedef struct {
    unsigned count;
    interface_t *tab;
} interface_tab;

typedef struct {
    unsigned count;
    process_t *tab;
} process_tab;

typedef struct {
    unsigned count;
    package_t *tab;
} package_tab;

typedef struct {
    unsigned count;
    environment_t *tab;
} environment_tab;

typedef struct watch_entry {
    struct watch_entry *next;
    uint64_t lastCheck;
    int interface;
    int process;
} watch_entry;

typedef struct ctrl_entry {
    struct ctrl_entry *next;
    int request;
    int process;
    int package;
} ctrl_entry;

typedef struct {
    unsigned short minor;
    unsigned short major;
} config_id;

struct sconfig {
    char *file;
    char *doc;
    char *section[5];
    char *version;
    unsigned size;
    unsigned docVersion;
    union {
        unsigned id;
        config_id part;
    } configId;
    unsigned processCount;
    unsigned interfaceCount;
    unsigned environmentCount;
    unsigned packageCount;
    int restartMax;
    interface_tab interfaces;
    process_tab processes;
    package_tab packages;
    environment_tab environments;
    watch_entry *watchPool;
    watch_entry *watchList;
    watch_entry *watchFree;
    unsigned watchCount;
    ctrl_entry *ctrlPool;
    ctrl_entry *ctrlList;
    ctrl_entry *ctrlFree;
    unsigned ctrlCount;
};

typedef struct {
    int major;
    int minor;
    int configMajor;
    int configMinor;
} version_info;

struct resmgr {
    dispatch_t *dpp;
    dispatch_context_t *ctp;
    struct starter_ocb *ocbs;
    int coid;
    int ifAvailCode;
    int pkgChangedCode;
    int changedPackage;
    int pathspaceCode;
    int deathCode;
    struct sigevent pathspaceEvent;
    struct sigevent deathEvent;
    version_info version;
    char *statusMsg;
};

struct starter_info {
    iofunc_attr_t attr;
    pid_t pid;
    pthread_t tid;
    int pathspaceNotify;
    int daemonDeathNotify;
    int triggered;
    int running;
    struct resmgr resmgr;
    struct sconfig sconfig;
};

typedef struct starter_ocb {
    iofunc_ocb_t hdr;
    int rcvid;
    int state;
    int *packageRunning;
    int *package;
    char *interfaceStates;
    char *waitingInterfaces;
    int pad30;
    struct starter_ocb *next;
    struct starter_ocb **prev;
    int pad3c;
} starter_ocb;

typedef struct {
    iofunc_attr_t attr;
    int number;
    package_t *package;
    struct starter_info *info;
    int pad64;
} package_attr;

typedef struct {
    int requested;
    int state;
    char name[256];
    int entryAction;
    char entryArg[256];
    int exitAction;
    char exitArg[256];
} package_info;

typedef struct {
    int interface;
    int state;
    char name[256];
    int checkInterval;
} interface_info;

typedef struct {
    unsigned package;
    unsigned interface;
} interface_request;

typedef struct {
    unsigned package;
    unsigned char blocking;
} package_request;

typedef struct {
    int command;
    int count;
    int packages[1];
} package_command;

typedef union {
    unsigned interfaces[1];
    package_command command;
    package_request request;
    package_info info;
    interface_request interfaceRequest;
    interface_info interface;
    version_info version;
    unsigned configId;
    int count;
} devctl_data;

#define DCMD_HBSRVSTR_VERSION 0x40100501
#define DCMD_HBSRVSTR_WAIT_INTERFACES 0x80040502
#define DCMD_HBSRVSTR_GET_CONFIGID 0x40040503
#define DCMD_HBSRVSTR_PACKAGE_COUNT 0x40040504
#define DCMD_HBSRVSTR_INTERFACE_COUNT 0x40040505
#define DCMD_HBSRVSTR_COMMAND 0x800c0506
#define DCMD_HBSRVSTR_GET_PACKAGE_INFO 0xc3100507
#define DCMD_HBSRVSTR_GET_PKG_INTERFACE_INFO 0xc10c0508
#define DCMD_HBSRVSTR_WAIT_ALL_PKG_STATE 0x40040509
#define DCMD_HBSRVSTR_GET_PACKAGE_INFO_BLK 0xc310050b

void utils_debug(const char *fmt, ...);
void utils_error(int severity, const char *fmt, ...);
int utils_joinProcess(int pid);
int utils_spawnProcess(const char *name, const char *args, char **env, int prio, int silent, int background,
                       int detached);
void utils_trace(int level, int event, const char *s);
void utils_blockSignal(int sig, int block);
void utils_chdir(const char *dir);
void utils_redirectStdio(const char *path);
void utils_daemonize(void);
int utils_fileExists(const char *path);
void utils_setPriority(int priority);

void status_create(char *buf, int package);
void status_print(const char *requester);

void resmgr_init(struct starter_info *info);
void resmgr_interfaceAvail(void);
void resmgr_packageChanged(int package);
void resmgr_start(struct starter_info *info);

void startmgr_init(struct starter_info *info);
int startmgr_updateInterfaces(char *states);
int startmgr_interfacesAvail(char *wanted);
int startmgr_running(void);
void startmgr_shutdown(void);
void startmgr_retrigger(int reason);
int startmgr_requestPackages(int command, const int *packages, unsigned count);
int startmgr_updatePackage(struct starter_ocb *ocb, int index);
int startmgr_daemonDeathPulse(message_context_t *ctp, int code, unsigned flags, void *handle);
int startmgr_pathspacePulse(message_context_t *ctp, int code, unsigned flags, void *handle);

void *starterThread(void *arg);
void shutdownSystem(void);
void switchNotify(int pathspace);
void RemoveFromCtrlProcList(int process);
int stopProcess(process_t *processToStop);
void childHandler(int sig);
void controlPackages(void);
void controlInterfaces(void);
int startProcess(process_t *process) __asm__("FUN_080463e8");
void terminateProcess(process_t *process, int exitCode) __asm__("FUN_0804667c");
void childInterrupted(siginfo_t *pInfo) __asm__("FUN_080468dc");

void sconfig_init(struct sconfig *config, const char *path);
interface_tab *sconfig_interfaceTab(void);
process_tab *sconfig_processTab(void);
package_tab *sconfig_packageTab(void);
environment_tab *sconfig_environmentTab(void);
char *sconfig_version(void);
unsigned sconfig_configId(void);
int sconfig_restartMax(void);
unsigned sconfig_processCount(void);
unsigned sconfig_interfaceCount(void);
unsigned sconfig_packageCount(void);
unsigned sconfig_environmentCount(void);
void sconfig_setWatchList(watch_entry *entry);
void sconfig_setWatchFree(watch_entry *entry);
watch_entry *sconfig_watchList(void);
watch_entry *sconfig_watchFree(void);
unsigned sconfig_watchCount(void);
void sconfig_setCtrlList(ctrl_entry *entry);
void sconfig_setCtrlFree(ctrl_entry *entry);
ctrl_entry *sconfig_ctrlList(void);
ctrl_entry *sconfig_ctrlFree(void);
unsigned sconfig_incWatchCount(void);
unsigned sconfig_decWatchCount(void);
unsigned sconfig_incCtrlCount(void);
unsigned sconfig_decCtrlCount(void);

#endif
