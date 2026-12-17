#include "../navlibs-util/bitstream.h"

int bitRead(BitStream *s, unsigned *out, int n)
{
    if (!s)
        return -1;
    if (!out || n <= 0 || n > 32 || !s->ok) {
        s->ok = 0;
        return -1;
    }
    int have = s->nbits;
    unsigned v = 0;
    int shift = 0;
    for (;;) {
        if (have >= n)
            break;
        if (have > 0) {
            n -= have;
            v |= s->acc << shift;
            shift += have;
            have = 0;
            s->nbits = 0;
            s->acc = 0;
        }
        unsigned c = *s->p;
        if (c < 37) {
            s->ok = 0;
            return -1;
        }
        c -= 37;
        if (c > 127) {
            s->ok = 0;
            return -1;
        }
        s->p++;
        s->nbits = have + 7;
        s->acc |= c << have;
        have = s->nbits;
    }
    *out = v | (s->acc & ((1u << n) - 1)) << shift;
    s->nbits = have - n;
    s->acc >>= n;
    return 0;
}
