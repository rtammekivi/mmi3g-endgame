/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
extern const char sa0[] __asm__("s_0998de60");
extern const char sa1[] __asm__("s_0998de6c");
extern const char sa2[] __asm__("s_0998de78");
extern const char sa3[] __asm__("s_0998de80");
extern const char sa4[] __asm__("s_0998de88");
struct StrC {
    char *p;
    StrC &operator=(const char *s) __asm__("FUN_0806a1b8");
};
void name0907ad68(unsigned k, StrC *s) __asm__("FUN_0907ad68");
void name0907ad68(unsigned k, StrC *s)
{
    switch (k) {
    case 0:
        *s = sa0;
        break;
    case 1:
        *s = sa1;
        break;
    case 2:
        *s = sa2;
        break;
    case 3:
        *s = sa3;
        break;
    case 4:
        *s = sa4;
        break;
    }
}
