/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nv_guard {
    char c[8];
} __attribute__((aligned(4)));

struct nv_ent {
    char pad[24];
    int val;
};

struct nv_tab {
    nv_ent ent[33];
    char lock[16];
};

void nv_guard_init(nv_guard *g, void *lock) __asm__("FUN_08165640");
void nv_guard_fini(nv_guard *g) __asm__("FUN_08165740");

int nv_tab_set(nv_tab *t, int i, int v) __asm__("FUN_080c1860");
int nv_tab_set(nv_tab *t, int i, int v)
{
    nv_guard g;
    nv_guard_init(&g, t->lock);
    t->ent[i].val = v;
    nv_guard_fini(&g);
    return 0;
}
