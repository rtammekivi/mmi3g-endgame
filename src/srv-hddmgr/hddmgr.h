#ifndef HDDMGR_H
#define HDDMGR_H

#include <time.h>
#include <pthread.h>
#include <sys/slog.h>

struct hddmgr_attr;
struct hddmgr_ocb;
#define IOFUNC_ATTR_T struct hddmgr_attr
#define IOFUNC_OCB_T struct hddmgr_ocb
#include <sys/iofunc.h>
#include <sys/dispatch.h>

#define HB_SLOG_MAJOR 20001
#define HB_SLOG_CODE(minor) ((minor) << 20 | HB_SLOG_MAJOR)

#define HDDMGR_SLOG_MAJOR 20002
#define HDDMGR_SLOG_CODE(minor) ((((minor) + 400) << 20) | HDDMGR_SLOG_MAJOR)

typedef struct rcvid_item {
    struct rcvid_item *next;
    int rcvid;
    unsigned flags;
    unsigned id;
} rcvid_item_t;

struct hddmgr_ocb {
    iofunc_ocb_t hdr;
    struct hddmgr_ocb *next;
    struct hddmgr_ocb **prev;
    char *f20;
    char *name;
    int fd;
    int flags;
    rcvid_item_t *head;
    pthread_mutex_t mutex;
    unsigned nextId;
    unsigned serial;
    int f44;
};

typedef struct hddmgr_ocb rcvid_list_t;

struct hddmgr_attr {
    iofunc_attr_t attr;
    int id;
    struct hddmgr_ocb *ocbList;
    int attached;
    char path[0x100];
    char f164[0x100];
    int f264;
};

typedef struct hddmgr_limit {
    unsigned warn;
    unsigned crit;
} hddmgr_limit_t;

typedef struct hddmgr_cfg {
    char *eidePath;
    char *path;
    char *persistencyPath;
    char *eepromPath;
    int maxTemp;
    int minTemp;
    int marginTemp;
    int tempDetachDelay;
    int tempGradDetachDelay;
    int tempPollInterval;
    int tempGradThreshold;
    int tempGradFactor;
    int spinSamples;
    int slope1Height;
    int slope1Temp;
    int slope1Num;
    int slope1Den;
    int slope1Offset;
    int slope2Num;
    int slope2Den;
    int slope2Offset;
    int maxHeight;
    int minHeight;
    int marginHeight;
    int heightDetachDelay;
    int heightLoadTimeout;
    int idleInitDelay;
    int idleDelay;
    int activeDelay;
    unsigned flags;
    int diagPollInterval;
    int diagDetachDelay;
    hddmgr_limit_t startStop;
    hddmgr_limit_t reallocated;
    hddmgr_limit_t powerOnHours;
    hddmgr_limit_t loadedHours;
    hddmgr_limit_t powerCycle;
    hddmgr_limit_t loadCycle;
    hddmgr_limit_t powerOffRetract;
    hddmgr_limit_t readError;
    hddmgr_limit_t throughput;
    hddmgr_limit_t spinUpTime;
    hddmgr_limit_t seekError;
    hddmgr_limit_t seekTime;
    hddmgr_limit_t spinRetry;
    hddmgr_limit_t pendingSector;
    unsigned char powerModes[4];
    int advErrDetached;
    int advErrSuspended;
    int defErrDetached;
    int defErrSuspended;
    int checkPriority;
    int eepromFfAsZero;
    int partitionsTimeout;
} hddmgr_cfg_t;

typedef struct hddmgr_persistency {
    int request;
    unsigned timestamp;
    int height;
    int temperature;
    int debugMode;
    unsigned dirty;
} hddmgr_persistency_t;

typedef struct hddmgr_ctl {
    int f0;
    unsigned stop;
    unsigned mask;
    int f12[6];
    int f36;
    int f40;
    int state;
    pthread_mutex_t mutex;
} hddmgr_ctl_t;

typedef struct hddmgr {
    iofunc_mount_t mount;
    pthread_mutex_t mountptMutex;
    pthread_mutex_t handlersMutex;
    dispatch_t *dpp;
    pthread_attr_t threadAttr;
    thread_pool_t *pool;
    thread_pool_t *ioPool;
    thread_pool_attr_t poolAttr;
    struct sigevent timerEvent;
    resmgr_connect_funcs_t mountConnectFuncs;
    resmgr_connect_funcs_t connectFuncs;
    resmgr_io_funcs_t mountIoFuncs;
    resmgr_io_funcs_t ioFuncs;
    iofunc_funcs_t ocbFuncs;
    pthread_key_t threadBuffKey;
    pthread_key_t threadKey2;
    resmgr_attr_t resmgrAttr;
    int resmgrId;
    int mountId;
    int f23c;
    struct hddmgr_attr attr;
    struct hddmgr_proc {
        struct hddmgr_proc *next;
        struct hddmgr_proc **prev;
        char *name;
        unsigned flags;
    };
    struct hddmgr_path {
        struct hddmgr_path *next;
        struct hddmgr_path **prev;
        char *name;
    };
    struct hddmgr_part {
        struct hddmgr_part *next;
        struct hddmgr_part **prev;
        char *name;
        char *dir;
        int mflags;
        char *type;
        char *data;
        int datalen;
        int checkArgc;
        char *checkPath;
        char *checkArgv[16];
        int mountArgc;
        char *mountPath;
        char *mountArgv[16];
        unsigned options;
        unsigned flags;
    };
    struct hddmgr_f4a8 {
        int f0;
        struct hddmgr_attr *devs;
        struct hddmgr_path *paths;
        struct hddmgr_part *parts;
        struct hddmgr_proc *procs;
    } f4a8[1];
    struct hddmgr_pcache {
        struct hddmgr_proc *proc;
        pid_t pid;
        int nd;
        unsigned time;
    } pcache[128];
    timer_t timerId;
    iofunc_notify_t notify[3];
    int prefixCount;
    struct hddmgr_prefix {
        char *path;
        int len;
        int value;
    } *prefixes;
    unsigned fce0;
    int accessDef;
    int accessAdv;
    int accessSup;
    int fcf0;
    int fcf4;
} hddmgr_t;

typedef struct queue_entry {
    int type;
    int size;
    void *msg;
    int pad;
} queue_entry_t;

typedef struct msg_queue {
    queue_entry_t *entries;
    unsigned size;
    unsigned count;
    unsigned head;
    int directSize;
    void *directMsg;
    int directType;
    unsigned flags;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned timeout;
} msg_queue_t;

typedef struct ctp_item {
    struct ctp_item *next;
} ctp_item_t;

typedef struct ctp_pool {
    ctp_item_t *head;
    dispatch_t *dpp;
    pthread_mutex_t mutex;
    int count;
    int arg;
} ctp_pool_t;

extern hddmgr_t hddMgr __asm__("d_08057088");
extern hddmgr_cfg_t hddMgrCfg __asm__("d_08056a74");
extern hddmgr_persistency_t hddMgrPersistency __asm__("d_08056b84");
extern volatile unsigned hddMgrFlags __asm__("d_08057080");
extern int hddMgrDaemon __asm__("d_08056850");
extern int hddMgrTraceLevel __asm__("d_08056858");
extern unsigned char hddMgrVerbosity __asm__("d_0805685c");
extern int hddMgrEnable __asm__("d_08056854");
extern int hddMgrOpenCount __asm__("d_08056880");

int hddMgrAddPartition(const struct hddmgr_part *src) __asm__("FUN_08045fd0");
int hddMgrAddProc(const char *name, unsigned flags) __asm__("FUN_0804688c");
int hddMgrAddPrefix(const char *path, int value) __asm__("FUN_0804690c");
int hddMgrAddPath(const char *name) __asm__("FUN_08046a34");
int hddMgrInit(void) __asm__("FUN_0804388c");
int hddMgrRcvidListInit(rcvid_list_t *list) __asm__("FUN_08043cfc");
int hddMgrRcvidListAddItem(rcvid_list_t *list, int rcvid, unsigned *id) __asm__("FUN_08043d28");
int hddMgrRcvidListCheckRemove(rcvid_list_t *list, int rcvid, unsigned id) __asm__("FUN_08043e18");
int hddMgrRcvidListMark(rcvid_list_t *list, int rcvid) __asm__("FUN_08043ee4");
int hddMgrRcvidListCleanup(rcvid_list_t *list) __asm__("FUN_08043fa8");
int hddMgrLockMountpt(hddmgr_t *mgr) __asm__("FUN_0804328c");
int hddMgrUnlockMountpt(hddmgr_t *mgr) __asm__("FUN_08043300");
int hddMgrLockHandlers(hddmgr_t *mgr) __asm__("FUN_08043348");
int hddMgrUnlockHandlers(hddmgr_t *mgr) __asm__("FUN_080433bc");

IOFUNC_OCB_T *hddMgrOcbCalloc(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr) __asm__("FUN_0804406c");
void hddMgrOcbFree(IOFUNC_OCB_T *ocb) __asm__("FUN_08044178");
int hddMgrMountOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra) __asm__("FUN_08047188");
int hddMgrMountUnlink(resmgr_context_t *ctp, io_unlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved) __asm__("FUN_08047350");
int hddMgrMountRename(resmgr_context_t *ctp, io_rename_t *msg, RESMGR_HANDLE_T *handle, io_rename_extra_t *extra) __asm__("FUN_08047474");
int hddMgrMountMknod(resmgr_context_t *ctp, io_mknod_t *msg, RESMGR_HANDLE_T *handle, void *reserved) __asm__("FUN_080475f8");
int hddMgrMountReadlink(resmgr_context_t *ctp, io_readlink_t *msg, RESMGR_HANDLE_T *handle, void *reserved) __asm__("FUN_080476f8");
int hddMgrMountLink(resmgr_context_t *ctp, io_link_t *msg, RESMGR_HANDLE_T *handle, io_link_extra_t *extra) __asm__("FUN_08047830");
int hddMgrMountConnectUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_HANDLE_T *handle, void *reserved) __asm__("FUN_08047974");
int hddMgrMountMount(resmgr_context_t *ctp, io_mount_t *msg, RESMGR_HANDLE_T *handle, io_mount_extra_t *extra) __asm__("FUN_080479c8");
int hddMgrMountRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08047b30");
int hddMgrMountWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08047dac");
int hddMgrMountCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08047fcc");
int hddMgrMountStat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080480b8");
int hddMgrMountNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048144");
int hddMgrMountDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080481a4");
int hddMgrMountUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048344");
int hddMgrMountPathconf(resmgr_context_t *ctp, io_pathconf_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048450");
int hddMgrMountLseek(resmgr_context_t *ctp, io_lseek_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080484e4");
int hddMgrMountChmod(resmgr_context_t *ctp, io_chmod_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080485a0");
int hddMgrMountChown(resmgr_context_t *ctp, io_chown_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048644");
int hddMgrMountUtime(resmgr_context_t *ctp, io_utime_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080486ec");
int hddMgrMountOpenfd(resmgr_context_t *ctp, io_openfd_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_0804879c");
int hddMgrMountFdinfo(resmgr_context_t *ctp, io_fdinfo_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080488d4");
int hddMgrMountLock(resmgr_context_t *ctp, io_lock_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_080489a4");
int hddMgrMountSpace(resmgr_context_t *ctp, io_space_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048a44");
int hddMgrMountMmap(resmgr_context_t *ctp, io_mmap_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048afc");
int hddMgrMountMsg(resmgr_context_t *ctp, io_msg_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048bcc");
int hddMgrMountDup(resmgr_context_t *ctp, io_dup_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048c10");
int hddMgrMountCloseDup(resmgr_context_t *ctp, io_close_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048c54");
int hddMgrMountLockOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08048cc4");
int hddMgrMountUnlockOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08048cf4");
int hddMgrMountSync(resmgr_context_t *ctp, io_sync_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08048d24");
int hddMgrOpen(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra) __asm__("FUN_08046f14");
int hddMgrRead(resmgr_context_t *ctp, io_read_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08046f4c");
int hddMgrWrite(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08046f94");
int hddMgrCloseOcb(resmgr_context_t *ctp, void *reserved, RESMGR_OCB_T *ocb) __asm__("FUN_08046fa4");
int hddMgrNotify(resmgr_context_t *ctp, io_notify_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08047004");
int hddMgrStat(resmgr_context_t *ctp, io_stat_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08047048");
int hddMgrDevctl(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_0804af88");
int hddMgrUnblock(resmgr_context_t *ctp, io_pulse_t *msg, RESMGR_OCB_T *ocb) __asm__("FUN_08047078");
THREAD_POOL_PARAM_T *hddMgrContextAlloc(THREAD_POOL_HANDLE_T *handle) __asm__("FUN_080445ac");
void hddMgrContextFree(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_08044692");
THREAD_POOL_PARAM_T *hddMgrBlock(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_08044754");
int hddMgrHandler(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_080447dc");
THREAD_POOL_PARAM_T *hddMgrIoContextAlloc(THREAD_POOL_HANDLE_T *handle) __asm__("FUN_08044618");
void hddMgrIoContextFree(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_08044684");
THREAD_POOL_PARAM_T *hddMgrIoBlock(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_080446a0");
int hddMgrIoHandler(THREAD_POOL_PARAM_T *ctp) __asm__("FUN_0804677c");
void hddMgrThreadBuffDestroy(void *buf) __asm__("FUN_08043404");
int hddMgrQueueInit(void *queue, int count, int arg, int timeout) __asm__("FUN_080509fc");
int hddMgrFsmInit(void *fsm, void *table) __asm__("FUN_0804afec");
dispatch_context_t *hddMgrEventGetContext(void *queue) __asm__("FUN_08050818");
void hddMgrEventFreeContext(void *queue, dispatch_context_t *ctp) __asm__("FUN_080508cc");
int hddMgrQueueGet(void *queue, void *msg, void *arg, int *type) __asm__("FUN_08050d7c");
int hddMgrQueueQuery(void *queue, int what, int *value) __asm__("FUN_08050a8c");
int hddMgrQueueBlock(void *queue, int block) __asm__("FUN_08050b60");
int hddMgrQueuePut(void *queue, void *msg, int size, int type) __asm__("FUN_08050c08");
int hddMgrQueueHandoff(void *queue, void *msg, int size, int type) __asm__("FUN_08050ce4");
int hddMgrQueueForEach(void *queue, void *arg, int (*func)(void *, void *, int, int *)) __asm__("FUN_08050e84");
void hddMgrEndProcess(int status) __asm__("FUN_08043258");
unsigned hddMgrTime(void) __asm__("FUN_08050f90");
int hddMgrFsmRun(void *fsm) __asm__("FUN_0804c718");
int hddMgrFsmSetEvent(void *fsm, unsigned *ratio) __asm__("FUN_0804d29c");
int hddMgrFsmChanged(void *fsm) __asm__("FUN_0804cebc");
int hddMgrEventInit(void *queue, dispatch_t *dpp, int arg) __asm__("FUN_08050958");
char *hddMgrProcCacheName(hddmgr_t *mgr, pid_t pid, int nd, unsigned *flags) __asm__("FUN_08044f60");
int hddMgrTimerPulse(message_context_t *ctp, int code, unsigned flags, void *handle) __asm__("FUN_08044a20");

time_t getTimestamp(void) __asm__("FUN_08050f78");
time_t loadTimestamp(void) __asm__("FUN_08050f90");
void hddMgrLogError(int minor, const char *fmt, ...) __asm__("FUN_08050fec");
void hddMgrLogWarning(int minor, const char *fmt, ...) __asm__("FUN_08051070");
void hddMgrLogInfo(int minor, const char *fmt, ...) __asm__("FUN_080510f4");

#endif
