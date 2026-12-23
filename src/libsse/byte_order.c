int byte_order(void)
{
    union {
        unsigned word;
        struct {
            unsigned char b0, b1, b2, b3;
        } bytes;
    } probe;

    probe.bytes.b0 = 1;
    probe.bytes.b1 = 2;
    probe.bytes.b2 = 4;
    probe.bytes.b3 = 8;
    if (probe.word == 0x08040201)
        return 0;
    if (probe.word == 0x01020408)
        return 1;
    return 2;
}
