/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct sml_tentry {
    int f0;
    int f4;
    void *arg;
    int f12;
};

struct sml_cfg {
    char pad0[8];
    unsigned char *info;
    char pad12[4];
    void (*fail)(struct sml_cfg *c, void *x);
};

struct smlt;

struct sml_sub {
    char pad0[69];
    unsigned char idx;
    unsigned char flags;
};

struct sml {
    char pad0[28];
    struct sml_sub sub;
    char pad[0x40c - 28 - sizeof(struct sml_sub)];
    struct smlt *transports[8];
    struct sml_cfg *cfg;
};

struct smlt_h {
    char pad0[32];
    struct sml_sub *sub;
};

struct smlt_req {
    int state;
    int f4;
    struct smlt_h *t;
    void *cb;
    void *ctx;
};

int smlt_Open(struct smlt *t, void *cb, void *ctx, void *arg) __asm__("FUN_080b3c84");
void sml_TransportEvent(void *p, void *ev) __asm__("FUN_080b3794");

void sml_NextTransport(struct smlt_req *r) __asm__("FUN_080b3a04");

void sml_NextTransport(struct smlt_req *r)
{
    struct sml_sub *sub = r->t->sub;
    struct sml *s = (struct sml *)((char *)sub - 28);
    int ret;
    struct sml_cfg *cfg;

    if (r->state == 1 && r->f4 != 0 && !(sub->flags & 1)
        && sub->idx + 1 < s->cfg->info[1]) {
        cfg = s->cfg;
        sub->idx++;
        ret = smlt_Open(s->transports[sub->idx], r->cb, r->ctx,
                        ((struct sml_tentry *)cfg->info)[sub->idx].arg);
        if (ret == 2 || ret == 0)
            return;
    }
    if (s->cfg->fail != 0)
        s->cfg->fail(s->cfg, r);
    else
        sml_TransportEvent(s, r);
}
