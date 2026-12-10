extern char *g_name0 __asm__("d_0003ea8c");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types5(void *a, char *name, int type, int d, void *e)
{
    char types[8];
    int vals[5];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name0) != 0)
        ret = 0x118;
    else if (type != 1)
        ret = 0x302;
    else {
        set_type(0, 4, 36, types, vals);
        set_type(1, 4, 40, types, vals);
        set_type(2, 4, 44, types, vals);
        set_type(3, 4, 48, types, vals);
        set_type(4, 4, 52, types, vals);
        ret = call_1f750(a, (void *)5, types, vals, e);
    }
    return ret;
}
