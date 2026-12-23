extern char *g_name0 __asm__("d_0003eae0");
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);
int init_types28(void *a, char *name, int type, int d, void *e)
{
    char types[28];
    int vals[28];
    int ret;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name0) != 0)
        ret = 0x118;
    else if (type != 5)
        ret = 0x302;
    else {
        set_type(0, 2, 40, types, vals);
        set_type(1, 2, 50, types, vals);
        set_type(2, 2, 52, types, vals);
        set_type(3, 2, 54, types, vals);
        set_type(4, 2, 56, types, vals);
        set_type(5, 2, 58, types, vals);
        set_type(6, 2, 60, types, vals);
        set_type(7, 2, 62, types, vals);
        set_type(8, 2, 64, types, vals);
        set_type(9, 2, 66, types, vals);
        set_type(10, 2, 68, types, vals);
        set_type(11, 2, 70, types, vals);
        set_type(12, 2, 72, types, vals);
        set_type(13, 2, 74, types, vals);
        set_type(14, 2, 76, types, vals);
        set_type(15, 2, 78, types, vals);
        set_type(16, 2, 80, types, vals);
        set_type(17, 2, 42, types, vals);
        set_type(18, 2, 44, types, vals);
        set_type(19, 2, 46, types, vals);
        set_type(20, 2, 48, types, vals);
        set_type(21, 2, 82, types, vals);
        set_type(22, 2, 84, types, vals);
        set_type(23, 2, 86, types, vals);
        set_type(24, 2, 88, types, vals);
        set_type(25, 2, 90, types, vals);
        set_type(26, 2, 92, types, vals);
        set_type(27, 2, 94, types, vals);
        ret = call_1f750(a, (void *)28, types, vals, e);
    }
    return ret;
}
