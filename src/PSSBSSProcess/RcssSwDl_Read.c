/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct RemoteCtrl_ctx {
    void *owner;
};

struct RemoteCtrl;

struct RcssSwDl {
    struct RemoteCtrl *rc;
    int mode;
    unsigned int state;
    void *mutex;
    char pad10[0xfc - 0x10];
    void (*process)(struct RcssSwDl *s, char *data, unsigned int len);
    char pad100[0x1b0 - 0x100];
};

struct RemoteCtrl {
    struct RemoteCtrl_ctx *ctx;
    int pad4;
    void *handle;
    int padc;
    int (*read)(void *handle, char *buf, int size);
    char pad14[0x8ee8 - 0x14];
    char rxBuf[0x400];
    int pad92e8;
    unsigned int rxLen;
    struct RcssSwDl swdl;
};

int CDispatcher_SendError2Router(void *owner, const char *msg) __asm__("FUN_080477b0");
int StarRec_PAL_MutexWait(void *mutex) __asm__("FUN_08046ca4");
int StarRec_PAL_MutexSignal(void *mutex) __asm__("FUN_08048b7c");
void RcssSwDl_Read(struct RemoteCtrl *rc) __asm__("FUN_08100530");

extern const char msg_readMutexWait[] __asm__("s_082ef348");
extern const char msg_readMutexSignal[] __asm__("s_082ef380");

void RcssSwDl_Read(struct RemoteCtrl *rc)
{
    char line[400];
    unsigned short i;
    char c;

    if (rc == 0)
        return;
    rc->rxLen += rc->read(rc->handle, rc->rxBuf + rc->rxLen, 0x3ff - rc->rxLen);
    if (rc->rxLen == 0)
        return;
    for (i = 0; i < 400 && i < rc->rxLen; i++) {
        c = rc->rxBuf[i];
        line[i] = c;
        if (c <= 31)
            line[i] = '.';
    }
    if (i < 400)
        line[i] = 0;
    else
        line[399] = 0;
    if (StarRec_PAL_MutexWait(rc->swdl.mutex) != 0) {
        if (rc != 0)
            CDispatcher_SendError2Router(rc->ctx->owner, msg_readMutexWait);
    } else {
        {
            register struct RcssSwDl *s __asm__("r4");
            register char *b __asm__("r5");
            unsigned long k;
            void (*f)(struct RcssSwDl *, char *, unsigned int);
            s = &rc->swdl;
            b = rc->rxBuf;
            f = rc->swdl.process;
            __asm__ ("" : "=r" (k) : "0" (0x92ec));
            {
                register int z __asm__("r0");

                __asm__ ("" : "=r" (z));
                __asm__ ("" : "+r" (k) : "r" (z));
            }
            f(s, b, *(unsigned int *)((char *)rc + k));
        }
        if (StarRec_PAL_MutexSignal(rc->swdl.mutex) != 0) {
            if (rc != 0)
                CDispatcher_SendError2Router(rc->ctx->owner, msg_readMutexSignal);
        }
    }
    rc->rxLen = 0;
}
