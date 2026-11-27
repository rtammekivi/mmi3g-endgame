/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusl2cTransport {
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
    int x74;
    int x78;
    int x7c;
    int x80;
    int x84;
    int x88;
    int x8c;
    int x90;
    char rx[0xbc - 0x94];
    char tx[0x33c + 0x20 - 0xbc];
    int x35c;
    int x360;
    int x364;
    char phonet[0x8e4 - 0x368];
    void *fd;
    char queue[0x914 - 0x8e8];
    char queueBuf[1];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int MsgQueue_Create(void *q, int n, int size, void *buf) __asm__("FUN_08159474");

int fbusl2cTransport_Init(struct fbusl2cTransport *t) __asm__("FUN_080c24ec");

int fbusl2cTransport_Init(struct fbusl2cTransport *t)
{
    int ret;

    if (t == 0)
        return 4;
    t->x00 = 0;
    t->x1c = -1;
    t->x35c = 0;
    t->x360 = 0;
    t->x364 = 0;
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
    t->x58 = 0;
    t->x5c = 0;
    t->x4c = 0;
    t->x50 = 0;
    t->x54 = 0;
    t->x74 = 0;
    t->x78 = 0;
    t->x7c = 0;
    t->x84 = 0;
    t->x88 = 0;
    t->x8c = 0;
    t->x90 = 0;
    t->x48 = 1;
    StarRec_PAL_memset(t->name, 0, 18);
    StarRec_PAL_memset(t->rx, 0, 40);
    StarRec_PAL_memset(t->tx, 0, 0x2a0);
    StarRec_PAL_memset(t->phonet, 0, 0x57c);
    t->x80 = 1;
    t->x70 = 1;
    ret = MsgQueue_Create(t->queue, 10, 12, t->queueBuf) != 0 ? 3 : 0;
    return ret != 0 ? 3 : 0;
}
