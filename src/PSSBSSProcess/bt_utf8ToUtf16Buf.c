/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int bt_utf8ToUtf16(const char *s, unsigned char *out, unsigned int *len) __asm__("FUN_0821281c");
int bt_utf16ToUtf8(const unsigned char *in, unsigned int inlen, char *out, unsigned int *len) __asm__("FUN_082128f8");
int bt_utf8ToUtf16Buf(const char *s, unsigned char *out, unsigned int len) __asm__("FUN_082129f8");
int bt_utf16ToUtf8Buf(const unsigned char *in, unsigned int inlen, char *out, unsigned int len) __asm__("FUN_08212a3c");

int bt_utf8ToUtf16Buf(const char *s, unsigned char *out, unsigned int len)
{
    int bad = (s == 0) | (out == 0);
    int r;

    if (bad)
        return 3;
    r = bt_utf8ToUtf16(s, out, &len);
    if (r != 0) {
        *out = 0;
        return r;
    }
    return 0;
}

int bt_utf16ToUtf8Buf(const unsigned char *in, unsigned int inlen, char *out, unsigned int len)
{
    int bad = (in == 0) | (out == 0);
    int r;

    if (bad)
        return 3;
    r = bt_utf16ToUtf8(in, inlen, out, &len);
    if (r != 0) {
        *out = 0;
        return r;
    }
    return 0;
}
