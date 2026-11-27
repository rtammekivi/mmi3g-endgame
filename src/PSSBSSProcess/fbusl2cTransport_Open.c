/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct fbusl2cTransport {
    void *cb;
    char name[0x14];
    void *ctx;
    int x1c;
    int x20;
    int x24;
    int x28;
    int x2c;
    int x30;
    char pad034[0x70 - 0x34];
    unsigned int state;
    char pad074[0x368 - 0x74];
    char phonet[0x8e4 - 0x368];
    void *fd;
};

struct dss_open {
    void *drv;
    void *ctx;
};

char *StarRec_PAL_strcpy(char *d, const char *s) __asm__("FUN_080488c0");
int FbusPhonet_Init(void *p, void *notify, void *write, void *ctx, unsigned int mode) __asm__("FUN_080c3318");
void fbusl2cTransport_Notify(void) __asm__("FUN_080c1bdc");
void fbusl2cTransport_Write(void) __asm__("FUN_080c1ed4");
void fbusl2cTransport_ReadCb(void) __asm__("FUN_080c1f70");
void *_dss_io_open(const char *path, struct dss_open *o) __asm__("FUN_080bd0e0");
extern const char fbusl2cTransport_path[] __asm__("s_082e39cc");

int fbusl2cTransport_Open(struct fbusl2cTransport *t, const char *name, void *cb, void *ctx) __asm__("FUN_080c191c");

int fbusl2cTransport_Open(struct fbusl2cTransport *t, const char *name, void *cb, void *ctx)
{
    struct dss_open o;

    if (t == 0)
        return 4;
    if (name == 0)
        return 4;
    if (cb == 0)
        return 4;
    StarRec_PAL_strcpy(t->name, name);
    t->state = 2;
    t->x1c = -1;
    t->x20 = 1;
    t->x30 = 0;
    t->x2c = 0;
    t->x28 = 0;
    t->x24 = 0;
    t->cb = cb;
    t->ctx = ctx;
    FbusPhonet_Init(t->phonet, fbusl2cTransport_Notify, fbusl2cTransport_Write, t, 1);
    o.drv = fbusl2cTransport_ReadCb;
    o.ctx = t;
    t->fd = _dss_io_open(fbusl2cTransport_path, &o);
    if (t->fd == 0)
        return 3;
    return 0;
}
