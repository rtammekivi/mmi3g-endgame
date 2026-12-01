/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int Collation_JapanUtf8ToUcs4(const char *src, unsigned int len, unsigned int *dst, unsigned int *count, unsigned int max)
    __asm__("FUN_080aaf8c");

int Collation_JapanUtf8ToUcs4(const char *src, unsigned int len, unsigned int *dst, unsigned int *count, unsigned int max)
{
    int ret = 1;
    unsigned int i;
    unsigned int uc;
    char c;

    if (src == 0)
        ret = 0;
    else if (dst == 0)
        ret = 0;
    else if (count == 0)
        ret = 0;
    else if (max == 0)
        ret = 0;
    else {
        i = 0;
        *count = 0;
        while ((len > i) & (ret == 1)) {
            c = src[i];
            uc = 0;
            if ((c & 0xfc) == 0xfc) {
                if (i + 6 > len)
                    ret = 0;
                else {
                    uc = (c & 1) << 30 | (src[i + 1] & 0x3f) << 24 | (src[i + 2] & 0x3f) << 18
                         | (src[i + 3] & 0x3f) << 12 | (src[i + 4] & 0x3f) << 6 | (src[i + 5] & 0x3f);
                    i += 6;
                }
            } else if ((c & 0xf8) == 0xf8) {
                if (i + 5 > len)
                    ret = 0;
                else {
                    uc = (c & 3) << 24 | (src[i + 1] & 0x3f) << 18 | (src[i + 2] & 0x3f) << 12
                         | (src[i + 3] & 0x3f) << 6 | (src[i + 4] & 0x3f);
                    i += 5;
                }
            } else if ((c & 0xf0) == 0xf0) {
                if (i + 4 > len)
                    ret = 0;
                else {
                    uc = (c & 7) << 18 | (src[i + 1] & 0x3f) << 12 | (src[i + 2] & 0x3f) << 6 | (src[i + 3] & 0x3f);
                    i += 4;
                }
            } else if ((c & 0xe0) == 0xe0) {
                if (i + 3 > len)
                    ret = 0;
                else {
                    uc = (c & 0xf) << 12 | (src[i + 1] & 0x3f) << 6 | (src[i + 2] & 0x3f);
                    i += 3;
                }
            } else if ((c & 0xc0) == 0xc0) {
                if (i + 2 > len)
                    ret = 0;
                else {
                    uc = (c & 0x1f) << 6 | (src[i + 1] & 0x3f);
                    i += 2;
                }
            } else if ((c & 0x7f) == c) {
                if (i + 1 > len)
                    ret = 0;
                else {
                    uc = src[i] & 0x7f;
                    i += 1;
                }
            } else
                ret = 0;
            if (ret == 1) {
                if (*count < max) {
                    dst[*count] = uc;
                    (*count)++;
                } else
                    ret = 0;
            }
        }
    }
    return ret;
}
