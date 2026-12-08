/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct NvMpegPsStreamParser {
    char x0[0x11c];
    char *pkt;
    int code;
    unsigned short len;

    int Payload(unsigned char id, char *p, unsigned n, unsigned a, unsigned b) __asm__("FUN_08125d00");
    int PayloadPkt(unsigned char id, unsigned a, unsigned b) __asm__("FUN_08125cc0");
};

int NvMpegPsStreamParser::PayloadPkt(unsigned char id, unsigned a, unsigned b)
{
    return Payload(id, pkt, len, a, b);
}
