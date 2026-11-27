/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int SmsPdu_EncodeBcd(unsigned char v, unsigned char *out) __asm__("FUN_08159808");

int SmsPdu_EncodeBcd(unsigned char v, unsigned char *out)
{
    int ret = 0;

    if (v > 99) {
        *out = 0;
        ret = -3;
    } else
        *out = (v % 10) << 4 | v / 10;
    return ret;
}
