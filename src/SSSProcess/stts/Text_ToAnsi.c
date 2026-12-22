/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "stts.h"

unsigned int Text_ToAnsi(unsigned int c)
{
    switch (c) {
    case 338:
        return 140;
    case 339:
        return 156;
    case 352:
        return 138;
    case 353:
        return 154;
    case 376:
        return 159;
    case 381:
        return 142;
    case 382:
        return 158;
    case 402:
        return 131;
    case 710:
        return 136;
    case 732:
        return 152;
    case 8211:
        return 150;
    case 8212:
        return 151;
    case 8216:
        return 145;
    case 8217:
        return 146;
    case 8218:
        return 130;
    case 8220:
        return 147;
    case 8221:
        return 148;
    case 8222:
        return 132;
    case 8224:
        return 134;
    case 8225:
        return 135;
    case 8226:
        return 149;
    case 8230:
        return 133;
    case 8240:
        return 137;
    case 8249:
        return 139;
    case 8250:
        return 155;
    case 8364:
        return 128;
    case 8482:
        return 153;
    default:
        return c;
    }
}
