/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
const char *getDiscName(int disc) __asm__("FUN_08e99180");

extern const char cURRENTDISCText[] __asm__("s_0987d02c");
extern const char nAVCD1Text[] __asm__("s_0987d048");
extern const char nODISCIDText[] __asm__("s_0987d03c");
extern const char iNVALIDDISCIDText[] __asm__("s_0987d054");

const char *getDiscName(int disc)
{
    const char *result;
    switch (disc) {
    case 0:
        result = cURRENTDISCText;
        break;
    case 1:
        result = nAVCD1Text;
        break;
    case -1:
        result = nODISCIDText;
        break;
    default:
        result = iNVALIDDISCIDText;
        break;
    }
    return result;
}
