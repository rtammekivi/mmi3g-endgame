extern char *g_name0 __asm__("d_0003eadc");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types12(void *a, char *name, int type, int d, void *e)
{
    char types[12];
    int vals[12];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name0) != 0)
        ret = 0x118;
    else if (type != 2)
        ret = 0x302;
    else {
        set_type(0, 2, 38, types, vals);
        set_type(1, 2, 36, types, vals);
        set_type(2, 2, 34, types, vals);
        set_type(3, 2, 32, types, vals);
        set_type(4, 2, 40, types, vals);
        set_type(5, 2, 42, types, vals);
        set_type(6, 2, 44, types, vals);
        set_type(7, 2, 46, types, vals);
        set_type(8, 2, 48, types, vals);
        set_type(9, 4, 52, types, vals);
        set_type(10, 4, 56, types, vals);
        set_type(11, 4, 60, types, vals);
        ret = call_1f750(a, (void *)12, types, vals, e);
    }
    return ret;
}
