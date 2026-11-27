/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct ATArgs {
    char *buf;
    unsigned int size;
    unsigned int count;
};

int AT_ParamCount(struct ATArgs *a, unsigned int *count) __asm__("FUN_08158618");

int AT_ParamCount(struct ATArgs *a, unsigned int *count)
{
    int ret = 0;

    if (count != 0)
        *count = 0;
    if (a == 0 || a->buf == 0)
        ret = 3;
    else if (a->size <= 15)
        ret = 7;
    else if (count == 0)
        ret = 3;
    else
        *count = a->count;
    return ret;
}
