int UniConv_PseudoToUTF8(const unsigned int *in, unsigned int n, unsigned char *out, unsigned int cap)
{
    unsigned int i;

    if (in == 0 || out == 0)
        return 0x501;
    for (i = 0; i < n; i++) {
        if (*in & 0xffffff00) {
            if (*in & 0xffff0000) {
                if (*in & 0xff000000) {
                    if (cap <= 3)
                        return 0x581;
                    *out++ = *in >> 24;
                    cap -= 4;
                } else {
                    if (cap <= 2)
                        return 0x581;
                    cap -= 3;
                }
                *out++ = *in >> 16;
            } else {
                if (cap <= 1)
                    return 0x581;
                cap -= 2;
            }
            *out++ = *in >> 8;
        } else {
            if (cap == 0)
                return 0x581;
            cap -= 1;
        }
        *out++ = *in++;
    }
    if (cap == 0)
        return 0x581;
    *out = 0;
    return 0;
}
