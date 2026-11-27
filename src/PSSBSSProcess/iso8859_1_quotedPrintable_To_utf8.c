/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Iso8859_1_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_081056f0");
int Iso8859_15_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_0810584c");
int Utf8_QuotedPrintableToUtf8(const char *src, int len, char *dst, unsigned int *dstLen) __asm__("FUN_081055bc");

int iso8859_1_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Iso8859_1_QuotedPrintableToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int iso8859_1_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Iso8859_1_QuotedPrintableToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}

int iso8859_15_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Iso8859_15_QuotedPrintableToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int iso8859_15_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Iso8859_15_QuotedPrintableToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}

int utf8_quotedPrintable_To_utf8(const char *src, int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Utf8_QuotedPrintableToUtf8(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int utf8_quotedPrintable_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Utf8_QuotedPrintableToUtf8(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
