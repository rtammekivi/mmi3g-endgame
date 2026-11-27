/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfSrv {
    void *owner;
    char pad4[0x1c - 4];
    void *shutdownSema;
    void *processSema;
    char pad24[0xc0 - 0x24];
    void *grc;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int StarRec_PAL_SemaWait(void *sema) __asm__("FUN_08047dd0");
int GRemoteCtrl_Process(void *grc) __asm__("FUN_081079b4");
int sRemoteCtrl_ProcessThread(struct GcfSrv *c) __asm__("FUN_080fdd44");

extern const char msg_ptTryWait[] __asm__("s_082ec864");
extern const char msg_ptSemaWait[] __asm__("s_082ec8b0");
extern const char msg_ptProcess[] __asm__("s_082ec8f8");

int sRemoteCtrl_ProcessThread(struct GcfSrv *c)
{
    int failed = 0;
    int rc;

    if (c == 0) {
        failed = 1;
    } else {
        do {
            rc = StarRec_PAL_SemaTryWait(c->shutdownSema);
            if (rc != 0) {
                if (rc != 1) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ptTryWait);
                    failed = 1;
                } else if (StarRec_PAL_SemaWait(c->processSema) != 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ptSemaWait);
                    failed = 1;
                } else if (GRemoteCtrl_Process(c->grc) < 0) {
                    if (c != 0)
                        CDispatcher_SendError2Router(c->owner, msg_ptProcess);
                    failed = 1;
                }
            }
        } while (rc != 0 && failed == 0);
    }
    return failed;
}
