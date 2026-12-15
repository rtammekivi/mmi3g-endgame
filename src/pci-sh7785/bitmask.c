#include <stdio.h>
#include <string.h>

#define KPRINTF_BUFSIZE 12

char *bitmask_snprintf(unsigned long val, const char *p, char *buf, size_t buflen)
{
    char *bp, *q;
    size_t left;
    const char *sbase;
    char snbuf[KPRINTF_BUFSIZE];
    int base, bit, ch, len, sep;
    unsigned long field;

    if (buf == NULL || p == NULL)
        return NULL;

    bp = buf;
    memset(buf, 0, buflen);

    left = buflen - 1;

    if (buflen < KPRINTF_BUFSIZE)
        return buf;

    ch = *p++;
    base = ch != '\177' ? ch : *p++;
    sbase = base == 8 ? "%o" : base == 10 ? "%d" : base == 16 ? "%x" : 0;
    if (sbase == 0)
        return buf;

    snprintf(snbuf, sizeof(snbuf), sbase, val);
    for (q = snbuf; *q; q++) {
        *bp++ = *q;
        left--;
    }

    if ((val == 0 && ch != '\177') || left < 3)
        return buf;

#define PUTBYTE(b, c, l) do {   \
    *(b)++ = (c);               \
    if (--(l) == 0)             \
        goto out;               \
} while (0)
#define PUTSTR(b, p, l) do {        \
    int c;                          \
    while ((c = *(p)++) != 0) {     \
        *(b)++ = c;                 \
        if (--(l) == 0)             \
            goto out;               \
    }                               \
} while (0)

    sep = '<';
    if (ch != '\177') {
        for (; (bit = *p++) != 0;) {
            if (val & (1 << (bit - 1))) {
                PUTBYTE(bp, sep, left);
                for (; (ch = *p) > ' '; ++p)
                    PUTBYTE(bp, ch, left);
                sep = ',';
            } else
                for (; *p > ' '; ++p)
                    continue;
        }
    } else {
        field = val;
        while ((ch = *p++) != '\0') {
            bit = *p++;
            switch (ch) {
            case 'b':
                if (((unsigned)(val >> bit) & 1) == 0)
                    goto skip;
                PUTBYTE(bp, sep, left);
                PUTSTR(bp, p, left);
                sep = ',';
                break;
            case 'f':
            case 'F':
                len = *p++;
                field = (val >> bit) & ((1ULL << len) - 1);
                if (ch == 'F')
                    break;
                PUTBYTE(bp, sep, left);
                sep = ',';
                PUTSTR(bp, p, left);
                PUTBYTE(bp, '=', left);
                sprintf(snbuf, sbase, field);
                q = snbuf;
                PUTSTR(bp, q, left);
                break;
            case '=':
            case ':':
                if ((int)field != bit)
                    goto skip;
                if (ch == '=')
                    PUTBYTE(bp, '=', left);
                PUTSTR(bp, p, left);
                break;
            default:
            skip:
                while (*p++ != '\0')
                    continue;
                break;
            }
        }
    }
    if (sep != '<')
        PUTBYTE(bp, '>', left);

out:
    return buf;
}
