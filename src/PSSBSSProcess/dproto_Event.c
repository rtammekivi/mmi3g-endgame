/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_data {
    int a;
    int b;
    int c;
};

struct dproto_ev {
    int type;
    int sub;
    union {
        struct dproto_data data;
        struct {
            int idx;
            int val;
        } set;
    } u;
};

struct dproto_msg {
    int type;
    int val;
    struct dproto_data data;
};

struct dproto_h {
    char pad0[36];
    int f24;
    char pad40[0x16a8 - 40];
    int f16a8;
    int f16ac;
    char pad16b0[0x2068 - 0x16b0];
    int flags[1];
};

void dproto_Dispatch(struct dproto_h *c, struct dproto_msg *m) __asm__("FUN_080ae6c6");

void dproto_Event(struct dproto_ev *e, struct dproto_h *h) __asm__("FUN_080ae9e4");

void dproto_Event(struct dproto_ev *e, struct dproto_h *h)
{
    if (e == 0 || h == 0)
        return;
    {
        struct dproto_h *c = h;
        struct dproto_msg m;

    switch (e->type) {
    case 1:
        m.type = 0;
        break;
    case 2:
        m.type = 1;
        break;
    case 3:
        c->flags[e->u.set.idx] = 1;
        c->f24 = e->u.set.val;
        return;
    case 4:
        c->f16a8 = 1;
        return;
    case 5:
        if (e->sub == 2) {
            m.data = e->u.data;
            m.type = 4;
            dproto_Dispatch(c, &m);
        }
        c->f16ac = 1;
        return;
    case 6:
        m.type = 5;
        break;
    case 7:
        m.type = 6;
        break;
    case 8:
        m.type = 7;
        break;
    case 9:
        m.type = 8;
        break;
    case 10:
        m.type = 9;
        break;
    case 11:
        m.type = 10;
        break;
    case 12:
        m.type = 11;
        break;
    default:
        return;
    }
    dproto_Dispatch(c, &m);
    }
}
