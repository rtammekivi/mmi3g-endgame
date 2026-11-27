/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int ShiftJIS_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_08105cdc");

int shiftJIS_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = ShiftJIS_ToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int shiftJIS_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = ShiftJIS_ToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
