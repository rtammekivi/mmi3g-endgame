extern char *g_name0 __asm__("d_0003eae4");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types20(void *a, char *name, int type, int d, void *e)
{
    char types[20];
    int vals[20];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name0) != 0)
        ret = 0x118;
    else if (type != 1)
        ret = 0x302;
    else {
        set_type(0, 4, 16, types, vals);
        set_type(1, 4, 20, types, vals);
        set_type(2, 4, 24, types, vals);
        set_type(3, 4, 28, types, vals);
        set_type(4, 4, 32, types, vals);
        set_type(5, 4, 36, types, vals);
        set_type(6, 4, 40, types, vals);
        set_type(7, 4, 44, types, vals);
        set_type(8, 4, 48, types, vals);
        set_type(9, 4, 52, types, vals);
        set_type(10, 4, 56, types, vals);
        set_type(11, 4, 60, types, vals);
        set_type(12, 4, 64, types, vals);
        set_type(13, 4, 68, types, vals);
        set_type(14, 4, 72, types, vals);
        set_type(15, 4, 76, types, vals);
        set_type(16, 4, 80, types, vals);
        set_type(17, 4, 84, types, vals);
        set_type(18, 4, 88, types, vals);
        set_type(19, 4, 92, types, vals);
        ret = call_1f750(a, (void *)20, types, vals, e);
    }
    return ret;
}
