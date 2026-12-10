extern char *g_name_a __asm__("d_0003eac4");
extern char *g_name_b __asm__("d_0003eac0");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);

int init_types10(void *a, char *name, int type, int d, void *e)
{
    char types[12];
    int vals[10];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name_a) != 0 && StarRec_PAL_strcmp(name, g_name_b) != 0)
        ret = 0x118;
    else if (type != 1)
        ret = 0x302;
    else {
        set_type(0, 4, 32, types, vals);
        set_type(1, 4, 36, types, vals);
        set_type(2, 6, 40, types, vals);
        set_type(3, 6, 44, types, vals);
        set_type(4, 6, 48, types, vals);
        set_type(5, 6, 52, types, vals);
        set_type(6, 4, 56, types, vals);
        set_type(7, 6, 60, types, vals);
        set_type(8, 6, 64, types, vals);
        set_type(9, 6, 68, types, vals);
        ret = call_1f750(a, (void *)10, types, vals, e);
    }
    return ret;
}
