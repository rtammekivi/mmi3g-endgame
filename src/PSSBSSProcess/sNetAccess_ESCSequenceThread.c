/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SermuxPort {
    int id;
    int open;
    char name[48];
    void *queue;
};

struct NetAccess {
    void *owner;
    char pad04[0x4c - 0x04];
    void *escSema;
    int escRunning;
    void *escMutex;
    char pad58[0x3e0 - 0x58];
    struct SermuxPort port[5];
    char pad50c[0x520 - 0x50c];
    int escPort;
    char pad524[0x528 - 0x524];
    char escState[4];
    int escCount;
    unsigned int escTick;
    char pad534[0x538 - 0x534];
    unsigned int escDoneTick;
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
unsigned int StarRec_PAL_GetTickCount(void) __asm__("FUN_080490bc");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int Sermux_SendEscape(void *queue) __asm__("FUN_0815d9bc");
void sNetAccess_XmitSermuxPort(struct NetAccess *n, int port, const void *data, int len) __asm__("FUN_08150b1c");

extern const char esc_seq[3] __asm__("s_0834b4a5");
extern const char msg_mutexWait[] __asm__("s_0834b948");
extern const char msg_mutexSignal[] __asm__("s_0834b988");
extern const char msg_semaTryWait[] __asm__("s_0834b9cc");

void *sNetAccess_ESCSequenceThread(void *arg) __asm__("FUN_08151090");

void *sNetAccess_ESCSequenceThread(void *arg)
{
    char esc[3];
    int rc = 0;
    struct NetAccess *n = 0;
    int err = 0;

    memcpy(esc, esc_seq, 3);
    if (arg != 0) {
        n = arg;
        rc = StarRec_PAL_SemaTryWait(n->escSema);
        while (rc != 0 && err == 0) {
            if (rc == 1) {
                if (StarRec_PAL_MutexWait(n->escMutex) != 0) {
                    CDispatcher_SendError2Router(n->owner, msg_mutexWait);
                    err = 1;
                } else {
                    if (n->escCount == 3) {
                        if (StarRec_PAL_GetTickCount() - n->escDoneTick > 999) {
                            Sermux_SendEscape(n->port[n->escPort].queue);
                            StarRec_PAL_memset(n->escState, 0, 20);
                        }
                    } else if (n->escCount != 0) {
                        if (StarRec_PAL_GetTickCount() - n->escTick > 999) {
                            sNetAccess_XmitSermuxPort(n, n->escPort, esc, n->escCount);
                            StarRec_PAL_memset(n->escState, 0, 20);
                        }
                    }
                    if (StarRec_PAL_MutexSignal(n->escMutex) != 0) {
                        CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
                        err = 1;
                    }
                }
                StarRec_PAL_msleep(50);
                rc = StarRec_PAL_SemaTryWait(n->escSema);
            } else {
                CDispatcher_SendError2Router(n->owner, msg_semaTryWait);
                err = 1;
            }
        }
    }
    if (rc == 1)
        StarRec_PAL_SemaWait(n->escSema);
    if (StarRec_PAL_MutexWait(n->escMutex) != 0) {
        CDispatcher_SendError2Router(n->owner, msg_mutexWait);
    } else {
        StarRec_PAL_memset(n->escState, 0, 20);
        if (StarRec_PAL_MutexSignal(n->escMutex) != 0)
            CDispatcher_SendError2Router(n->owner, msg_mutexSignal);
    }
    n->escRunning = 0;
    return arg;
}
