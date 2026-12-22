/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int SSDsr_MapLevel(int level, int *out) __asm__("FUN_080e6418");

int SSDsr_MapLevel(int level, int *out)
{
    int ret = 0;

    if (out == 0) {
        ret = 3;
    } else {
        switch (level) {
        case -3:
            *out = 0;
            break;
        case -2:
            *out = 1;
            break;
        case -1:
            *out = 2;
            break;
        case 0:
            *out = 3;
            break;
        case 1:
            *out = 4;
            break;
        case 2:
            *out = 5;
            break;
        case 3:
            *out = 6;
            break;
        default:
            ret = 3;
            break;
        }
    }
    return ret;
}
