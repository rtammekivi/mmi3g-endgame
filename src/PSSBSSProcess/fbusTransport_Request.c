/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTransport_evt {
    int type;
    int value;
    int pad[3];
};

struct fbusTransport {
    void (*cb)(struct fbusTransport_evt *evt, void *ctx);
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
    int state;
    char pad05c[0x68 - 0x5c];
    int x68;
    unsigned int x6c;
    unsigned int x70;
    char pad074[0x364 - 0x74];
    char phonet[0x8e0 - 0x364];
    void *fd;
};

struct fbusTransport_cfg {
    int a;
    int b;
    int c;
};

struct fbusTransport_req {
    int type;
    struct fbusTransport_cfg cfg;
};

struct fbusTransport_ctl {
    int cmd;
    int x4;
    char *name;
};

struct FbusPhonet_req {
    unsigned char type;
    unsigned char pad1[3];
    unsigned char mode;
    unsigned char pad5[11];
};

int _dss_io_ctl(void *ctx, void *fd, struct fbusTransport_ctl *r, int n) __asm__("FUN_080bd1a8");
int FbusPhonet_Request(void *p, struct FbusPhonet_req *r) __asm__("FUN_080c3608");
unsigned int GPhoneTimer_Deadline(unsigned int ms) __asm__("FUN_0815cde4");

int fbusTransport_Request(void *h, struct fbusTransport_req *r) __asm__("FUN_080c2878");

static int sFbusTransport_SetMode(struct fbusTransport *t, struct fbusTransport_cfg *c0)
{
    struct FbusPhonet_req req;
    int tmp;

    t->x20 = 2;
    {
        register struct fbusTransport_cfg *c __asm__("r3") = c0;
        t->x3c = c->b;
        tmp = c->c;
    }
    {
        register int a __asm__("r3") = c0->a;
        t->x40 = tmp;
        t->x44 = 0;
        switch (a) {
        case 1:
            t->mode = 6;
            break;
        case 2:
            t->mode = 5;
            break;
        case 4:
            t->mode = 1;
            break;
        case 8:
            t->mode = 3;
            break;
        case 16:
            t->mode = 2;
            break;
        default:
            return 3;
        }
    }
    req.type = 3;
    req.mode = t->mode;
    FbusPhonet_Request(t->phonet, &req);
    t->x70 = GPhoneTimer_Deadline(2000);
    return 0;
}

int fbusTransport_Request(void *h, struct fbusTransport_req *r)
{
    struct fbusTransport *t = 0;
    struct fbusTransport_ctl ctl;
    struct FbusPhonet_req req;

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
    case 0: {
        unsigned int dl;
        t->state = 3;
        t->x68 = 2;
        dl = GPhoneTimer_Deadline(30000);
        ctl.cmd = 1;
        t->x6c = dl;
        ctl.name = t->name;
        if (_dss_io_ctl(t->ctx, t->fd, &ctl, 0) < 0)
            return 3;
        return 0;
    }
    case 1:
        t->state = 7;
        t->x68 = 4;
        ctl.cmd = 2;
        if (_dss_io_ctl(t->ctx, t->fd, &ctl, 0) < 0)
            return 3;
        return 0;
    case 2:
        t->x20 = 2;
        req.type = 2;
        FbusPhonet_Request(t->phonet, &req);
        t->x70 = GPhoneTimer_Deadline(2000);
        return 0;
    case 4:
        return sFbusTransport_SetMode(t, &r->cfg);
    case 5:
        t->x3c = r->cfg.a;
        t->x40 = r->cfg.b;
        t->x44 = 0;
        t->x48 = 0;
        return 0;
    case 9:
        if (t->x20 <= 1) {
            struct fbusTransport_evt evt;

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
