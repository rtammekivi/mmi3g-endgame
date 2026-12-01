/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusCmd {
    int type;
    int len;
    void *data;
};

struct fbusl2cTransport {
    char pad000[0x18];
    int dev;
    char pad01c[0x74 - 0x1c];
    int txState;
    char pad078[0x80 - 0x78];
    int state;
    int busy;
    char pad088[0x94 - 0x88];
    unsigned char tx[0x8e4 - 0x94];
    int fd;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08048e38");
int _dss_io_write(int dev, int fd, struct fbusCmd *cmd, int flags) __asm__("FUN_080bd1a8");

int fbusl2cTransport_Write(const void *data, int len, void *ctx) __asm__("FUN_080c1ed4");

int fbusl2cTransport_Write(const void *data, int len, void *ctx)
{
    struct fbusCmd cmd;
    struct fbusl2cTransport *t = ctx;
    int fd;

    if (t == 0)
        return 0;
    if (data == 0)
        return 0;
    if (len <= 0)
        return 0;
    register int *p __asm__("r12") = (int *)((char *)t + 124); if (p[1] != 3)
        return 0;
    if (t->txState != 1)
        return 0;
    StarRec_PAL_memcpy(t->tx, data, len);
    fd = t->fd;
    cmd.data = t->tx;
    int (*fn)(int, int, struct fbusCmd *, int) = _dss_io_write;
    int two = 2;
    __asm__ ("" : "+r"(two) : "r"(fn));
    t->txState = two;
    p[2] = two;
    cmd.len = len;
    cmd.type = 0;
    if (fn(t->dev, fd, &cmd, 0) < 0) {
        t->txState = 1;
        p[2] = 1;
        return 0;
    }
    return len;
}
