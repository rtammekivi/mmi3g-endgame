/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10 {
    char pad0[0xa0];
    int charset;
};

void Hfp10_CscsDone(struct Hfp10 *h, unsigned int status) __asm__("FUN_08171c68");

void Hfp10_CscsDone(struct Hfp10 *h, unsigned int status)
{
    if (status != 0)
        h->charset = 0;
}
