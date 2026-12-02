/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int CSet_UTF8_Decode(const char **p, unsigned int *cp) __asm__("FUN_08106dd8");
int bt_utf8ToUtf16(const char *s, unsigned char *out, unsigned int *len) __asm__("FUN_0821281c");

int bt_utf8ToUtf16(const char *s, unsigned char *out, unsigned int *len)
{
    unsigned int i = 0;
    unsigned int cp;
    unsigned int pl;
    unsigned int h;
    unsigned int l;
    unsigned short hi;
    unsigned short lo;

    if (out == 0)
        *len = 0;
    while (*s != 0) {
        if (CSet_UTF8_Decode(&s, &cp) != 0)
            return 1;
        pl = cp & 0x1f0000;
        lo = cp;
        if (pl != 0) {
            h = (((int)(pl >> 16) - 1) & 0xf) * 64 + ((cp >> 10) & 0x3f);
            l = cp & 0x3ff;
            hi = h + 0xd800;
            lo = l + 0xdc00;
            if (out == 0)
                *len += 2;
            else {
                if (i >= *len)
                    return 4;
                out[i++] = hi >> 8;
                if (i >= *len)
                    return 4;
                out[i++] = hi;
            }
        }
        if (out == 0)
            *len += 2;
        else {
            if (i >= *len)
                return 4;
            out[i++] = lo >> 8;
            if (i < *len)
                out[i++] = lo;
            else
                return 4;
        }
    }
    return 0;
}
