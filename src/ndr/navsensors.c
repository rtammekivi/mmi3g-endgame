const char *sensorsVersion(void) __asm__("FUN_0808056c");
const char *sensorsVersion(void)
{
    return "\n!14!ndr\\src\\NavLibs\\Sensors\\private\\version.cpp!NAVLIBS_SENSORS 4.2.0!2007-12-12!41!\n";
}

unsigned char nmeaChecksum(const char *s, int type, int ver) __asm__("FUN_08080580");
unsigned char nmeaChecksum(const char *s, int type, int ver)
{
    unsigned char cs = 0;
    char c;
    if (ver == 0 || ver > 399 || type == 4) {
        short i = 0;
        int all = (ver > 9999 || type == 4) == 0;
        while ((c = *s) != 0) {
            unsigned char u = c;
            s++;
            if (i > 0)
                cs ^= u;
            else if (all)
                cs ^= u;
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
