/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int GPhoneFlags_SetBit(unsigned char *f, unsigned int n, int v) __asm__("FUN_081674ac");

int GPhoneFlags_SetMask(unsigned char *f, unsigned int mask) __asm__("FUN_081674f0");

int GPhoneFlags_SetMask(unsigned char *f, unsigned int mask)
{
    unsigned int n;
    unsigned int bit = 1;

    for (n = 0; n <= 8; n++) {
        GPhoneFlags_SetBit(f, n, (mask & bit) != 0);
        bit <<= 1;
    }
    return 0;
}
