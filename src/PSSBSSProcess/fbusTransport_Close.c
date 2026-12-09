/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct FbusPhonet;

struct fbusTransport {
    void *cb;
    char name[0x14];
    void *ctx;
    char pad01c[0x58 - 0x1c];
    unsigned int state;
    char pad05c[0x364 - 0x5c];
    char phonet[0x8e0 - 0x364];
    void *fd;
};

int _dss_io_close(int fd) __asm__("FUN_080bd198");
int FbusPhonet_Check(struct FbusPhonet *p) __asm__("FUN_080c3362");

int fbusTransport_Close(struct fbusTransport *t) __asm__("FUN_080c2820");

int fbusTransport_Close(struct fbusTransport *p)
{
    struct fbusTransport *t;
    int ret;

    if (p != 0) {
        t = p;
        ret = 3;
        while (({
            struct fbusTransport *tt = t;
            int (*chk)(struct FbusPhonet *) = FbusPhonet_Check;
            __asm__ ("" : "+r" (chk), "+r" (tt));
            chk((struct FbusPhonet *)tt->phonet);
            if (t->state <= 1)
                return ret;
            t->state = 2;
            _dss_io_close((int)t->fd) < 0;
        }))
            { __asm__ ("" : : "r" (t)); return ret; }
        return 0;
    }
    return 4;
}
