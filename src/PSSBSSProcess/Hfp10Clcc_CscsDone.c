/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct Hfp10Clcc {
    char pad0[0x98];
    int charset;
};

void Hfp10Clcc_CscsDone(struct Hfp10Clcc *h, unsigned int status) __asm__("FUN_08196a64");

void Hfp10Clcc_CscsDone(struct Hfp10Clcc *h, unsigned int status)
{
    if (status != 0)
        h->charset = 0;
}
