/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct dproto_field {
    const char *p;
    int len;
};

struct dproto_fields7 {
    struct dproto_field f0;
    struct dproto_field f1;
    struct dproto_field f2;
    struct dproto_field f3;
    struct dproto_field f4;
    struct dproto_field f5;
    struct dproto_field f6;
};

int dproto_SplitAdr(const char *s, int n, struct dproto_fields7 *a) __asm__("FUN_080aed98");

int dproto_SplitAdr(const char *s, int n, struct dproto_fields7 *a)
{
    int esc = 0;
    int i;
    int k;

    if (s == 0 || a == 0)
        return -1;
    a->f0.p = s;
    a->f0.len = 0;
    a->f1.p = 0;
    a->f1.len = 0;
    a->f2.p = 0;
    a->f2.len = 0;
    a->f3.p = 0;
    a->f3.len = 0;
    a->f4.p = 0;
    a->f4.len = 0;
    a->f5.p = 0;
    a->f5.len = 0;
    a->f6.p = 0;
    a->f6.len = 0;
    i = 0;
    k = 0;
    while (n > i) {
        if (s[i] == '\\')
            esc = 1;
        else if (s[i] == ';') {
            if (esc == 0) {
                k++;
                i++;
                switch (k) {
                case 1:
                    a->f1.p = s + i;
                    break;
                case 2:
                    a->f2.p = s + i;
                    break;
                case 3:
                    a->f3.p = s + i;
                    break;
                case 4:
                    a->f4.p = s + i;
                    break;
                case 5:
                    a->f5.p = s + i;
                    break;
                case 6:
                    a->f6.p = s + i;
                    break;
                default:
                    return -1;
                }
                continue;
            }
            esc = 0;
        } else
            esc = 0;
        switch (k) {
        case 0:
            a->f0.len++;
            break;
        case 1:
            a->f1.len++;
            break;
        case 2:
            a->f2.len++;
            break;
        case 3:
            a->f3.len++;
            break;
        case 4:
            a->f4.len++;
            break;
        case 5:
            a->f5.len++;
            break;
        case 6:
            a->f6.len++;
            break;
        default:
            return -1;
        }
        i++;
    }
    return 0;
}
