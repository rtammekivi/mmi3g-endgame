/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x79c];
    char info[4];
};

int FUN_081a5e30(void *p, char **line, int *status) __asm__("FUN_081a5e30");

void Iphone_UrcInfo(struct Iphone *h, char **line, int *status) __asm__("FUN_0819b764");

void Iphone_UrcInfo(struct Iphone *h, char **line, int *status)
{
    FUN_081a5e30(h->info, line, status);
}
