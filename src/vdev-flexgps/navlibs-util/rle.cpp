char *rleDecode(const char *src, char *dst, int size, int *len)
{
    int n = 0;
    int i = 0;
    if (!src || !dst)
        return 0;
    while (src[i]) {
        if (src[i] == '\xa8') {
            i++;
            char ch = src[i++];
            int cnt = 3;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if (src[i] == '\xa9') {
            i++;
            char ch = src[i++];
            int cnt = (unsigned char)src[i++] - 0x21;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = ch;
                n++;
            }
        } else if ((unsigned char)src[i] > 0xa9) {
            int cnt = (unsigned char)src[i++] - 0xa8;
            while (cnt-- > 0) {
                if (n < size)
                    dst[n] = '%';
                n++;
            }
        } else {
            if (n < size)
                dst[n] = src[i];
            n++;
            i++;
        }
    }
    if (len)
        *len = n;
    if (n < size) {
        dst[n] = 0;
        return dst;
    }
    return 0;
}

char *rleDecode(const char *src, char *dst, int size)
{
    return rleDecode(src, dst, size, 0);
}
