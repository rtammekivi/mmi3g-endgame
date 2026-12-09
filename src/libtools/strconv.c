char *strcpy(char *dst, const char *src);

static char *dec_digits = "0123456789";
static char *hex_digits = "0123456789ABCDEF";

unsigned int dezstr2uint(char *s)
{
    unsigned int r = 0;

    while (*s != 0) {
        char c = *s;
        if ((unsigned char)(c - '0') > 9)
            break;
        r = r * 10 + c - '0';
        s++;
    }
    return r;
}

int dezstr2int(char *s)
{
    int r;

    if (*s == '-')
        r = -dezstr2uint(s + 1);
    else
        r = dezstr2uint(s);
    return r;
}

unsigned int hexstr2uint(char *s)
{
    unsigned int r = 0;

    if (*s == '0') {
        if (s[1] == 'x')
            s += 2;
        if (*s == '0') {
            if (s[1] == 'X')
                s += 2;
        }
    }
    while (*s != 0) {
        char c = *s;
        if ((unsigned char)(c - '0') <= 9)
            r = (r << 4) + c - '0';
        else if ((unsigned char)(c - 'a') <= 5)
            r = (r << 4) + c - 'a' + 10;
        else if ((unsigned char)(c - 'A') <= 5)
            r = (r << 4) + c - 'A' + 10;
        else
            break;
        s++;
    }
    return r;
}

char *uint2dezstr(unsigned int n, char *out)
{
    char buf[12];
    char *p = buf + 11;

    *p = 0;
    if (n == 0) {
        *--p = dec_digits[0];
    } else {
        do {
            *--p = dec_digits[n % 10];
            n /= 10;
        } while (n != 0);
    }
    strcpy(out, p);
    return out;
}

char *int2dezstr(int n, char *out)
{
    if (n >= 0)
        return uint2dezstr(n, out);
    *out = '-';
    uint2dezstr(-n, out + 1);
    return out;
}

char *uint2hexstr(unsigned int n, char *out)
{
    char buf[9];
    char *p = buf + 8;

    *p = 0;
    if (n == 0) {
        *--p = hex_digits[0];
    } else {
        do {
            *--p = hex_digits[n & 15];
            n >>= 4;
        } while (n != 0);
    }
    strcpy(out, p);
    return out;
}
