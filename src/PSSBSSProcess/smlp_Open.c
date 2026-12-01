/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp {
    struct smlp *self;
    int mode;
    char name[20];
    void *cb;
    void *ctx;
    int f36;
    char pad40[0x1548 - 40];
    void *fd;
};

struct dss_open {
    void *drv;
    struct smlp *ctx;
};

char *StarRec_PAL_strcpy(char *dst, const char *src) __asm__("FUN_080488c0");
void *_dss_io_open(const char *path, struct dss_open *o) __asm__("FUN_080bd0e0");
int smlp_SetMode(struct smlp *p, int mode) __asm__("FUN_080b1bf8");
void smlp_ReadCb(void) __asm__("FUN_080b2018");

extern const char smlp_path[] __asm__("s_082d2ea8");

int smlp_Open(struct smlp *p, const char *name, void *cb, void *ctx) __asm__("FUN_080b1d0c");

int smlp_Open(struct smlp *p, const char *name, void *cb, void *ctx)
{
    struct dss_open o;

    if (!p)
        return 4;
    if (!name)
        return 4;
    if (!cb)
        return 4;
    {
        register struct smlp *h __asm__("r9") = p;
        if (p != p->self)
            return 3;
        p->cb = cb;
        p->ctx = ctx;
        StarRec_PAL_strcpy(p->name, name);
        o.ctx = h;
        o.drv = smlp_ReadCb;
        {
            void *fd = _dss_io_open(smlp_path, &o);
            register int off __asm__("r8") = 0x153c;
            __asm__ ("" : "+r" (off));
            off += (int)h;
            ((void **)off)[3] = fd;
            if (fd == 0)
                return 3;
        }
        smlp_SetMode(h, 4);
    }
    return 0;
}
