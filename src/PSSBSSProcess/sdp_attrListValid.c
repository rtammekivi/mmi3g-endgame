/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");
unsigned short bt_getBE16(unsigned char *p) __asm__("FUN_081ea024");

int sdp_attrListValid(unsigned char *p, unsigned short max) __asm__("FUN_081fa598");

int sdp_attrListValid(unsigned char *p, unsigned short max)
{
    unsigned short hl;
    unsigned int n;
    unsigned short i;
    unsigned char b;
    int first;
    unsigned int last;
    unsigned int lo;
    unsigned int hi;

    if ((*p & 0xf8) == 0x30 && (n = sdp_deLen(p, &hl)) + hl <= max) {
        first = 1;
        i = 0;
        last = 0;
        while (i < n) {
            b = p[hl + i];
            if ((b & 0xf8) != 8)
                return 0;
            switch (b & 7) {
            case 1:
                lo = bt_getBE16(p + hl + i + 1);
                if (first)
                    first = 0;
                else if (lo <= last)
                    return 0;
                last = lo;
                i += 3;
                break;
            case 2:
                lo = bt_getBE16(p + hl + i + 1);
                hi = bt_getBE16(p + hl + i + 3);
                if (first)
                    first = 0;
                else if (last >= lo || last >= hi)
                    return 0;
                if (lo >= hi)
                    return 0;
                last = hi;
                i += 5;
                break;
            default:
                return 0;
            }
        }
        if (i == n)
            return 1;
    }
    return 0;
}


