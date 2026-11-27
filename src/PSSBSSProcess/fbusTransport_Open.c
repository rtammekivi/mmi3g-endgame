/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusTransport {
    void *cb;
    char name[0x14];
    void *ctx;
    int x1c;
    int x20;
    int x24;
    int x28;
    int x2c;
    int x30;
    char pad034[0x58 - 0x34];
    unsigned int state;
    char pad05c[0x364 - 0x5c];
    char phonet[0x8e0 - 0x364];
    void *fd;
};

struct dss_open {
    void *drv;
    void *ctx;
};

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int FbusPhonet_Init(void *p, void *notify, void *write, void *ctx, unsigned int mode) __asm__("FUN_080c3318");
void fbusTransport_Notify(void) __asm__("FUN_080c2a58");
void fbusTransport_Write(void) __asm__("FUN_080c2d58");
void fbusTransport_ReadCb(void) __asm__("FUN_080c2de4");
void *_dss_io_open(const char *path, struct dss_open *o) __asm__("FUN_080bd0e0");
extern const char fbusTransport_path[] __asm__("s_082e3a38");

int fbusTransport_Open(void *h, const char *name, void *cb, void *ctx) __asm__("FUN_080c2778");

int fbusTransport_Open(void *h, const char *name, void *cb, void *ctx)
{
    struct dss_open o;
    struct fbusTransport *t = 0;

    if (h == 0)
        return 4;
    if (name == 0)
        return 4;
    if (cb == 0)
        return 4;
    t = h;
    StarRec_PAL_strcpy(t->name, name);
    t->cb = cb;
    t->state = 2;
    t->x1c = -1;
    t->ctx = ctx;
    t->x20 = 1;
    t->x30 = 0;
    t->x2c = 0;
    t->x28 = 0;
    t->x24 = 0;
    FbusPhonet_Init(t->phonet, fbusTransport_Notify, fbusTransport_Write, t, 0);
    o.drv = fbusTransport_ReadCb;
    o.ctx = t;
    t->fd = _dss_io_open(fbusTransport_path, &o);
    if (t->fd == 0)
        return 3;
    return 0;
}
