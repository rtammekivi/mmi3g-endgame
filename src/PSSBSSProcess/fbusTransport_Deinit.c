/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTransport {
    int w[29];
    char cmd[40];
    char rx[700];
    int rxlen;
    int rxpos;
    int rxstate;
    char tx[0x8e0 - 0x364];
    int fd;
    char queue[4];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQ_DeInit(void *q) __asm__("FUN_081594e0");

int fbusTransport_Deinit(void *h) __asm__("FUN_080c26cc");

int fbusTransport_Deinit(void *h)
{
    struct fbusTransport *t = 0;

    if (h == 0)
        return 4;
    t = h;
    { register int m1 __asm__ ("r2") = -1; t->w[7] = m1; }
    t->w[16] = 0;
    t->w[18] = 1;
    t->w[17] = 0;
    t->w[19] = 0;
    t->w[20] = 0;
    t->w[21] = 0;
    t->w[22] = 0;
    t->w[23] = 0;
    t->w[24] = 0;
    t->w[25] = 0;
    t->w[26] = 0;
    t->w[27] = 0;
    t->w[28] = 0;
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
