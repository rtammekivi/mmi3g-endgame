/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xe4];
    int udl;
};

int SmsPdu_GetUdl(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a334");

int SmsPdu_GetUdl(struct SmsPdu *pdu, int *value)
{
    int ret = 0;

    if (pdu == 0)
        return -1;
    if (value == 0) {
        ret = -1;
    } else {
        if (pdu->udl != 0)
            *value = pdu->buf[pdu->udl];
        else
            *value = -1;
    }
    return ret;
}
