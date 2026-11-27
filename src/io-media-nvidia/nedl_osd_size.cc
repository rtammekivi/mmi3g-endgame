/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: _Znaj=0x08044fdc _ZdaPv=0x08045984 */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct osd {
    int x0;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    unsigned int w;
    unsigned int h;
    unsigned char *buf;
    int x220;
    int x224;
    int x228;
};

struct nedl {
    char pad0[0x1fc];
    osd o;
    char pad22c[0x244 - 0x22c];
    int x244;
    char pad248[0x288 - 0x248];
    void *dev;
    char pad28c[0x2bc - 0x28c];
    void *port;
    char pad2c0[0x4f8 - 0x2c0];
    int x4f8;
    char pad4fc[0x530 - 0x4fc];
    int x530;
};

extern "C" void *_Znaj(unsigned int n);
extern "C" void _ZdaPv(void *p);
void *nv_port_alloc(void *dev, unsigned int w, unsigned int h) __asm__("FUN_08149c60");
int nv_port_free(void *p) __asm__("FUN_08151fa0");

int nedl_cmd_set_osd_size(nedl *self, nedl_msg *m) __asm__("FUN_0809c360");

int nedl_cmd_set_osd_size(nedl *self, nedl_msg *m)
{
    osd *o = &self->o;
    {
        int h = m->arg[2];
        int w = m->arg[1];
        o->w = w;
        o->h = h;
    }
    self->x530 = 0;
    if (o->buf)
        _ZdaPv(o->buf);
    o->buf = (unsigned char *)_Znaj(o->w * o->h);
    if (self->x244) {
        if (self->port) {
            nv_port_free(self->port);
            self->port = 0;
        }
        self->port = nv_port_alloc(self->dev, *(unsigned short *)&o->w, *(unsigned short *)&o->h);
    }
    self->o.x220 = 1;
    self->o.x228 = 0;
    self->x4f8 = 0;
    return 0;
}
