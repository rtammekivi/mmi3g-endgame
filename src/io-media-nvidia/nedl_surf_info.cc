/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-regmove */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct info {
    short w;
    short h;
    int x4;
    int x8;
    int xc;
    int x10;
    int x14;
    int x18;
    int x1c;
    int x20;
    int x24;
};

struct nedl {
    char pad0[0x28c];
    void *surf[4];
};

int nv_surf_get_info(void *s, int *a, int *b, short *c, short *d, int *e, int *f, int *g, int *h, int *i) __asm__("FUN_0814c900");
int nv_surf_get_size(void *s, int *a, int *b) __asm__("FUN_0814c960");

int nedl_cmd_surf_info(nedl *self, nedl_msg *m) __asm__("FUN_0809c7a0");

int nedl_cmd_surf_info(nedl *self, nedl_msg *m)
{
    if ((unsigned int)m->arg[0] <= 3) {
        info *p = (info *)m->arg[1];
        nv_surf_get_info(self->surf[m->arg[0]], &p->x4, &p->x8, &p->w, &p->h, &p->xc, &p->x10, &p->x14, &p->x18, &p->x1c);
        info *q = (info *)m->arg[1];
        nv_surf_get_size(self->surf[m->arg[0]], &q->x20, &q->x24);
    } else {
        *m->result = 0x8000000a;
    }
    return 0;
}
