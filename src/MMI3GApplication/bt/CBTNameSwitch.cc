/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern const char sDefault[] __asm__("s_096f332c");
extern const char sA[] __asm__("s_096f3338");
extern const char sB[] __asm__("s_096f3340");
extern const char sC[] __asm__("s_096f3344");
extern const char sD[] __asm__("s_096f3348");
extern const char sE[] __asm__("s_096f334c");
extern const char sF[] __asm__("s_096f3354");
extern const char sG[] __asm__("s_096f335c");
extern const char sH[] __asm__("s_096f3364");

const char *nameA(int v) __asm__("FUN_0897a574");
const char *nameB(int v) __asm__("FUN_0897a5d0");

const char *nameA(int v)
{
    switch (v) {
    case 1:
        return sA;
    case 2:
        return sB;
    case 3:
        return sC;
    case 4:
        return sD;
    default:
        return sDefault;
    }
}

const char *nameB(int v)
{
    switch (v) {
    case 1:
        return sE;
    case 2:
        return sF;
    case 3:
        return sG;
    case 4:
        return sH;
    default:
        return sDefault;
    }
}

int timeout0897a8dc(int v) __asm__("FUN_0897a8dc");

int timeout0897a8dc(int v)
{
    switch (v) {
    case 0:
        return 60000;
    case 1:
        return 5000;
    case 2:
        return 5000;
    case 3:
        return 5000;
    case 4:
        return 0;
    default:
        return 0;
    }
}
