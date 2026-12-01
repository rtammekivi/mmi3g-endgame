/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_sub {
    char pad[44];
    int f2c;
    int f30;
    int f34;
    int f38;
};

struct dproto {
    struct dproto *self;
    int state;
    int f8;
    int f12;
    int f16;
    int f20;
    int f24;
    int f28;
    int f32;
    int f36;
    char ctx[0x167c - 40];
    struct dproto_sub sub;
    char buf[0x2068 - 0x16b8];
    int f2068[4];
    int f2078;
};

struct dproto_cmd {
    int type;
    int a;
    int b;
    int c;
};

struct dproto_ev {
    long type;
    int a;
    void *p;
    int len;
    int f10;
};

void dproto_Dispatch(struct dproto *h, struct dproto_ev *ev) __asm__("FUN_080ae6c6");
int dproto_Call16a0(struct dproto *h, struct dproto_ev *ev) __asm__("FUN_080ae6e2");

int dproto_Write(struct dproto *h, struct dproto_cmd *cmd) __asm__("FUN_080ae710");

int dproto_Write(struct dproto *h, struct dproto_cmd *cmd)
{
    struct dproto_ev ev;
    struct dproto_ev ev2;
    int i;

    if (!h)
        return 3;
    if (!cmd)
        return 3;
    if (h != h->self)
        return 2;
    if (cmd->type != 5 && cmd->type != 9)
        h->f16 = cmd->type;
    switch (cmd->type) {
    case 0:
        ev.type = 0;
        break;
    case 1:
        ev.type = 1;
        break;
    case 2:
        ev.type = 2;
        break;
    case 3:
        ev.type = 3;
        break;
    case 4:
        ev.len = 4;
        ev.p = h->buf;
        ev.type = 4;
        ev.a = cmd->a;
        h->f24 = 0;
        h->f28 = cmd->b;
        h->f32 = cmd->c;
        h->f36 = 0;
        h->f2078 = 0;
        h->sub.f2c = 0;
        h->sub.f30 = 0;
        h->sub.f38 = 0;
        for (i = 0; i < 4; i++)
            h->f2068[i] = 0;
        h->sub.f34 = 0;
        break;
    case 5:
        if (h->f32 > 0) {
            ev2.type = 5;
            dproto_Dispatch(h, &ev2);
            return 0;
        }
        h->f24 = 0;
        h->f28 = cmd->a;
        h->f32 = cmd->b;
        h->sub.f34 = 0;
        return 0;
    case 6:
        ev.type = 6;
        break;
    case 7:
        ev.type = 7;
        break;
    case 8:
        ev.type = 8;
        break;
    case 9:
        h->f20 = 1;
        ev.type = 9;
        break;
    default:
        return 2;
    }
    if (dproto_Call16a0(h, &ev))
        return 2;
    return 0;
}
