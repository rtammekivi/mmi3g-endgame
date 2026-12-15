/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
unsigned int GcfGdm_Hash(const unsigned char *s) __asm__("FUN_0804dc84");

unsigned int GcfGdm_Hash(const unsigned char *s)
{
    unsigned int h = 0;

    if (s != 0 && *s != 0) {
        for (; *s != 0; s++)
            h = h * 131 + *s;
    }
    return h;
}
