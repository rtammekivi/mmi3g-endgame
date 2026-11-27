/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsUserData {
    int len;
    int udhi;
    int dcs;
    unsigned char data[0xa0];
    int udl;
};

void *StarRec_PAL_memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08048e38");
int gsm0_To_utf8(const unsigned char *src, int srcLen, char *dst, unsigned int dstLen) __asm__("FUN_08046e9c");
int CSet_UCS2_To_UTF8(const unsigned char *src, int srcLen, char *dst, unsigned int dstLen) __asm__("FUN_0804791c");
int SmsPdu_DcsAlphabet(int dcs, int *alphabet) __asm__("FUN_0815a16e");
int SmsPdu_Unpack7bit(const unsigned char *src, unsigned int srcLen, unsigned int skip, unsigned char *dst,
                      unsigned int dstLen) __asm__("FUN_0815a468");

int SmsPdu_UserDataToUtf8(struct SmsUserData *ud, char *out, unsigned int outLen) __asm__("FUN_0815a7c0");

int SmsPdu_UserDataToUtf8(struct SmsUserData *ud, char *out, unsigned int outLen)
{
    unsigned char buf[0xb8];
    int alphabet;
    unsigned int offset = 0;
    int ret;
    unsigned int skip = 0;
    unsigned char dcs;

    alphabet = 3;
    ret = 0;
    dcs = ud->dcs;
    *out = ret;
    SmsPdu_DcsAlphabet(dcs, &alphabet);
    switch (alphabet) {
    case 1:
        if (ud->udhi != 0)
            skip = ((unsigned char)(ud->data[0] + 1) * 8 + 6) / 7;
        SmsPdu_Unpack7bit(ud->data, ud->len, skip, buf, outLen);
        if (gsm0_To_utf8(buf, ud->udl - skip, out, outLen) != 0) {
            *out = ret;
            ret = -2;
        }
        break;
    case 2:
        if (ud->udhi != 0)
            offset = (unsigned char)(ud->data[0] + 1);
        skip = ud->udl - offset;
        if (skip > 0xb6)
            skip = 0xb6;
        StarRec_PAL_memcpy(buf, ud->data + offset, skip);
        if (CSet_UCS2_To_UTF8(buf, ud->udl - offset, out, outLen) != 0) {
            *out = ret;
            ret = -2;
        }
        break;
    }
    return ret;
}
