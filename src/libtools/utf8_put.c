int utf8_put(unsigned int c, char **p, int *avail) __asm__("FUN_0001f810");

int utf8_put(unsigned int c, char **p, int *avail)
{
    register int shift __asm__("r3") = 0;
    unsigned int lead = 0;
    register int rc __asm__("r8") = 0;
    register unsigned int mask __asm__("r9") = 0xff;
    int start;

    if (c > 0x7f) {
        if (c <= 0x7ff) { lead = 0xc0; shift = 6; }
        else if (c <= 0xffff) { lead = 0xe0; shift = 12; }
        else if (c <= 0x1fffff) { lead = 0xf0; shift = 18; }
        else rc = 0x594;
    }

    start = *avail;
    if (rc == 0) {
        for (; shift >= 0; shift -= 6) {
            int n = *avail - 1;
            *avail = n;
            if (n == -1) { rc = 0x581; *p = *p - start; break; }
            __asm__ volatile("");
            if (p != 0) {
                char *q = *p;
                unsigned int t = c >> shift;
                mask &= t;
                lead |= mask;
                *q = (char)lead;
                *p = q + 1;
            }
            lead = 0x80; mask = 0x3f;
        }
    }
    return rc;
}
