/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_DecodeBcd(unsigned char octet) __asm__("FUN_0815a24c");

int SmsPdu_DecodeBcd(unsigned char octet)
{
    int ret = 0;
    unsigned int lo = octet & 0x0f;
    unsigned int hi = octet >> 4;

    if (lo <= 9 || hi <= 9)
        ret = lo * 10 + hi;
    return ret;
}
