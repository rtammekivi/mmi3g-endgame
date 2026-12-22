/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern const char s_09712b74[] __asm__("s_09712b74");
extern const char s_09712cb8[] __asm__("s_09712cb8");
extern const char s_09712cbc[] __asm__("s_09712cbc");
extern const char s_09712cc4[] __asm__("s_09712cc4");

const char *getAnnouncementName(int type) __asm__("FUN_089acf74");
const char *getAnnouncementName(int type)
{
    switch (type) {
    case 1:
        return s_09712b74;
    case 2:
        return s_09712cb8;
    case 3:
        return s_09712cbc;
    default:
        return s_09712cc4;
    }
}
