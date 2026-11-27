#include <stdio.h>
#include <string.h>
#include "pcidma_priv.h"

#define PUTBYTE(b, c, l)    \
    do {                    \
        *(b)++ = (c);       \
        if (--(l) == 0)     \
            goto out;       \
    } while (0)

#define PUTSTR(b, p, l)               \
    do {                              \
        int c;                        \
        while ((c = *(p)++) != 0) {   \
            *(b)++ = c;               \
            if (--(l) == 0)           \
                goto out;             \
        }                             \
    } while (0)

char *_pcidma_format_bitfield(uint32_t val, const char *p, char *bf, int buflen)
{
    char *bp, *q;
    unsigned left;
    const char *sbase;
    char snbuf[12];
    int base, bit, ch, len, sep;
    uint32_t field;

    if (bf == NULL || p == NULL)
        return NULL;
    bp = bf;
    memset(bf, 0, buflen);
    left = buflen - 1;
    if ((unsigned)buflen < sizeof(snbuf))
        return bf;

    ch = *p++;
    base = ch != '\177' ? ch : *p++;
    sbase = base == 8 ? "%o" : base == 10 ? "%d" : base == 16 ? "%x" : 0;
    if (sbase == 0)
        return bf;

    snprintf(snbuf, sizeof(snbuf), sbase, val);
    for (q = snbuf; *q; q++) {
        *bp++ = *q;
        left--;
    }

    if ((val == 0 && ch != '\177') || left < 3)
        return bf;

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
                if (((val >> bit) & 1) == 0)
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
        *bp = '>';

out:
    return bf;
}
