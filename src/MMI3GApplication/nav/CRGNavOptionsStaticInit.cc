/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CRGOptionAccess;
class CRGOptionList;

CRGOptionList *optionList() __asm__("FUN_082c2810");
void constructOptionAccess(CRGOptionAccess *access) __asm__("FUN_082d2048");
void destroyOptionAccess(CRGOptionAccess *access) __asm__("FUN_082d2060");

extern CRGOptionList *defaultOptions __asm__("d_09cafd0c");
extern CRGOptionAccess rGOptionAccess __asm__("d_09cafd08");

void staticInitRGNavOptions(int initialize, int priority) __asm__("FUN_0829c3d0");

void staticInitRGNavOptions(int initialize, int priority)
{
    if (int now = priority == 0xffff && initialize == 1)
        defaultOptions = optionList();
    if (int now = priority == 0xffff && initialize == 1)
        constructOptionAccess(&rGOptionAccess);
    if (int now = priority == 0xffff && initialize == 0)
        destroyOptionAccess(&rGOptionAccess);
}
