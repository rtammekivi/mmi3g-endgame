/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTransport {
    int x00;
    char name[0x14];
    int x18;
    int x1c;
    int x20;
    int x24;
    int x28;
    int x2c;
    int x30;
    int x34;
    int x38;
    int x3c;
    int x40;
    int x44;
    int x48;
    int x4c;
    int x50;
    int x54;
    int x58;
    int x5c;
    int x60;
    int x64;
    int x68;
    int x6c;
    int x70;
    char rx[0x9c - 0x74];
    char tx[0x358 - 0x9c];
    int x358;
    int x35c;
    int x360;
    char phonet[0x8e0 - 0x364];
    void *fd;
    char queue[0x910 - 0x8e4];
    char queueBuf[1];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQueue_Create(void *q, int n, int size, void *buf) __asm__("FUN_08159474");

int fbusTransport_Init(void *h) __asm__("FUN_080c3238");

int fbusTransport_Init(void *h)
{
    struct fbusTransport *t = 0;
    int ret;

    if (h == 0)
        return 4;
    t = h;
    t->x1c = -1;
    t->x358 = 0;
    t->x35c = 0;
    t->x360 = 0;
    t->x00 = 0;
    t->x18 = 0;
    t->x20 = 0;
    t->x24 = 0;
    t->x28 = 0;
    t->x2c = 0;
    t->x30 = 0;
    t->x34 = 0;
    t->x3c = 0;
    t->x40 = 0;
    t->x44 = 0;
    t->x48 = 1;
    t->x4c = 0;
    t->x50 = 0;
    t->x54 = 0;
    t->x58 = 0;
    t->x5c = 0;
    t->x60 = 0;
    t->x64 = 0;
    t->x68 = 0;
    t->x6c = 0;
    t->x70 = 0;
    StarRec_PAL_memset(t->name, 0, 18);
    StarRec_PAL_memset(t->rx, 0, 40);
    StarRec_PAL_memset(t->tx, 0, 0x2bc);
    StarRec_PAL_memset(t->phonet, 0, 0x57c);
    t->x00 = 0;
    t->x5c = 0;
    t->x60 = 0;
    t->x64 = 0;
    t->x6c = 0;
    t->x68 = 1;
    t->x58 = 1;
    ret = MsgQueue_Create(t->queue, 10, 12, t->queueBuf) != 0 ? 3 : 0;
    return ret != 0 ? 3 : 0;
}
