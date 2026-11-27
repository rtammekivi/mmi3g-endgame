/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
struct PCtrlEnum {
    int value;
    const char *name;
};

int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int PCtrlEnum_FromString(const char *s, int *value, const struct PCtrlEnum *t) __asm__("FUN_081494ec");

int PCtrlEnum_FromString(const char *s, int *value, const struct PCtrlEnum *t)
{
    int ret = 1;
    int i;

    if (s != 0) {
        if (value != 0) {
            if (t != 0) {
                i = 0;
                while (t[i].name != 0 && ret == 1) {
                    if (StarRec_PAL_strcmp(s, t[i].name) == 0) {
                        *value = t[i].value;
                        ret = 0;
                    } else
                        i++;
                }
            }
        }
    }
    return ret;
}

int PCtrlEnum_ToString(int value, const char **s, const struct PCtrlEnum *t)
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
