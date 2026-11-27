/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct obex_l2 {
    unsigned char flags;
    char pad1[0xb1];
    unsigned char fb2;
};

int obex_l2Credit(void *l, unsigned char n) __asm__("FUN_081f4234");

void obex_trClearBusy(unsigned char *p) __asm__("FUN_081e6edc");

void obex_trClearBusy(unsigned char *p)
{
    struct obex_l2 *l = (struct obex_l2 *)(p - 4);

    l->flags &= ~1;
    obex_l2Credit(p, l->fb2);
    l->fb2 = 0;
}
