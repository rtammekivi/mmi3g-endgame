/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusl2cTransport {
    int w[16];
    int f40;
    int f44;
    int f48;
    int f4c;
    int f50;
    int f54;
    int f58;
    int f5c;
    int f60;
    int f64;
    int f68;
    int f6c;
    int f70;
    int f74;
    int f78;
    int f7c;
    int f80;
    int f84;
    int f88;
    int f8c;
    int f90;
    char cmd[40];
    char rx[672];
    int rxlen;
    int rxpos;
    int rxstate;
    char tx[0x8e4 - 0x368];
    int fd;
    char queue[4];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");

int fbusl2cTransport_Deinit(struct fbusl2cTransport *t) __asm__("FUN_080c25cc");

int fbusl2cTransport_Deinit(struct fbusl2cTransport *t)
{
    if (t == 0)
        return 4;
    { register int m1 __asm__ ("r2") = -1; t->w[7] = m1; }
    t->f40 = 0;
    t->f48 = 1;
    t->f44 = 0;
    t->f58 = 0;
    t->f5c = 0;
    t->f4c = 0;
    t->f50 = 0;
    t->f54 = 0;
    t->f70 = 0;
    t->f74 = 0;
    t->f78 = 0;
    t->f7c = 0;
    t->f80 = 0;
    t->f84 = 0;
    t->f88 = 0;
    t->f8c = 0;
    t->f90 = 0;
    t->w[0] = 0;
    t->w[6] = 0;
    t->rxlen = 0;
    t->rxpos = 0;
    t->rxstate = 0;
    t->w[8] = 0;
    t->w[9] = 0;
    t->w[10] = 0;
    t->w[11] = 0;
    t->w[12] = 0;
    t->w[13] = 0;
    t->w[15] = 0;
    StarRec_PAL_memset(&t->w[1], 0, 18);
    StarRec_PAL_memset(t->cmd, 0, sizeof(t->cmd));
    StarRec_PAL_memset(t->rx, 0, sizeof(t->rx));
    StarRec_PAL_memset(t->tx, 0, sizeof(t->tx));
    MsgQ_DeInit(t->queue);
    return 0;
}
