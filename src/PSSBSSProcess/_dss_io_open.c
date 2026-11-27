/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dss_drv;
struct dss_fbus;

struct dss_srv {
    char pad000[0xf8];
    struct dss_fbus *fbusDrv;
    struct dss_drv *fbusCtx;
    struct dss_fbus *l2cDrv;
    struct dss_drv *l2cCtx;
};

struct dss_owner {
    char pad00[0x0c];
    struct dss_srv *srv;
};

struct dss_drv {
    char pad00[0x18];
    struct dss_owner *owner;
};

struct dss_open {
    void *drv;
    struct dss_drv *ctx;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");

extern const char dss_pathIrmc[] __asm__("s_082dda84");
extern const char dss_pathFbus[] __asm__("s_082dda94");
extern const char dss_pathFbusl2c[] __asm__("s_082ddaa8");
extern char dss_io[] __asm__("d_083d4df8");

void *_dss_io_open(const char *path, struct dss_open *o) __asm__("FUN_080bd0e0");

void *_dss_io_open(const char *path, struct dss_open *o)
{
    struct dss_srv *s = 0;

    if (path != 0)
    if (o != 0)
    if (StarRec_PAL_strcmp(path, dss_pathIrmc) != 0) {
        if (StarRec_PAL_strcmp(path, dss_pathFbus) == 0) {
            if (o->drv != 0 && o->ctx != 0) {
                if (o->ctx->owner != 0)
                    s = o->ctx->owner->srv;
                if (s != 0) {
                    s->fbusCtx = o->ctx;
                    s->fbusDrv = o->drv;
                    s->l2cDrv = 0;
                    s->l2cCtx = 0;
                }
            }
        } else if (StarRec_PAL_strcmp(path, dss_pathFbusl2c) == 0) {
            if (o->drv != 0 && o->ctx != 0) {
                if (o->ctx->owner != 0)
                    s = o->ctx->owner->srv;
                if (s != 0) {
                    s->fbusCtx = 0;
                    s->fbusDrv = 0;
                    s->l2cDrv = o->drv;
                    s->l2cCtx = o->ctx;
                }
            }
        }
    }
    return dss_io;
}
