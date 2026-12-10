extern char *g_name __asm__("d_0003eae8");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types(void *a, char *name, int type, int d, void *e)
{
    char types[4];
    int vals[2];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name) != 0)
        ret = 0x118;
    else if (type != 2)
        ret = 0x302;
    else {
        set_type(0, 2, 8, types, vals);
        set_type(1, 2, 10, types, vals);
        ret = call_1f750(a, (void *)2, types, vals, e);
    }
    return ret;
}
