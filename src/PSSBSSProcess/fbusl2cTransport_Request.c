/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusl2cTransport_evt {
    int type;
    int value;
    int pad[3];
};

struct FbusPhonet_req {
    unsigned char type;
    unsigned char pad1[3];
    unsigned char mode;
    unsigned char pad5[11];
};

struct fbusl2cTransport {
    void (*cb)(struct fbusl2cTransport_evt *evt, void *ctx);
    char name[0x14];
    void *ctx;
    int x1c;
    unsigned long x20;
    char pad024[0x34 - 0x24];
    int x34;
    unsigned char mode;
    char pad039[0x3c - 0x39];
    int x3c;
    int x40;
    int x44;
    int x48;
    char pad04c[0x58 - 0x4c];
    int x58;
    int x5c;
    struct FbusPhonet_req pending;
    int state;
    char pad074[0x80 - 0x74];
    int x80;
    int pad084;
    unsigned long x88;
    unsigned int x8c;
    char pad090[0x368 - 0x90];
    char phonet[0x8e4 - 0x368];
    void *fd;
};

struct fbusl2cTransport_cfg {
    int a;
    int b;
    int c;
};

struct fbusl2cTransport_req {
    int type;
    struct fbusl2cTransport_cfg cfg;
};

struct fbusl2cTransport_ctl {
    int cmd;
    int x4;
    char *name;
};

int _dss_io_ctl(void *ctx, void *fd, struct fbusl2cTransport_ctl *r, int n) __asm__("FUN_080bd1a8");
int FbusPhonet_Request(void *p, struct FbusPhonet_req *r) __asm__("FUN_080c3608");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");

int fbusl2cTransport_Request(void *h, struct fbusl2cTransport_req *r) __asm__("FUN_080c1a1c");

static int sFbusl2cTransport_SetMode(struct fbusl2cTransport *t, struct fbusl2cTransport_req *r)
{
    struct FbusPhonet_req req;
    int tmp;

    t->x20 = 2;
    {
        register struct fbusl2cTransport_cfg *c __asm__("r3") = &r->cfg;
        tmp = r->cfg.a;
        t->x3c = c->b;
        t->x40 = c->c;
    }
    t->x44 = 0;
    switch (tmp) {
    case 1:
        t->mode = 6;
        break;
    case 2:
        t->mode = 5;
        break;
    default:
        return 3;
    }
    req.type = 3;
    req.mode = t->mode;
    if (t->x58 == 1) {
        StarRec_PAL_memcpy(&t->pending, &req, sizeof req);
        t->x5c = 1;
    } else {
        FbusPhonet_Request(t->phonet, &req);
        t->x8c = GPhoneTimer_Deadline(40000);
    }
    return 0;
}

int fbusl2cTransport_Request(void *h, struct fbusl2cTransport_req *r)
{
    struct fbusl2cTransport *t = 0;
    struct fbusl2cTransport_ctl ctl;
    unsigned int dl;

    if (h == 0)
        return 4;
    if (r == 0)
        return 4;
    t = h;
    if (!(t->x20 == 1 || (t->x20 == 6 && r->type == 5) || r->type == 9))
        return 3;
    if (t->state == 6 && (r->type != 5 & r->type != 9))
        t->x1c = r->type;
    switch (r->type) {
    case 0:
        t->state = 3;
        t->x80 = 2;
        t->x58 = 0;
        t->x5c = 0;
        dl = GPhoneTimer_Deadline(30000);
        ctl.cmd = 1;
        t->x88 = dl;
        ctl.name = t->name;
        goto send;
    case 1:
        t->state = 7;
        t->x80 = 4;
        t->x88 = GPhoneTimer_Deadline(6000);
        ctl.cmd = 2;
    send:
        if (_dss_io_ctl(t->ctx, t->fd, &ctl, 0) < 0)
            return 3;
        return 0;
    case 2:
        t->x20 = 3;
        return 0;
    case 4:
        return sFbusl2cTransport_SetMode(t, r);
    case 5:
        t->x3c = r->cfg.a;
        t->x40 = r->cfg.b;
        t->x44 = 0;
        t->x48 = 0;
        return 0;
    case 9:
        if (t->x20 <= 1) {
            struct fbusl2cTransport_evt evt;

            evt.type = 0;
            evt.value = t->x1c;
            t->cb(&evt, t->ctx);
        } else
            t->x34 = 1;
        return 0;
    default:
        return 3;
    }
}
