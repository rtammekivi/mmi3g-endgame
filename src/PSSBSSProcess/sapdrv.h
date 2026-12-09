#ifndef SAPDRV_H
#define SAPDRV_H

struct SapDrvIo {
    void *handle;
    int devId;
    int (*status)(void *handle);
    int (*recv)(void *handle, char *buf, int len);
    int (*send)(void *handle, int flags, char *str);
};

struct SapDrvEvent {
    int type;
    int f04;
    char *data;
    int len;
};

struct SapDrvLink {
    unsigned devId : 8;
    unsigned role : 2;
    unsigned conState : 1;
    unsigned cause : 5;
};

struct SapDrvMsg {
    int type;
    int code;
    int result;
    int f0c;
    int simapResult;
    struct SapDrvLink link;
    char pad18[144 - 0x18];
};

struct SapStatus {
    int simapResult;
    struct SapDrvLink link;
};

enum SapDrvState { SAPDRV_CLOSED };
enum SapDrvFlag { SAPDRV_OFF, SAPDRV_ON };

struct SapDrvSub {
    int f00;
    enum SapDrvFlag f04;
    int f08;
    int discPending;
    int discImmediate;
    char timer[0x20 - 0x14];
    int f20;
};

struct SapDrvLock {
    char pad0[8];
    void **mutex;
};

struct SapDrvQ {
    char pad0[0x14];
    struct SapDrvLock lock;
    unsigned head;
    unsigned used;
    unsigned peak;
};

struct SapDrv {
    int open;
    void (*cb)(struct SapDrvEvent *ev, void *ctx);
    struct SapDrvIo io;
    void *ctx;
    int f20;
    int f24;
    int f28;
    int id;
    enum SapDrvState state;
    int f34;
    int idle;
    int role;
    struct SapDrvSub sub;
    struct SapDrvQ q;
    struct SapDrvMsg qbuf[10];
};

void SapDrv_SetState(struct SapDrv *d, int state) __asm__("FUN_081642b4");
void SapDrv_SetLinkState(struct SapDrv *d, int v) __asm__("FUN_08164360");
int sSapDrv_SendConnect(struct SapDrv *d) __asm__("FUN_081647d8");
int sSapDrv_SendDisconnect(struct SapDrv *d, int type) __asm__("FUN_081648c4");
int SapDrv_Receive(struct SapDrv *d, int *len) __asm__("FUN_081646b4");

int MsgQ_Init(struct SapDrvQ *q, unsigned count, unsigned size, void *buf) __asm__("FUN_08159474");
int MsgQ_DeInit(struct SapDrvQ *q) __asm__("FUN_081594e0");
int MsgQ_Put(struct SapDrvQ *q, const void *msg) __asm__("FUN_08159514");
int MsgQ_Get(struct SapDrvQ *q, void *msg) __asm__("FUN_081595b4");
int Timer_Start(void *timer, unsigned short ms) __asm__("FUN_08104e08");
int Timer_Running(void *timer) __asm__("FUN_08104e80");
int Lock_Init(struct SapDrvLock *lock) __asm__("FUN_08104ea0");
int Lock_Wait(struct SapDrvLock *lock) __asm__("FUN_08104f2c");
int Lock_Signal(struct SapDrvLock *lock) __asm__("FUN_08104f5c");
void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
char *StarRec_PAL_strstr(const char *s, const char *t) __asm__("FUN_080490f4");
int StarRec_PAL_sprintf(char *buf, const char *fmt, ...) __asm__("FUN_08049298");

#endif
