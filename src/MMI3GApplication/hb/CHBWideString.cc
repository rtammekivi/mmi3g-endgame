/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcmp=0x0804b44c */
extern "C" int memcmp(const void *a, const void *b, unsigned size);
int hbWideLength(const unsigned short *text) __asm__("FUN_08084e56");
int hbSameBytes(const void *a, const void *b, int size) __asm__("FUN_08089570");

int hbWideLength(const unsigned short *text)
{
    int length = 0;
    if (text) {
        const unsigned short *end = text;
        while (*end)
            end++;
        length = end - text;
    }
    return length;
}

int hbSameBytes(const void *a, const void *b, int size)
{
    int same = a == b;
    if (!same) {
        int valid = a && b;
        if (valid) {
            if (size >= 0) {
                if (size > 0)
                    same = memcmp(a, b, size) == 0;
                else
                    same = 1;
            }
        }
    }
    return same;
}
