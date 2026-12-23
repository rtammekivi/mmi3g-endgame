/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
int tmcRouteCount() __asm__("FUN_082622f0");
int isTmcRouteReady() __asm__("FUN_0824b0f8");
int hasTmcRoute() __asm__("FUN_08f47678");

int hasTmcRoute()
{
    int result = 0;
    if (tmcRouteCount())
        if (isTmcRouteReady())
            result = 1;
    return result;
}
