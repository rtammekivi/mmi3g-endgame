/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
extern const char doorStatusUnknown[] __asm__("s_09931638");
extern const char doorStatusOpen[] __asm__("s_09931624");
extern const char doorStatusClosed[] __asm__("s_0993164c");

const char *driveDoorStatusName(const int &status) __asm__("FUN_08f70244");

const char *driveDoorStatusName(const int &status)
{
    switch (status) {
    case 0:
        return doorStatusUnknown;
    case 1:
        return doorStatusOpen;
    case 2:
        return doorStatusClosed;
    default:
        return doorStatusUnknown;
    }
}
