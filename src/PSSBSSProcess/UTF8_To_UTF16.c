/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Utf8_ToUtf16(const char *src, char *dst, unsigned int *dstLen) __asm__("FUN_08106758");
int Utf16_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_08106834");

int UTF8_To_UTF16(const char *src, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Utf8_ToUtf16(src, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int UTF8_To_UTF16_size(const char *src, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Utf8_ToUtf16(src, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}

int UTF16_To_UTF8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Utf16_ToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int UTF16_To_UTF8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Utf16_ToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
