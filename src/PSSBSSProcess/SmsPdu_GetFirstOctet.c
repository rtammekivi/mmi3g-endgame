/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xc8];
    int firstOctet;
};

int SmsPdu_GetFirstOctet(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a212");

int SmsPdu_GetFirstOctet(struct SmsPdu *pdu, int *value)
{
    int ret = 0;

    if (pdu == 0)
        return -1;
    if (value == 0) {
        ret = -1;
    } else {
        if (pdu->len != 0)
            *value = pdu->buf[pdu->firstOctet];
        else
            *value = -1;
    }
    return ret;
}
