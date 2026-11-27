/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sPhone {
    void *owner;
    int pad04[2];
    void *phone;
    void *sema;
};

int StarRec_PAL_SemaTryWait(void *sema) __asm__("FUN_08048524");
int GPhone_Process(void *phone) __asm__("FUN_0815925c");
void StarRec_PAL_msleep(unsigned int ms) __asm__("FUN_08046b70");
int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int sPhone_ProcessThread(void *handle) __asm__("FUN_0812124c");

extern const char msg_processThreadProcess[] __asm__("s_083183b0");
extern const char msg_processThreadTryWait[] __asm__("s_083183e4");

int sPhone_ProcessThread(void *handle)
{
    int err = 0;
    int r;
    struct sPhone *p;

    if (handle == 0)
        err = 1;
    else {
        p = handle;
        do {
            r = StarRec_PAL_SemaTryWait(p->sema);
            if (r == 0)
                ;
            else if (r == 1) {
                if (GPhone_Process(p->phone) < 0) {
                    CDispatcher_SendError2Router(p->owner, msg_processThreadProcess);
                    err = 1;
                } else
                    StarRec_PAL_msleep(30);
            } else {
                CDispatcher_SendError2Router(p->owner, msg_processThreadTryWait);
                err = 1;
            }
        } while (r != 0 && err == 0);
    }
    return err;
}
