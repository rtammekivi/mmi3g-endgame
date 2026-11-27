/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n) __asm__("FUN_08167534");

int GPhoneFlags_TestBit(const unsigned char *f, unsigned int n)
{
    int ret = 0;
    unsigned int idx;
    unsigned int bit;

    if (n <= 28) {
        idx = n >> 3;
        bit = n & 7;
        ret = (f[idx] >> bit) & 1;
    }
    return ret;
}
