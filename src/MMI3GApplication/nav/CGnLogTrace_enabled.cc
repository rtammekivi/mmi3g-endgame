/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer */

int traceCategoryIndex(int category) __asm__("FUN_08180e88");

extern const short traceCategoryLevels[] __asm__("d_093de6c0");

class CGnLogTraceAdministration {
public:
    int isLevelEnabled(int levels) __asm__("FUN_080b5c1c");
};

int CGnLogTraceAdministration::isLevelEnabled(int levels)
{
    return (levels & traceCategoryLevels[traceCategoryIndex(72)]) != 0;
}
