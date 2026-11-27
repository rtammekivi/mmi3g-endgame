/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct SmsAddress {
    unsigned char len;
    unsigned char type;
    unsigned char digits[11];
};

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int SmsPdu_CharToSemiOctet(char c) __asm__("FUN_0815a6cc");

int SmsPdu_EncodeAddress(const char *number, unsigned char noType, struct SmsAddress *out) __asm__("FUN_0815a6ec");

int SmsPdu_EncodeAddress(const char *number, unsigned char noType, struct SmsAddress *out)
{
    int ret = 0;
    unsigned char i = 0;
    unsigned int octets;
    unsigned char lo, hi;

    if (number == 0) {
        ret = -1;
    } else if (out == 0) {
        ret = -1;
    } else {
        if (noType == 0) {
            if (*number == '+')
                out->type = 0x91;
            else
                out->type = 0x81;
        }
        i = 0;
        number += *number == '+';
        out->len = (StarRec_PAL_strlen(number) + 1) / 2 * 2;
        octets = out->len / 2;
        for (; i < octets; i++) {
            lo = SmsPdu_CharToSemiOctet(*number++);
            hi = SmsPdu_CharToSemiOctet(*number++);
            if (lo == 15 || (hi == 15 && i != octets - 1)) {
                ret = -3;
                break;
            }
            out->digits[i] = (hi << 4) | lo;
        }
    }
    out->digits[i] = 0;
    return ret;
}
