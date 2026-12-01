/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int f36;
    int f40;
    int f44;
    char lock[0x1548 - 48];
    int fd;
    char msgq[1];
};

int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");
int Lock_DeInit(void *lock) __asm__("FUN_08104ee8");
int smlp_Deinit(struct smlp *h) __asm__("FUN_080b1cc8");

int smlp_Deinit(struct smlp *h)
{
    if (!h)
        return 4;
    {
        register struct smlp *s __asm__ ("r8") = h;

        if (h != h->self)
            return 3;
        MsgQ_DeInit(s->msgq);
        s->self = 0;
        Lock_DeInit(s->lock);
    }
    return 0;
}
