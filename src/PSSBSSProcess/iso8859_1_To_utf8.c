/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Iso8859_1_ToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_08105328");
int Utf8_ToIso8859_1(const char *src, char *dst, unsigned int *dstLen, char repl) __asm__("FUN_081053f4");

int iso8859_1_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Iso8859_1_ToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int iso8859_1_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Iso8859_1_ToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}

int utf8_To_iso8859_1(const char *src, char *dst, unsigned int dstSize, char repl)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Utf8_ToIso8859_1(src, dst, &dstSize, repl);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int utf8_To_iso8859_1_size(const char *src, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Utf8_ToIso8859_1(src, 0, size, ' ');
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
