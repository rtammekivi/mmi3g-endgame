/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct BssGap {
    char pad00[0x40];
    int hciUp;
};

extern struct BssGap bssgap __asm__("d_083b7f54");

int EvntHciFatalError(void) __asm__("FUN_081b391c");

void BssGap_HciFatalError(void) __asm__("FUN_081b39c4");

void BssGap_HciFatalError(void)
{
    EvntHciFatalError();
    bssgap.hciUp = 0;
}
