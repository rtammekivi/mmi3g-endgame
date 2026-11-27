/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_signalFailed[] __asm__("s_0834d8fc");
extern const char msg_tryWaitFailed[] __asm__("s_0834d93c");

struct sSimService {
    void *owner;
    char pad04[0x0c];
    void *sema10;
    void *sema14;
    void *sema18;
    char pad1c[0x4c];
    unsigned int state;
};

int sSimService_TimerThread(struct sSimService *s) __asm__("FUN_08154dc8");

int sSimService_TimerThread(struct sSimService *s)
{
    int ok = 0;
    int rc;

    if (s == 0)
        ok = 1;
    else {
        do {
            rc = StarRec_PAL_SemaTryWait(s->sema18);
            if (rc != 0) {
                if (rc == 1) {
                    if (s->state - 2 <= 2 && StarRec_PAL_SemaSignal(s->sema10) != 0) {
                        CDispatcher_SendError2Router(s->owner, msg_signalFailed);
                        ok = 1;
                    }
                } else {
                    CDispatcher_SendError2Router(s->owner, msg_tryWaitFailed);
                    ok = 1;
                }
            }
            StarRec_PAL_msleep(50);
        } while (rc != 0 && ok == 0);
    }
    return ok;
}
