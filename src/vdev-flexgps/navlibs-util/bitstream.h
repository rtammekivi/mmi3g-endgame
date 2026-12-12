#ifndef NAVLIBS_UTIL_BITSTREAM_H
#define NAVLIBS_UTIL_BITSTREAM_H

struct BitStream {
    const unsigned char *p;
    int ok;
    unsigned acc;
    int nbits;
};

void bitInit(BitStream *s, const unsigned char *p);
int bitOk(BitStream *s);
int bitRead(BitStream *s, unsigned *out, int n) __asm__("FUN_0805a920");

#endif
