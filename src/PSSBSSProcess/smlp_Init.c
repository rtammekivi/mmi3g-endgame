/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int f36;
    int busy;
    int f44;
    char lock[12];
    int f60;
    int f64;
    int f68;
    int f72;
    int f76;
    int state;
    char pad84[0x1548 - 84];
    int fd;
    char msgq[44];
    char msgbuf[240];
};

int dproto_InitNames(void) __asm__("FUN_080aebc8");
int MsgQ_Init(void *q, int count, int size, void *buf) __asm__("FUN_08159474");
int Lock_Init(void *lock) __asm__("FUN_08104ea0");

int smlp_Init(struct smlp *h) __asm__("FUN_080b1c30");

int smlp_Init(struct smlp *h)
{
    if (h == 0)
        return 4;
    {
        register struct smlp *s __asm__("r8") = h;

        if (dproto_InitNames() < 0)
            return 3;
        s->mode = 2;
        s->name[0] = 0;
        s->f36 = -1;
        s->f64 = 0;
        s->f68 = 0;
        s->f72 = 0;
        s->f76 = 0;
        {
            register int one __asm__("r2") = 1;
            s->state = one;
        }
        s->self = s;
        {
            int *t = (int *)((char *)s + 0x14fc);
            t[12] = 0;
            t[14] = 0;
            t[15] = 0;
        }
        s->fd = 0;
        s->arg = 0;
        s->len = 0;
        s->busy = 0;
        s->f44 = 0;
        s->f60 = 0;
        if (MsgQ_Init(s->msgq, 10, 24, s->msgbuf) != 0)
            return 3;
        Lock_Init(s->lock);
    }
    return 0;
}
