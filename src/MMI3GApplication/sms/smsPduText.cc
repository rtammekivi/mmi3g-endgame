/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/sms -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN9CHBStringD1Ev=0x08077774 */
#define CHBSTRING_UNSIGNED_AT
#include "CHBString.h"

unsigned smsHexToOctets(unsigned size, unsigned char *octets, const CHBString &text) __asm__("FUN_08f77c10");
void smsOctetsToHex(unsigned size, const unsigned char *octets, CHBString &text) __asm__("FUN_08f77cb8");

unsigned smsHexToOctets(unsigned size, unsigned char *octets, const CHBString &text)
{
    unsigned n = 0;
    unsigned length = text.length();
    if (octets) {
        for (unsigned i = 0; (n < size) & (i < length); i++) {
            unsigned c = text.at(i);
            unsigned char digit;
            if (c >= '0' && c <= '9')
                digit = c - '0';
            else if (c >= 'A' && c <= 'F')
                digit = c - 'A' + 10;
            else if (c >= 'a' && c <= 'f')
                digit = c - 'a' + 10;
            else
                break;
            if (i & 1) {
                octets[n] |= digit;
                n++;
            } else {
                octets[n] = digit << 4;
            }
        }
    }
    return n;
}

inline char hexDigit(unsigned value)
{
    if (value < 10)
        return value + '0';
    return value + '0' + 7;
}

void smsOctetsToHex(unsigned size, const unsigned char *octets, CHBString &text)
{
    text.truncate(0);
    if (octets) {
        for (unsigned i = 0; i < size; i++) {
            char hex[3];
            unsigned high = octets[i] >> 4;
            unsigned low = octets[i] & 0xf;
            hex[0] = hexDigit(high);
            hex[1] = hexDigit(low);
            hex[2] = 0;
            text += hex;
        }
    }
}
