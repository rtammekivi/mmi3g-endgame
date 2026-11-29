/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct smlp_req {
    int f0;
    void *ctx;
};

struct smlp {
    char pad[28];
    void (*fn)(struct smlp_req *r, void *arg);
    void *arg;
    void *ctx;
};

void smlp_Forward(struct smlp *p, struct smlp_req *r) __asm__("FUN_080b1f8c");

void smlp_Forward(struct smlp *p, struct smlp_req *r)
{
    r->ctx = p->ctx;
    p->fn(r, p->arg);
}
