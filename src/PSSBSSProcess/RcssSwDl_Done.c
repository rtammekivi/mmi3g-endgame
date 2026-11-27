/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RcssSwDl_codeName {
    int code;
    const char *name;
};

const char *RcssSwDl_CodeString(const struct RcssSwDl_codeName *t, int code) __asm__("FUN_08100044");

const char *RcssSwDl_CodeString(const struct RcssSwDl_codeName *t, int code)
{
    const char *name = 0;

    if (t != 0) {
        for (; t->name != 0; t++)
            if (t->code == code)
                break;
        name = t->name;
    }
    return name;
}

struct RemoteCtrl_ctx {
    void *owner;
};

struct RcssSwDl {
    struct RemoteCtrl *rc;
    int mode;
    unsigned int state;
    void *mutex;
    void *sema1;
    void *sema2;
    char msgq[0xc4 - 0x18];
    void *thread;
    char padc8[0x1b0 - 0xc8];
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    char pad4[0x92f0 - 4];
    struct RcssSwDl swdl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_SemaSignal(void *sema) __asm__("FUN_08047e24");
int StarRec_PAL_ThreadWait(void *thread, void **ret) __asm__("FUN_080472fc");
int StarRec_PAL_ThreadDeInit(void **thread) __asm__("FUN_08046a58");
int StarRec_PAL_SemaDeInit(void **sema) __asm__("FUN_080480a8");
int StarRec_PAL_MutexDeInit(void **mutex) __asm__("FUN_08046924");
void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");
int bths_dld_deinit(struct RcssSwDl *s) __asm__("FUN_081010d4");
int RcssSwDl_Done(struct RemoteCtrl *rc) __asm__("FUN_0810006c");

extern const char msg_swdlUninitialized[] __asm__("s_082eef50");

int RcssSwDl_Done(struct RemoteCtrl *rc)
{
    void *exitval = 0;
    int ret = 1;

    if (rc == 0)
        return 0;
    if (rc->swdl.state == 0) {
        CDispatcher_SendError2Router(rc->ctx->owner, msg_swdlUninitialized);
        return 0;
    }
    if (rc->swdl.state > 1) {
        StarRec_PAL_SemaSignal(rc->swdl.sema1);
        StarRec_PAL_SemaSignal(rc->swdl.sema1);
        StarRec_PAL_ThreadWait(rc->swdl.thread, &exitval);
        StarRec_PAL_ThreadDeInit(&rc->swdl.thread);
        rc->swdl.state = 1;
    }
    if (rc->swdl.sema1 != 0)
        StarRec_PAL_SemaDeInit(&rc->swdl.sema1);
    if (rc->swdl.sema2 != 0)
        StarRec_PAL_SemaDeInit(&rc->swdl.sema2);
    if (rc->swdl.mutex != 0)
        StarRec_PAL_MutexDeInit(&rc->swdl.mutex);
    MsgQ_DeInit(rc->swdl.msgq);
    bths_dld_deinit(&rc->swdl);
    StarRec_PAL_memset(&rc->swdl, 0, sizeof(rc->swdl));
    return ret;
}
