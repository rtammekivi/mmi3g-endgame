/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfEnum {
    int value;
    const char *name;
};

int GcfEnum_ToString(int value, const char **s, const struct GcfEnum *t) __asm__("FUN_08102ae8");

int GcfEnum_ToString(int value, const char **s, const struct GcfEnum *t)
{
    int ret = 1;
    int i;

    if (s != 0) {
        if (t != 0) {
            *s = 0;
            i = 0;
            while (t[i].name != 0 && ret == 1) {
                if (value == t[i].value) {
                    *s = t[i].name;
                    ret = 0;
                } else
                    i++;
            }
        }
    }
    return ret;
}
