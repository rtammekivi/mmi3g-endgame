/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Base64_Encode(const unsigned char *src, unsigned int len, char *dst, unsigned int *dstLen) __asm__("FUN_08104fc4");
int Base64_Decode(const char *src, int len, unsigned char *dst, unsigned int *dstLen) __asm__("FUN_0810510c");

int utf8_To_base64(const unsigned char *src, unsigned int len, char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Base64_Encode(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int utf8_To_base64_size(const unsigned char *src, unsigned int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Base64_Encode(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}

int base64_To_utf8(const char *src, int len, unsigned char *dst, unsigned int dstSize)
{
    int rc;

    if (src == 0 || dst == 0)
        return 3;
    rc = Base64_Decode(src, len, dst, &dstSize);
    if (rc != 0) {
        *dst = 0;
        return rc;
    }
    return 0;
}

int base64_To_utf8_size(const char *src, int len, unsigned int *size)
{
    int rc;

    if (src == 0 || size == 0)
        return 3;
    rc = Base64_Decode(src, len, 0, size);
    if (rc != 0) {
        *size = 0;
        return rc;
    }
    return 0;
}
