/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int avrcp_batteryToStatus(unsigned char s) __asm__("FUN_0820a204");

int avrcp_batteryToStatus(unsigned char s)
{
    int r;

    switch (s) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 3;
        break;
    case 4:
        r = 4;
        break;
    default:
        r = 2;
        break;
    }
    return r;
}
