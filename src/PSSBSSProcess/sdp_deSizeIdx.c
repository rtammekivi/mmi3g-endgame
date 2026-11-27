/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sdp_deSizeIdx(unsigned char b) __asm__("FUN_081fa840");

int sdp_deSizeIdx(unsigned char b)
{
    int r = 0;

    if (b & 0xf8) {
        switch (b & 7) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            r = 1;
            break;
        case 5:
            r = 2;
            break;
        case 6:
            r = 3;
            break;
        case 7:
            r = 5;
            break;
        }
    }
    return r;
}
