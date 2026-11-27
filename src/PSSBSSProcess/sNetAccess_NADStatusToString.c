/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
const char *sNetAccess_NADStatusToString(const unsigned int *state) __asm__("FUN_0814bc68");

extern const char str_unknown[] __asm__("s_08347828");
extern const char str_undefined[] __asm__("s_08347830");
extern const char str_notAvailable[] __asm__("s_08347848");
extern const char str_startup[] __asm__("s_08347864");
extern const char str_ready[] __asm__("s_08347878");
extern const char str_updating[] __asm__("s_0834788c");
extern const char str_restore[] __asm__("s_083478a0");
extern const char str_recover[] __asm__("s_083478b4");
extern const char str_inoperable[] __asm__("s_083478c8");

const char *sNetAccess_NADStatusToString(const unsigned int *state)
{
    const char *s = str_unknown;

    switch (*state) {
    case 0:
        s = str_undefined;
        break;
    case 1:
        s = str_notAvailable;
        break;
    case 2:
        s = str_startup;
        break;
    case 3:
        s = str_ready;
        break;
    case 5:
        s = str_updating;
        break;
    case 4:
        s = str_restore;
        break;
    case 6:
        s = str_recover;
        break;
    case 7:
        s = str_inoperable;
        break;
    }
    return s;
}
