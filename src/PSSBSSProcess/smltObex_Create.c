/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlt_state {
    int f0;
    unsigned char state;
};

struct smlt_obex {
    char pad0[8];
    const void *ops;
    int f0c;
    unsigned char *buf;
    unsigned short len;
};

struct smlt {
    char pad[32];
    struct smlt_state *st;
    char pad24[52 - 36];
    struct smlt_obex obex;
    char pad76[0x2e8 - 76];
    unsigned char mode;
    char pad2e9[0x308 - 0x2e9];
    unsigned char buf[0x344 - 0x308];
};

void *internStarRec_PAL_malloc(int n) __asm__("FUN_08047b68");
void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
int obex_start(struct smlt_obex *o, void *cb, unsigned char mode) __asm__("FUN_081e3178");
int smltObex_Event() __asm__("FUN_080b4154");
int smlt_Free(struct smlt *t) __asm__("FUN_080b3ce8");

extern const char smltObex_ops[] __asm__("d_082d2f88");

struct smlt *smltObex_Create(struct smlt_state *st, unsigned char mode) __asm__("FUN_080b3d28");

struct smlt *smltObex_Create(struct smlt_state *st, unsigned char mode)
{
    struct smlt *t;
    struct smlt_obex *o;

    if (st->state != 1)
        return 0;
    t = internStarRec_PAL_malloc(sizeof *t);
    if (t == 0)
        return 0;
    bt_memset(t, 0, sizeof *t);
    o = &t->obex;
    bt_memset(o, 0, 0x158);
    t->st = st;
    o->buf = t->buf;
    o->len = 52;
    o->ops = smltObex_ops;
    if (obex_start(o, smltObex_Event, mode) != 0) {
        smlt_Free(t);
        return 0;
    }
    t->mode = mode;
    return t;
}
