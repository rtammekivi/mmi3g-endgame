#include "navlibs.h"

namespace Sensors {

void ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b)
{
    if (data != 0) {
        for (int i = 0; i < len; i++) {
            *a += data[i];
            *b += *a;
        }
    }
}

bool ubxFrameOk(const UbxFrame *f)
{
    unsigned char lo, hi;
    unsigned char a, b;

    if (f->len > 256)
        return false;
    lo = f->len;
    hi = f->len >> 8;
    a = 0;
    b = 0;
    ubxChecksum(&f->cls, 1, &a, &b);
    ubxChecksum(&f->id, 1, &a, &b);
    ubxChecksum(&lo, 1, &a, &b);
    ubxChecksum(&hi, 1, &a, &b);
    ubxChecksum(f->payload, f->len, &a, &b);
    return a == f->ckA && b == f->ckB;
}

short ubxPack(char *buf, int size, unsigned char cls, unsigned char id, const unsigned char *data, short len)
{
    unsigned char a, b;

    if (len + 8 > size || buf == 0)
        return 0;
    buf[0] = 0xb5;
    buf[1] = 0x62;
    buf[2] = cls;
    buf[3] = id;
    buf[4] = len;
    buf[5] = len >> 8;
    int i = 6;
    while (len > 0 && data != 0) {
        buf[i++] = *data++;
        len--;
    }
    a = 0;
    b = 0;
    ubxChecksum((unsigned char *)buf + 2, i - 2, &a, &b);
    buf[i++] = a;
    buf[i++] = b;
    return i;
}

static inline short ubxPackPollImpl(char *buf, int size, unsigned char cls, unsigned char id, const unsigned char *data, short len)
{
    unsigned char a, b;

    if (len + 8 > size || buf == 0)
        return 0;
    buf[0] = 0xb5;
    buf[1] = 0x62;
    register char *p2 __asm__("r5") = buf + 2;
    *p2 = cls;
    buf[3] = id;
    buf[4] = len;
    buf[5] = len >> 8;
    int i = 6;
    while (len > 0 && data != 0) {
        buf[i++] = *data++;
        len--;
    }
    a = 0;
    b = 0;
    ubxChecksum((unsigned char *)p2, i - 2, &a, &b);
    buf[i++] = a;
    buf[i++] = b;
    return i;
}

short ubxPackPoll(char *buf, int size, unsigned char cls, unsigned char id)
{
    return ubxPackPollImpl(buf, size, cls, id, 0, 0);
}

}
