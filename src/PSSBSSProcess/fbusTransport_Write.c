/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusCmd {
    int type;
    int len;
    void *data;
};

struct fbusTransport {
    char pad000[0x18];
    int dev;
    char pad01c[0x5c - 0x1c];
    int txState;
    char pad060[0x68 - 0x60];
    int state;
    char pad06c[0x74 - 0x6c];
    unsigned char tx[0x8e0 - 0x74];
    int fd;
    int ret;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08048e38");
int _dss_io_write(int dev, int fd, struct fbusCmd *cmd, int flags) __asm__("FUN_080bd1a8");

int fbusTransport_Write(const void *data, int len, void *ctx) __asm__("FUN_080c2d58");

int fbusTransport_Write(const void *data, int len, void *ctx)
{
    struct fbusCmd cmd;
    struct fbusTransport *t = ctx;
    int fd;

    if (t == 0)
        return 0;
    if (data == 0)
        return 0;
    if (len <= 0)
        return 0;
    __asm__ ("" : : "r"(len)); __asm__ ("" : : "r"(len)); register int *p __asm__("r9") = (int *)((char *)t + 64); if (p[10] != 3)
        return 0;
    if (p[7] != 1)
        return 0;
    StarRec_PAL_memcpy(t->tx, data, len);
    fd = t->fd;
    cmd.data = t->tx;
    p[7] = 2;
    cmd.len = len;
    cmd.type = 0;
    if (_dss_io_write(t->dev, fd, &cmd, 0) < 0) {
        p[7] = 1;
        return 0;
    }
    return len;
}
