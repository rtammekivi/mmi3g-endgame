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
