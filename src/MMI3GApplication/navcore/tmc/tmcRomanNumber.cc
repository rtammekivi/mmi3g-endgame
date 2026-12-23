/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
int tmcNumber(const char *text) __asm__("FUN_08edb75e");

int tmcNumber(const char *text)
{
    unsigned short total = 0;
    while (*text == ' ')
        text++;
    unsigned short last = 0;
    while (*text) {
        unsigned short value;
        switch (*text++) {
        case 'i':
        case 'I':
            value = 1;
            break;
        case 'v':
        case 'V':
            value = 5;
            break;
        case 'x':
        case 'X':
            value = 10;
            break;
        case 'l':
        case 'L':
            value = 50;
            break;
        case 'c':
        case 'C':
            value = 100;
            break;
        case 'd':
        case 'D':
            value = 500;
            break;
        case 'm':
        case 'M':
            value = 1000;
            break;
        default:
            return 0;
        }
        if (last) {
            if (value > last) {
                total = total + value - last;
                last = 0;
            } else {
                total += last;
                last = value;
            }
        } else {
            last = value;
        }
    }
    if (last)
        total += last;
    return total;
}
