/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char str_09674a7c[] __asm__("s_09674a7c");
extern const char str_09674a84[] __asm__("s_09674a84");
extern const char str_09674a90[] __asm__("s_09674a90");
extern const char str_09674a9c[] __asm__("s_09674a9c");
extern const char str_09674aa4[] __asm__("s_09674aa4");
extern const char str_09674aac[] __asm__("s_09674aac");
extern const char str_09674ab4[] __asm__("s_09674ab4");
extern const char str_09674abc[] __asm__("d_09674abc");
extern const char str_09674ac0[] __asm__("s_09674ac0");
extern const char str_09674ac8[] __asm__("s_09674ac8");
extern const char str_09674ad0[] __asm__("s_09674ad0");
extern const char str_09674adc[] __asm__("s_09674adc");
extern const char str_09674ae4[] __asm__("s_09674ae4");
extern const char str_09674aec[] __asm__("s_09674aec");
extern const char str_09674af4[] __asm__("s_09674af4");
extern const char str_09674afc[] __asm__("s_09674afc");
extern const char str_09674b04[] __asm__("d_09674b04");
extern const char *const unknownName __asm__("s_09a3bb34");

const char *languageName(int language) __asm__("FUN_08864f5c");

const char *languageName(int language)
{
    switch (language) {
    case 0:
        return str_09674a7c;
    case 1:
        return str_09674a84;
    case 2:
        return str_09674a90;
    case 3:
        return str_09674a9c;
    case 4:
        return str_09674aa4;
    case 5:
        return str_09674aac;
    case 6:
        return str_09674ab4;
    case 7:
        return str_09674abc;
    case 8:
        return str_09674ac0;
    case 9:
        return str_09674ac8;
    case 10:
        return str_09674ad0;
    case 11:
        return str_09674adc;
    case 12:
        return str_09674ae4;
    case 13:
        return str_09674aec;
    case 14:
        return str_09674af4;
    case 15:
        return str_09674afc;
    case 16:
        return str_09674b04;
    default:
        return unknownName;
    }
}
