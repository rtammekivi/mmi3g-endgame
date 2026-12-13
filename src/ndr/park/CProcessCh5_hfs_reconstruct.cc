int CProcessCh5_hfs::reconstruct(const CValue &v)
{
    int off = 0;
    const unsigned char *p = (const unsigned char *)((CValue &)v).payload();
    unsigned char tag = p[0];
    unsigned short len = (p[3] << 8) + p[2];
    if (tag == 0) {
        unsigned char count = p[1];
        const unsigned char *q = p + 4;
        short i = tag;
        __asm__("" : "+r"(i));
        for (; i < count; i++) {
            if (off >= len)
                break;
            const unsigned char *h = q;
            unsigned short l = (q[3] << 8) + q[2];
            unsigned char t = *h++;
            unsigned char s = *h;
            interpretBuffer(t, q + 4, l, s);
            q += l + 6;
            off += l + 6;
        }
    } else {
        interpretBuffer(tag, p + 4, len, p[1]);
    }
    return 1;
}

