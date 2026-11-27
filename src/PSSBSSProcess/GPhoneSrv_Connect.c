/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GPhoneSrvIo {
    void *h;
    int nch;
    unsigned int ch[1];
};

struct GPhoneSrvCfg {
    int a;
    int b;
};

struct GPhoneSrvLink {
    char pad0[0x14];
    struct GPhoneSrvCfg cfg;
    unsigned int maxLen;
    int (*open)(void *ctx, void *d, struct GPhoneSrvIo *io);
    int (*close)(void *ctx);
    char pad28[0x2c - 0x28];
    void *ctx;
};

struct GPhoneSrv {
    void *phone;
    char pad4[0x8 - 0x4];
    unsigned init : 1;
    unsigned connected : 1;
    unsigned : 30;
    struct GPhoneSrvIo *io;
    char buf[0x1bbc - 0x10];
    struct GPhoneSrvLink link;
};

struct GPhoneSrvName {
    int w[3];
};

struct GPhoneSrvConn {
    char pad0[0x1bc4];
    struct GPhoneSrvName name;
    char pad1bd0[0x1bd8 - 0x1bd0];
    char addr[0x10];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
int GPhoneSrv_ParseAddr(char *name, char *addr) __asm__("FUN_081632bc");
void GPhoneSrv_Reset(struct GPhoneSrv *s) __asm__("FUN_0815c784");
int GPhoneSrv_SetSimState(struct GPhoneSrv *s, unsigned int state) __asm__("FUN_0815c694");
int GPhoneSrv_FlushChannel(struct GPhoneSrv *d, unsigned int ch) __asm__("FUN_0815b948");

int GPhoneSrv_Connect(struct GPhoneSrv *d, struct GPhoneSrvIo *io, const struct GPhoneSrvName *name, struct GPhoneSrvCfg *cfg) __asm__("FUN_0815cba8");

int GPhoneSrv_Connect(struct GPhoneSrv *d, struct GPhoneSrvIo *io, const struct GPhoneSrvName *name, struct GPhoneSrvCfg *cfg)
{
    int ret;
    int i = 0;
    struct GPhoneSrvConn *c = (struct GPhoneSrvConn *)d;

    if (d == 0)
        return -9999;
    if (io == 0)
        ret = -1001;
    else if (!d->init)
        ret = -100;
    else if (d->connected)
        ret = -101;
    else {
        c->name = *name;
        d->link.cfg = *cfg;
        StarRec_PAL_memset(c->addr, 0, 16);
        ret = GPhoneSrv_ParseAddr((char *)&c->name, c->addr);
        if (ret == 0) {
            if (d->link.maxLen > 0x1bb4)
                ret = -204;
            else {
                d->link.ctx = d->buf;
                d->io = io;
                GPhoneSrv_Reset(d);
                GPhoneSrv_SetSimState(d, 1);
                StarRec_PAL_memset(d->link.ctx, 0, 4);
                ret = d->link.open(d->link.ctx, d, io);
                for (; i < io->nch; i++)
                    GPhoneSrv_FlushChannel(d, io->ch[i]);
                if (ret == 0)
                    d->connected = 1;
            }
        }
    }
    return ret;
}
