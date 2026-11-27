/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");
unsigned int bt_getBE32(unsigned char *p) __asm__("FUN_081ea03e");

int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");

int sdp_deLen(unsigned char *p, unsigned short *hl)
{
    int len = 0;

    if ((*p & 0xf8) == 0) {
        *hl = 0;
        len = 1;
    } else {
        switch (*p & 7) {
        case 0:
            *hl = 1;
            len = 1;
            break;
        case 1:
            *hl = 1;
            len = 2;
            break;
        case 2:
            *hl = 1;
            len = 4;
            break;
        case 3:
            *hl = 1;
            len = 8;
            break;
        case 4:
            *hl = 1;
            len = 16;
            break;
        case 5:
            *hl = 2;
            len = p[1];
            break;
        case 6:
            *hl = 3;
            len = bt_getBE16(p + 1);
            break;
        case 7:
            *hl = 5;
            len = bt_getBE32(p + 1);
            break;
        }
    }
    return len;
}
