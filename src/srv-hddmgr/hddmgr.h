#ifndef HDDMGR_H
#define HDDMGR_H

#include <time.h>
#include <pthread.h>
#include <sys/slog.h>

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

typedef struct rcvid_list {
    char pad0[0x30];
    rcvid_item_t *head;
    pthread_mutex_t mutex;
    unsigned nextId;
} rcvid_list_t;

typedef struct hddmgr {
    char pad0[0x18];
    pthread_mutex_t mountptMutex;
    pthread_mutex_t handlersMutex;
    char pad28[0x20c - 0x28];
    pthread_key_t threadBuffKey;
} hddmgr_t;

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

time_t getTimestamp(void) __asm__("FUN_08050f78");
time_t loadTimestamp(void) __asm__("FUN_08050f90");
void hddMgrLogError(int minor, const char *fmt, ...) __asm__("FUN_08050fec");
void hddMgrLogWarning(int minor, const char *fmt, ...) __asm__("FUN_08051070");
void hddMgrLogInfo(int minor, const char *fmt, ...) __asm__("FUN_080510f4");

#endif
