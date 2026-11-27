/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v)
{
    int ret = 0;
    unsigned int idx;
    unsigned int bit;

    if (n > 28)
        ret = -1;
    else {
        idx = n >> 3;
        bit = n & 7;
        if (v != 0)
            f[idx] |= 1 << bit;
        else
            f[idx] &= ~(1 << bit);
    }
    return ret;
}
