namespace Util {
void copy(char *dst, const char *src, int n) __asm__("FUN_0805a5c0");
int hexval(const char *s) __asm__("FUN_08059980");
}

namespace Sensors {
unsigned char nmeaChecksum(const char *s, int type, int ver)
{
    unsigned char cs = 0;
    char c;
    if (s == 0)
        return 0;
    if (__builtin_expect(ver == 0 || ver > 399, 0) || type == 4) {
        short i = 0;
        int all = (ver > 9999 || type == 4) == 0;
        while ((c = *s) != 0) {
            unsigned char u = c;
            s++;
            if (i > 0) {
                cs ^= u;
                __asm__("" : : "r"(i));
            } else if (all) {
                cs ^= u;
            }
            i++;
        }
    } else if (ver >= 200 && ver <= 399) {
        while ((c = *s) != 0) {
            s++;
            cs += c;
        }
    }
    return cs;
}

bool nmeaChecksumOk(const char *p)
{
    unsigned char sum = 0x24, x1 = 0x24;
    bool ok = true;
    unsigned char x2 = 0;
    char buf[32];
    if (p == 0)
        return false;
    while (*p != 0 && *p != '*') {
        sum += *p;
        x1 ^= *p;
        x2 ^= *p;
        p++;
    }
    if (*p == '*') {
        Util::copy(buf, p + 1, 0);
        unsigned char v = Util::hexval(buf);
        if (v != sum && v != x2 && v != x1)
            ok = false;
    }
    return ok;
}
}
