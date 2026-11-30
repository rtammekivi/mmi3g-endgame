/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int f36;
    char pad40[0x1548 - 40];
    int fd;
};

struct smlp_req {
    long op;
    int val;
};

int _dss_io_ctl(int a, int fd, struct smlp_req *r, int n) __asm__("FUN_080bd1a8");
int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");
int smlp_Start(struct smlp *h) __asm__("FUN_080b1dcc");

int smlp_Start(struct smlp *h)
{
    struct smlp_req r;

    if (!h)
        return 4;
    r.op = 1;
    if (_dss_io_ctl(h->len, h->fd, &r, 0) < 0)
        return 3;
    smlp_SetMode(h, 0x200);
    return 0;
}
