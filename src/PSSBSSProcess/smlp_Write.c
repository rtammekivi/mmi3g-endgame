/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-delete-null-pointer-checks */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    int arg;
    int len;
    int type;
    int busy;
    char pad44[60 - 44];
    int f60;
    int f64;
    int f68;
    int f72;
    int f76;
    int state;
    char pad84[0x152c - 84];
    long pending;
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
int smlp_Start(struct smlp *h) __asm__("FUN_080b1dcc");
void *smlp_FindEntry(int key) __asm__("FUN_080b1e18");

int smlp_Write(struct smlp *h, struct smlp_ev *ev) __asm__("FUN_080b1e44");

static __inline__ int sWrite(struct smlp *h, struct smlp_ev *ev)
{
    struct smlp_req r0;
    struct smlp_req r2;
    struct smlp_req r4;

    if (h != h->self)
        return 3;
    if ((ev->type != 5) & (ev->type != 9))
        h->type = ev->type;
    switch ((unsigned)ev->type) {
    case 0:
        r0.op = 0;
        r0.val = (int)h->name;
        if (_dss_io_ctl(h->len, h->fd, &r0, 0) < 0)
            return 3;
        smlp_SetMode(h, 8);
        return 0;
    case 1:
        return smlp_Start(h);
    case 2:
        r2.op = 3;
        r2.val = (int)smlp_FindEntry(1);
        if (_dss_io_ctl(h->len, h->fd, &r2, 0) < 0)
            return 3;
        smlp_SetMode(h, 32);
        return 0;
    case 4: {
        int *d = ev->f;
        if (d == 0)
            return 4;
        h->f60 = d[1];
        h->pending = 0;
        h->f64 = d[2];
        h->f72 = 1;
        h->f76 = 0;
        h->state = 0;
        r4.op = 3;
        r4.val = (int)smlp_FindEntry(2);
        if (_dss_io_ctl(h->len, h->fd, &r4, 0) < 0)
            return 3;
        smlp_SetMode(h, 32);
        return 0;
    }
    case 5: {
        int *d = ev->f;
        if (d == 0)
            return 4;
        if (h->f64 > 0)
            return 3;
        h->f60 = d[0];
        h->f64 = d[1];
        h->f68 = 0;
        smlp_SetMode(h, 64);
        return 0;
    }
    case 3:
    case 6:
    case 7:
    case 8:
        return 2;
    case 9: {
        int *d = ev->f;
        if (h == 0)
            return 4;
        if (d == 0)
            return 4;
        h->busy = 1;
        return 0;
    }
    default:
        return 3;
    }
}

int smlp_Write(struct smlp *h, struct smlp_ev *ev)
{
    if (h == 0)
        return 4;
    if (ev == 0)
        return 4;
    return sWrite(h, ev);
}
