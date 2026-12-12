namespace Util {
void copy(char *dst, const char *src, int n) __asm__("FUN_0805a5c0");
int hexval(const char *s) __asm__("FUN_08059980");
}

namespace Sensors {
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
