extern char *g_name0 __asm__("d_0003eaa0");
extern char *g_name1 __asm__("d_0003ea9c");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types4(void *a, char *name, int type, int d, void *e)
{
    char types[4];
    int vals[4];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name0) != 0 && StarRec_PAL_strcmp(name, g_name1) != 0)
        ret = 0x118;
    else if (type != 1)
        ret = 0x302;
    else {
        set_type(0, 2, 20, types, vals);
        set_type(1, 2, -1, types, vals);
        set_type(2, 4, 24, types, vals);
        set_type(3, 4, 28, types, vals);
        ret = call_1f750(a, (void *)4, types, vals, e);
    }
    return ret;
}
