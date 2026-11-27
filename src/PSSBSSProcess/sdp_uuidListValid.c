/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");

int sdp_uuidListValid(unsigned char *p, unsigned short max) __asm__("FUN_081fa508");

int sdp_uuidListValid(unsigned char *p, unsigned short max)
{
    unsigned short hl;
    unsigned int n;
    unsigned short i;
    unsigned char b;

    if ((*p & 0xf8) == 0x30) {
        n = sdp_deLen(p, &hl);
        for (i = 0; i < n; ) {
            b = p[hl + i];
            if ((b & 0xf8) != 0x18)
                return 0;
            switch (b & 7) {
            case 1:
                i += 3;
                break;
            case 2:
                i += 5;
                break;
            case 4:
                i += 17;
                break;
            default:
                return 0;
            }
            if (i > max)
                return 0;
        }
        if (i == n)
            return 1;
    }
    return 0;
}
