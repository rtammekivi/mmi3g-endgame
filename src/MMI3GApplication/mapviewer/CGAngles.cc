/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fomit-frame-pointer -fno-implicit-templates -Isrc/MMI3GApplication/hb */

short oppositeAngle(short angle) __asm__("FUN_093c3118");
short addAngles(short a, short b) __asm__("FUN_093c3130");

short oppositeAngle(short angle)
{
    angle -= 180;
    if (angle < 0)
        angle += 360;
    return angle;
}

short addAngles(short a, short b)
{
    a = b + a;
    while (1) {
        if (a > 359) {
            a -= 360;
            continue;
        }
        if (a >= 0)
            break;
        a += 360;
    }
    return a;
}
