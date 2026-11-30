/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int f36;
    int busy;
    char pad44[36];
    int state;
    char pad84[0x152c - 84];
    int pending;
    char pad1530[0x1548 - 0x1530];
    int fd;
};

struct smlp_req {
    long op;
    int val;
};

struct smlp_ev {
    int type;
    int f[4];
};

int _dss_io_ctl(int a, int fd, struct smlp_req *r, int n) __asm__("FUN_080bd1a8");
int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");
void smlp_Forward(struct smlp *p, struct smlp_ev *r) __asm__("FUN_080b1f8c");

void smlp_Stop(struct smlp *h) __asm__("FUN_080b1fa8");

void smlp_Stop(struct smlp *h)
{
    struct smlp_ev ev;
    struct smlp_req r;

    if (h->state != 1) {
        r.op = 4;
        _dss_io_ctl(h->len, h->fd, &r, 0);
        smlp_SetMode(h, 0x100);
    } else {
        h->busy = 0;
        smlp_SetMode(h, 16);
        ev.type = 7;
        smlp_Forward(h, &ev);
    }
    h->pending = 0;
}
