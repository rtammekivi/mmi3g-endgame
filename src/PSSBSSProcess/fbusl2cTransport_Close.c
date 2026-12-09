/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct FbusPhonet;

struct fbusl2cTransport {
    void *cb;
    char name[0x14];
    void *ctx;
    char pad01c[0x70 - 0x1c];
    unsigned int state;
    char pad074[0x368 - 0x74];
    char phonet[0x8e4 - 0x368];
    void *fd;
};

int _dss_io_close(int fd) __asm__("FUN_080bd198");
int FbusPhonet_Check(struct FbusPhonet *p) __asm__("FUN_080c3362");

int fbusl2cTransport_Close(struct fbusl2cTransport *t) __asm__("FUN_080c19c4");

int fbusl2cTransport_Close(struct fbusl2cTransport *t)
{
    int ret;

    if (t != 0) {
        ret = 3;
        while (({
            FbusPhonet_Check((struct FbusPhonet *)t->phonet);
            if (t->state <= 1)
                return ret;
            t->state = 2;
            _dss_io_close((int)t->fd) < 0;
        }))
            return ret;
        return 0;
    }
    return 4;
}
