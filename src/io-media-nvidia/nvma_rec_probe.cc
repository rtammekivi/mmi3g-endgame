/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
int nvma_rec_probe(unsigned int cls, unsigned int *out) __asm__("FUN_0815d000");
int nvma_rec_probe(unsigned int cls, unsigned int *out)
{
    if (cls - 0xc001 > 1)
        return 0;
    *out |= 3;
    return 1;
}
