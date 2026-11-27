/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Iphone {
    char pad0[0x3d4];
    char ind[4];
};

int GPhoneInd_AtStart(void *ind) __asm__("FUN_08167850");

void Iphone_UrcCiev(struct Iphone *d) __asm__("FUN_0819afa0");

void Iphone_UrcCiev(struct Iphone *d)
{
    GPhoneInd_AtStart(d->ind);
}
