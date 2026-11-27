/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
const char *sNetAccess_NADPowerStateToString(const unsigned int *state) __asm__("FUN_0814bce0");

extern const char str_unknown[] __asm__("s_08347828");
extern const char str_undefined[] __asm__("s_083478e0");
extern const char str_check[] __asm__("s_083478ec");
extern const char str_off[] __asm__("d_083478f2+2");
extern const char str_switchingOn[] __asm__("s_083478f8");
extern const char str_on[] __asm__("d_08347905+3");
extern const char str_update[] __asm__("s_0834790c");
extern const char str_restore[] __asm__("s_08347914");

const char *sNetAccess_NADPowerStateToString(const unsigned int *state)
{
    const char *s = str_unknown;

    switch (*state) {
    case 0:
        s = str_undefined;
        break;
    case 1:
        s = str_check;
        break;
    case 2:
        s = str_off;
        break;
    case 3:
        s = str_switchingOn;
        break;
    case 4:
        s = str_on;
        break;
    case 5:
        s = str_update;
        break;
    case 6:
        s = str_restore;
        break;
    }
    return s;
}
