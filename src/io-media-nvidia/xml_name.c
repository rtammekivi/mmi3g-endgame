/* asmtree-cflags: -gcc=2.95 -O1 */
/* asmtree-syms: _Ctype=0x083805a0 */
extern const short *_Ctype;

int xml_is_name(const char *s, unsigned n) __asm__("FUN_0807f480");

int xml_is_name(const char *s, unsigned n)
{
    if (!(_Ctype[*s] & 0x212) && *s != '_' && *s != ':')
        return 0;
    if ((n == 0 || --n != 0) && *++s) {
        do {
            if (!(_Ctype[*s] & 0x232) && *s != '.' && *s != '-' && *s != '_' && *s != ':')
                return 0;
            if (n != 0 && --n == 0)
                break;
        } while (*++s);
    }
    return 1;
}
