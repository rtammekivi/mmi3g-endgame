/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gh_Ent {
    unsigned off;
    unsigned x;
};

struct gh_Idx {
    char pad[12];
    unsigned base;
    unsigned end;
    char pad2[68];
    gh_Ent e[100];
};

int gh_entry_get(gh_Idx *p, unsigned n, unsigned *off, unsigned *len) __asm__("FUN_081fdfc0");
int gh_entry_get(gh_Idx *p, unsigned n, unsigned *off, unsigned *len)
{
    if (!off || !len)
        return 0x8000000a;
    *off = 0;
    *len = 0;
    if (n < 1 || n > 99)
        return 0x8000000a;
    unsigned o = p->e[n].off;
    unsigned next = 0;
    if (n < 99)
        next = p->e[n + 1].off;
    *off = o;
    if (next)
        *len = next - o;
    else
        *len = p->end - p->base - o;
    return 0;
}
