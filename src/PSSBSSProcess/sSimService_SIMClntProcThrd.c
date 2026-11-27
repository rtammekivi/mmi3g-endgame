/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int SIMClient_process(void *c) __asm__("FUN_0815ebac");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");

extern const char msg_processFailed[] __asm__("s_0834d83c");
extern const char msg_waitFailed[] __asm__("s_0834d878");
extern const char msg_tryWaitFailed[] __asm__("s_0834d8b8");

struct sSimService {
    void *owner;
    char pad04[0x0c];
    void *sema10;
    void *sema14;
    char pad18[0x50];
    unsigned int state;
    char pad6c[0x20];
    char client[4];
};

int sSimService_SIMClntProcThrd(struct sSimService *s) __asm__("FUN_08154d20");

int sSimService_SIMClntProcThrd(struct sSimService *s)
{
    int ok = 0;
    int rc;

    if (s == 0)
        ok = 1;
    else {
        do {
            rc = StarRec_PAL_SemaTryWait(s->sema14);
            if (rc != 0) {
                if (rc == 1) {
                    if (StarRec_PAL_SemaWait(s->sema10) == 0) {
                        if (s->state - 2 <= 2 && SIMClient_process(s->client) != 0) {
                            CDispatcher_SendError2Router(s->owner, msg_processFailed);
                            ok = 1;
                        }
                    } else {
                        CDispatcher_SendError2Router(s->owner, msg_waitFailed);
                        ok = 1;
                    }
                } else {
                    CDispatcher_SendError2Router(s->owner, msg_tryWaitFailed);
                    ok = 1;
                }
            }
        } while (rc != 0 && ok == 0);
    }
    return ok;
}
