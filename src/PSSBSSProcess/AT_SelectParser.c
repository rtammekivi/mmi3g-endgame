/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
typedef int (*AT_ParseFn)(void);

int AT_ParseSet(void) __asm__("FUN_08157a40");
int AT_ParseExec(void) __asm__("FUN_08157cfc");
int AT_ParseRead(void) __asm__("FUN_08157da0");
int AT_ParseTest(void) __asm__("FUN_08157e34");
int AT_ParseOther(void) __asm__("FUN_08158134");

int AT_SelectParser(unsigned int *type, int len, AT_ParseFn *out) __asm__("FUN_08157874");

int AT_SelectParser(unsigned int *type, int len, AT_ParseFn *out)
{
    int ret = 3;

    if (out == 0)
        ret = 1;
    else if (type == 0) {
        *out = 0;
        if (len == 0)
            ret = 0;
    } else {
        *out = 0;
        if (len != 0) {
            switch (*type) {
            case 2: *out = AT_ParseSet; ret = 0; break;
            case 0: *out = AT_ParseExec; ret = 0; break;
            case 1: *out = AT_ParseRead; ret = 0; break;
            case 4: *out = AT_ParseOther; ret = 0; break;
            case 3: *out = AT_ParseTest; ret = 0; break;
            default: ret = 1; break;
            }
        } else {
            switch (*type) {
            case 0: case 2: ret = 3; break;
            case 1: *out = AT_ParseRead; ret = 0; break;
            case 4: *out = AT_ParseOther; ret = 0; break;
            case 3: *out = AT_ParseTest; ret = 0; break;
            default: ret = 1; break;
            }
        }
    }
    return ret;
}
