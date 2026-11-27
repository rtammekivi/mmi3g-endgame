/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int fo_ready_probe(void *p) __asm__("FUN_08197380");

struct fo_robj {
    char pad[0x23c];
    char probe[0x1188 - 0x23c];
    int state;
};

int fo_ready(fo_robj *p) __asm__("FUN_0818b660");
int fo_ready(fo_robj *p)
{
    if (p->state == 0 && !fo_ready_probe(p->probe))
        return (int)0x8000000b;
    return 0;
}
