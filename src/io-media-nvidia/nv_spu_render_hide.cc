/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gf_r {
    char pad0[0x34464];
    unsigned char used[9];
};

void gf_ent_hide(gf_r *r, int id) __asm__("FUN_081f1e00");
void gf_ent_hide(gf_r *r, int id)
{
    r->used[id] = 0;
}
