/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int strtoi(const char *s, unsigned int len, int *out)
{
    char limit = '7';
    int sign = 1;
    int ok = 1;
    int value = 0;
    int valid = 1;
    unsigned int i;
    int tmp;

    if (s == 0 || out == 0) {
        ok = 0;
    } else {
        *out = 0;
        if (*s == '-') {
            limit = 40;
            len--;
            s++;
            sign = -1;
        }
        for (i = 0; i < len; i++) {
            if (*s < '0')
                ok = 0;
            else if (*s > '9')
                ok = 0;
            else if (value > 0x0ccccccb && *s > limit) {
                value = 0x7fffffff;
                s++;
            } else
                value = value * 10 + *s++ - '0';
        }
        tmp = value;
        s--;
        i = len;
        while (i != 0 && *s >= '0' && *s <= '9' && valid == 1) {
            i--;
            if (tmp % 10 == *s - '0') {
                tmp /= 10;
                if (i == 0)
                    break;
                s--;
            } else
                valid = 0;
        }
        if (valid == 0) {
            if (sign > 0)
                *out = 0x7fffffff;
            else
                *out = 0x80000000;
        } else if (value == 0x7fffffff && sign == -1)
            *out = 0x80000000;
        else
            *out = value * sign;
    }
    return ok;
}
