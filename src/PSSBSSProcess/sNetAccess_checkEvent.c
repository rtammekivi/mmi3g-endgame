/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct NetAccessModemStatus {
    unsigned char status;
    int handle;
};

struct SermuxPort {
    int state;
    int open;
    unsigned char modemStatus;
    char pad9[47];
    void *queue;
};

struct NetAccess {
    void *owner;
    char pad04[0x28 - 0x04];
    void *mutex;
    char pad2c[0x180 - 0x2c];
    unsigned int nadStatus;
    unsigned int nadStatusSent;
    char pad188[0x3e0 - 0x188];
    struct SermuxPort port[5];
    char pad50c[0x520 - 0x50c];
    int dataPort;
    char pad524[0x7fc - 0x524];
    void *eventMgr;
};

int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int EventMgr_Send(void *mgr, const char *name, void *data, void *composeFunc) __asm__("FUN_080483b8");
int Sermux_GetModemStatus(void *queue) __asm__("FUN_0815d562");
int sNetAccess_ComposeNADStatus(void *gcf, const unsigned int *status) __asm__("FUN_08151ae8");
int sNetAccess_ComposeModemStatus(void *gcf, struct NetAccessModemStatus *st) __asm__("FUN_08151a8c");

extern const char str_evNadStatus[] __asm__("s_08347744");
extern const char str_evModemStatus[] __asm__("s_08349cd0");
extern const char msg_mutexWait[] __asm__("s_0834bde0");
extern const char msg_eventSend[] __asm__("s_0834be1c");
extern const char msg_mutexSignal[] __asm__("s_0834be50");

int sNetAccess_checkEvent(struct NetAccess *n) __asm__("FUN_08151b70");

int sNetAccess_checkEvent(struct NetAccess *n)
{
    struct NetAccessModemStatus ev;
    int err = 0;
    int rc;
    int i;
    unsigned char status;

    if (StarRec_PAL_MutexWait(n->mutex) != 0) {
        err = 1;
        CDispatcher_SendError2Router(n->owner, msg_mutexWait);
    } else {
        if (n->nadStatusSent != n->nadStatus) {
            rc = EventMgr_Send(n->eventMgr, str_evNadStatus, &n->nadStatus, sNetAccess_ComposeNADStatus);
            if (rc != 0 && rc != 3) {
                err = 1;
                CDispatcher_SendError2Router(n->owner, msg_eventSend);
            }
        }
        for (i = 1; i <= 4; i++) {
            if (n->port[i].state == 1) {
                status = Sermux_GetModemStatus(n->port[i].queue) & 0xcc;
                if (n->port[i].modemStatus != status && i == n->dataPort) {
                    ev.handle = i;
                    ev.status = status;
                    rc = EventMgr_Send(n->eventMgr, str_evModemStatus, &ev, sNetAccess_ComposeModemStatus);
                    if (rc != 0 && rc != 3) {
                        err = 1;
                        CDispatcher_SendError2Router(n->owner, msg_eventSend);
                    }
                    n->port[i].modemStatus = status;
                }
            }
        }
        if (StarRec_PAL_MutexSignal(n->mutex) != 0) {
            err = 1;
            CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
        }
        n->nadStatusSent = n->nadStatus;
    }
    return err;
}
