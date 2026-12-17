#include "bitstream.h"

void bitInit(BitStream *s, const unsigned char *p)
{
    if (s) {
        s->p = p;
        s->nbits = 0;
        s->acc = 0;
        s->ok = 1;
    }
}

int bitOk(BitStream *s)
{
    if (!s)
        return 0;
    return s->ok;
}

int bitRead(BitStream *s, unsigned long *out, int n)
{
    if (!s)
        return -1;
    if (!out || n <= 0 || n > 32 || !s->ok) {
        s->ok = 0;
        return -1;
    }
    unsigned v = 0;
    int shift = 0;
    for (;;) {
        if (s->nbits >= n) {
            v |= (s->acc & ((1u << n) - 1)) << shift;
            s->nbits -= n;
            s->acc >>= n;
            *out = v;
            return 0;
        }
        if (s->nbits > 0) {
            n -= s->nbits;
            v |= s->acc << shift;
            shift += s->nbits;
            s->nbits = 0;
            s->acc = 0;
        }
        unsigned c = *s->p;
        if (c >= 37) {
            c -= 37;
            if (c > 127) {
                s->ok = 0;
                return -1;
            }
            s->acc |= c << s->nbits;
            s->nbits += 7;
            s->p++;
        } else {
            s->ok = 0;
            return -1;
        }
    }
}
