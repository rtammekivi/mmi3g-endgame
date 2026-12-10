extern char *g_name6 __asm__("d_0003ea88");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types6(void *a, char *name, int type, int d, void *e)
{
    char types[8];
    int vals[6];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name6) != 0)
        ret = 0x118;
    else if (type != 1)
        ret = 0x302;
    else {
        set_type(0, 2, 24, types, vals);
        set_type(1, 2, 26, types, vals);
        set_type(2, 2, 30, types, vals);
        set_type(3, 2, 34, types, vals);
        set_type(4, 2, 36, types, vals);
        set_type(5, 2, 28, types, vals);
        ret = call_1f750(a, (void *)6, types, vals, e);
    }
    return ret;
}
