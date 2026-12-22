/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
int convertCdmError(int error) __asm__("FUN_082375a8");

int convertCdmError(int error)
{
    switch (error) {
    case 0:
        return 0;
    case -22:
    case -21:
        return 1;
    case -101:
        return 3;
    default:
        return 5;
    }
}
