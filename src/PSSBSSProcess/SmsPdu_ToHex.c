/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xb0];
};

char SmsPdu_HexChar(unsigned int v) __asm__("FUN_0815a028");
int SmsPdu_ToHex(struct SmsPdu *pdu, char *out, unsigned int size) __asm__("FUN_0815a048");

char SmsPdu_HexChar(unsigned int v)
{
    v &= 15;
    if (v <= 9)
        return v + '0';
    return v + 'A' - 10;
}

int SmsPdu_ToHex(struct SmsPdu *pdu, char *out, unsigned int size)
{
    unsigned char *p = pdu->buf;
    int ret = 0;
    unsigned int n = pdu->len;

    if (size <= n * 2) {
        n = (size - 1) / 2;
        ret = -2;
    }
    while (n-- != 0) {
        *out++ = SmsPdu_HexChar(*p >> 4);
        *out++ = SmsPdu_HexChar(*p++);
    }
    *out = 0;
    return ret;
}
