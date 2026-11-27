/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsPdu {
    unsigned int len;
    unsigned char buf[0xe4];
    int udl;
};

struct SmsUserData {
    int len;
    int udhi;
    int dcs;
    unsigned char data[0xa0];
    int udl;
};

void *StarRec_PAL_memset(void *d, int c, unsigned int n) __asm__("FUN_08047174");
void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int SmsPdu_GetFirstOctet(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a212");
int SmsPdu_GetDcs(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a134");
int SmsPdu_GetUdl(struct SmsPdu *pdu, int *value) __asm__("FUN_0815a334");

int SmsPdu_GetUserData(struct SmsPdu *pdu, struct SmsUserData *ud) __asm__("FUN_0815a370");

int SmsPdu_GetUserData(struct SmsPdu *pdu, struct SmsUserData *ud)
{
    int ret = 0;
    int firstOctet;
    unsigned char *src;

    if (pdu == 0)
        return -1;
    if (ud == 0) {
        ret = -1;
    } else {
        StarRec_PAL_memset(ud, 0, sizeof(*ud));
        SmsPdu_GetFirstOctet(pdu, &firstOctet);
        if (firstOctet > 0)
            ud->udhi = ((unsigned int)firstOctet >> 6) & 1;
        SmsPdu_GetDcs(pdu, &ud->dcs);
        SmsPdu_GetUdl(pdu, &ud->udl);
        if (ud->udl > 0) {
            src = &pdu->buf[pdu->udl + 1];
            if ((ud->dcs & 0xec) == 0 || (ud->dcs & 0xe0) == 0xc0 || (ud->dcs & 0xf4) == 0xf0)
                ud->len = (ud->udl * 7 + 7) / 8;
            else
                ud->len = ud->udl;
            if (ud->len + pdu->udl + 1 > pdu->len)
                ud->len = pdu->len - pdu->udl - 1;
            StarRec_PAL_memcpy(ud->data, src, ud->len);
        }
    }
    return ret;
}
