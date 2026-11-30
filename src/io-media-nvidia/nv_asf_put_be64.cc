/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */

struct NvAsfWriter {
    void put_be64(unsigned char *p, unsigned long long v) __asm__("FUN_08102440");
};

void NvAsfWriter:: put_be64(unsigned char *p, unsigned long long v)
{
    for (unsigned i = 0; i < 8; i++)
        *p++ = v >> ((7 - i) * 8);
}
