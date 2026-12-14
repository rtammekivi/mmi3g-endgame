/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __fpscr_values=0x0837a6b4 */
struct nedl_msg {
    int cmd;
    int arg[18];
    void *sync;
    int *result;
};

struct vmode {
    int w;
    unsigned int h;
    int x8;
    float rate;
    int x10;
    int x14;
    int x18;
    int x1c;
    int x20;
};

struct rect {
    int x;
    int y;
    int w;
    int h;
};

struct vstate {
    int state;
    int pal;
    char pad8[48 - 8];
    int w;
    unsigned int h;
    char pad38[68 - 56];
    float rate;
};

void nedl_reset_a(void *p, int v) __asm__("FUN_080a0b20");
int nv_vip_reconfigure(void *self) __asm__("FUN_0809c9c0");
int nv_set_display_mode(void *self) __asm__("FUN_0809cb60");

int nedl_cmd_set_video_mode(void *self, struct nedl_msg *m) __asm__("FUN_0809c0e0");
int aa_vmode_w(int w, int h);
int aa_vip_stale(int w);
int nedl_cmd_nop_c260(void *self, struct nedl_msg *m) __asm__("FUN_0809c260");
int nedl_cmd_nop_c280(void *self, struct nedl_msg *m) __asm__("FUN_0809c280");
int nedl_cmd_nop_c2a0(void *self, struct nedl_msg *m) __asm__("FUN_0809c2a0");
int nedl_cmd_nop_c2c0(void *self, struct nedl_msg *m) __asm__("FUN_0809c2c0");
int nedl_cmd_set_4f0(void *self, struct nedl_msg *m) __asm__("FUN_0809c2e0");
int nedl_cmd_nop_c300(void *self, struct nedl_msg *m) __asm__("FUN_0809c300");
int nedl_cmd_set_30c(void *self, struct nedl_msg *m) __asm__("FUN_0809c320");

#define F(s, o) (*(int *)((char *)(s) + (o)))

#define MD ((struct vmode *)((char *)self + 0x498))

int nedl_cmd_set_video_mode(void *self, struct nedl_msg *m)
{
    struct vstate *s;
    struct vstate *cur;
    int changed;
    struct vmode *md = MD;
    *md = *(struct vmode *)&m->arg[1];
    md->w = aa_vmode_w(md->w, md->h);
    changed = 0;
    s = *(struct vstate **)((char *)self + 0x494);
    if (s->state) {
        if (!(md->rate < 24.9f || md->rate > 25.1f) || md->h > 480)
            changed = 1;
        if (s->w != md->w || s->h != md->h || changed != s->pal)
            changed = 1;
        else
            changed = 0;
    }
    cur = (struct vstate *)((char *)self + 0x444);
    md = MD;
    if (cur->state == 1) {
        cur->rate = md->rate;
        cur->h = md->h;
        cur->w = md->w;
        if (!(cur->rate < 24.9f || cur->rate > 25.1f) || md->h > 480)
            cur->pal = 1;
        else
            cur->pal = 0;
    }
    if (s == cur && cur->state == 1 && !cur->pal && aa_vip_stale(cur->w))
        changed = 1;
    if (changed)
        nv_vip_reconfigure(self);
    ((struct rect *)((char *)self + 0x2e8))->x = 0;
    ((struct rect *)((char *)self + 0x2e8))->y = 0;
    ((struct rect *)((char *)self + 0x2e8))->w = F(self, 0x498);
    ((struct rect *)((char *)self + 0x2e8))->h = F(self, 0x49c);
    ((struct rect *)((char *)self + 0x2f8))->x = 0;
    ((struct rect *)((char *)self + 0x2f8))->y = 0;
    ((struct rect *)((char *)self + 0x2f8))->w = F(self, 0x2e0);
    ((struct rect *)((char *)self + 0x2f8))->h = F(self, 0x2e4);
    nedl_reset_a((char *)self + 0x394, 1);
    nv_set_display_mode(self);
    return 0;
}

int nedl_cmd_nop_c260(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_nop_c280(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_nop_c2a0(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_nop_c2c0(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_set_4f0(void *self, struct nedl_msg *m)
{
    F(self, 0x4f0) = 1;
    return 0;
}

int nedl_cmd_nop_c300(void *self, struct nedl_msg *m)
{
    return 0;
}

int nedl_cmd_set_30c(void *self, struct nedl_msg *m)
{
    F(self, 0x30c) = m->arg[1];
    nedl_reset_a((char *)self + 0x394, 1);
    return 0;
}
