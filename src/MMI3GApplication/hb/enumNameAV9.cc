/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const char name0950d740[] __asm__("s_0950d740");
extern const char name0950d750[] __asm__("s_0950d750");
extern const char name0950d764[] __asm__("s_0950d764");
extern const char name0950d76c[] __asm__("s_0950d76c");

const char *enumName08421f1c(int v) __asm__("FUN_08421f1c");

const char *enumName08421f1c(int v)
{
    const char *s;
    switch (v) {
    case 1:
        s = name0950d740;
        break;
    case 0:
        s = name0950d750;
        break;
    case 2:
        s = name0950d764;
        break;
    default:
        s = name0950d76c;
        break;
    }
    return s;
}
