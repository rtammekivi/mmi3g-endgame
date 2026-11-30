/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
unsigned short le16_get(const unsigned char *p) __asm__("FUN_081ea06c");
int bt_l2optLen(unsigned char *opt, unsigned short len, unsigned short *out) __asm__("FUN_08229a18");
int bt_l2sigCheck(unsigned char *p, unsigned short len) __asm__("FUN_08229a60");

int bt_l2sigCheck(unsigned char *p, unsigned short len)
{
    unsigned short n;
    unsigned short want;

    while (len != 0) {
        n = le16_get(p + 2) + 4;
        if (len < n)
            return 0;
        want = 0;
        switch (p[0]) {
        case 1:
            switch (le16_get(p + 4)) {
            case 0:
                want = 6;
                break;
            case 1:
                want = 8;
                break;
            case 2:
                want = 10;
                break;
            default:
                want = n;
                break;
            }
            break;
        case 4:
            if (n > 8 && bt_l2optLen(p + 8, n - 8, &want) == 0)
                return 0;
            want += 8;
            break;
        case 5:
            if (n > 10 && bt_l2optLen(p + 10, n - 10, &want) == 0)
                return 0;
            want += 10;
            break;
        case 10:
            if (le16_get(p + 4) == 1 || le16_get(p + 4) == 2)
                want = 6;
            else
                want = n;
            break;
        case 11:
            if (le16_get(p + 4) == 1)
                if (le16_get(p + 6) != 0)
                    want = 8;
                else
                    want = 10;
            else if (le16_get(p + 4) == 2)
                if (le16_get(p + 6) != 0)
                    want = 8;
                else
                    want = 12;
            else
                want = n;
            break;
        case 3:
            want = 12;
            break;
        case 2:
        case 6:
        case 7:
            want = 8;
            break;
        default:
            want = n;
            break;
        }
        if (want != n)
            return 0;
        len -= n;
        p += n;
    }
    return 1;
}
