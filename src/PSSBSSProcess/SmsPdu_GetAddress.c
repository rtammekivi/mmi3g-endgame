/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xb0];
    int type;
    unsigned int addrIdx;
    unsigned int idx[13];
};

struct SmsAddress {
    unsigned char len;
    unsigned char toa;
    unsigned char digits[10];
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");

int SmsPdu_GetAddress(struct SmsPdu *pdu, struct SmsAddress *addr) __asm__("FUN_0815a0b4");
int SmsPdu_GetDcs(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a134");

int SmsPdu_GetAddress(struct SmsPdu *pdu, struct SmsAddress *addr)
{
    int ret = 0;
    unsigned int idx;
    unsigned char *p;

    if (pdu == 0)
        return -1;
    if (addr == 0)
        ret = -1;
    else {
        StarRec_PAL_memset(addr, 0, sizeof *addr);
        idx = pdu->addrIdx;
        if (idx != 0) {
            p = &pdu->buf[idx];
            addr->len = *p++;
            if (addr->len > 20)
                addr->len = 20;
            addr->toa = *p;
            StarRec_PAL_memcpy(addr->digits, &pdu->buf[idx + 2], (addr->len + 1) / 2);
        }
    }
    return ret;
}

int SmsPdu_GetDcs(struct SmsPdu *pdu, int *value)
{
    int ret = 0;

    if (pdu == 0)
        return -1;
    if (value == 0)
        ret = -1;
    else {
        if (pdu->idx[1] != 0)
            *value = pdu->buf[pdu->idx[1]];
        else
            *value = -1;
    }
    return ret;
}
