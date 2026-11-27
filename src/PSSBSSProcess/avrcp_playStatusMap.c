/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

int avrcp_playStatusMap(unsigned char s) __asm__("FUN_0820a23c");

int avrcp_playStatusMap(unsigned char s)
{
    int r = 0;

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
    default:
        r = 2;
        break;
    }
    return r;
}
