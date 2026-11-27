/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Utf8_ToShiftJIS(const char *src, char *dst, unsigned int *dstLen, char repl) __asm__("FUN_081061e8");

int utf8_To_shiftJIS(const char *src, char *dst, unsigned int dstSize, char repl)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Utf8_ToShiftJIS(src, dst, &dstSize, repl);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int utf8_To_shiftJIS_size(const char *src, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Utf8_ToShiftJIS(src, 0, size, ' ');
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
