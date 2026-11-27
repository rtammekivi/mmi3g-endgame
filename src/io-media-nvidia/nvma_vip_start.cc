/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_vip_ent {
    unsigned int x0;
    unsigned int x4;
    char pad8[14 - 8];
    unsigned short state;
};

struct nvma_vip {
    char pad0[56];
    unsigned char active;
    unsigned char rd;
    unsigned char wr;
    char pad3b[74 - 59];
    unsigned char nbuf;
    void *bufs;
    nvma_vip_ent *status;
    nvma_vip_ent *ents;
};

struct nvma_vip_ops {
    void *pad0[8];
    int (*enable)(nvma_vip *v, int on);
};
extern nvma_vip_ops nvma_vip_ops_obj __asm__("d_082c5474");

int nvma_vip_start(nvma_vip *v) __asm__("FUN_08156740");
int nvma_vip_start(nvma_vip *v)
{
    v->rd = 0;
    v->wr = 0;
    v->status->state = 0;
    for (int i = 0; i < v->nbuf * 2; i++)
        v->ents[i].state = 0x8000;
    if (!nvma_vip_ops_obj.enable(v, 1))
        return 0;
    v->active = 1;
    return 1;
}
