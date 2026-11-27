/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct MotHfp15 {
    char pad0[0x98];
    int f98;
};

void MotHfp15_CscsDone(struct MotHfp15 *d, unsigned int status) __asm__("FUN_081933a4");

void MotHfp15_CscsDone(struct MotHfp15 *d, unsigned int status)
{
    if (status != 0)
        d->f98 = 0;
}
