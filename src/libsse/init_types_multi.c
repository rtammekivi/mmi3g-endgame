typedef struct {
    char pad0[32];
    int f32;
} Obj;

extern char *g_name124 __asm__("d_0003ea94");
extern char *g_name0cc __asm__("d_0003ea90");
extern char *g_name200 __asm__("d_0003ea84");
extern char *g_name2a0 __asm__("d_0003ea80");
extern char *g_name0e4 __asm__("d_0003ea7c");
extern char *g_name1c4 __asm__("d_0003ea78");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);
extern int read_table(void *out, unsigned type, unsigned d, int check, void *e);

int init_types_multi(Obj *a, char *name, int type, int d, void *e)
{
    char types[8];
    int vals[8];
    char types2[8];
    int vals2[6];
    int tmp;
    int ret = 0;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name124) == 0) {
        if (type != 2)
            ret = 0x302;
        else {
            set_type(0, 3, 60, types, vals);
            set_type(1, 2, 62, types, vals);
            set_type(2, 3, 66, types, vals);
            set_type(3, 3, 64, types, vals);
            set_type(4, 5, 52, types, vals);
            set_type(5, 5, 56, types, vals);
            set_type(6, 3, 68, types, vals);
            set_type(7, 4, 28, types, vals);
            ret = call_1f750(a, (void *)8, types, vals, e);
        }
    } else if (StarRec_PAL_strcmp(name, g_name0cc) == 0) {
        tmp = 0;
        ret = read_table(&tmp, 6, d, 1, e);
        if (ret == 0)
            a->f32 = tmp;
    } else if (StarRec_PAL_strcmp(name, g_name200) == 0) {
        if (type != 1)
            ret = 0x302;
        else {
            set_type(0, 2, 70, types2, vals2);
            set_type(1, 2, 80, types2, vals2);
            set_type(2, 2, 72, types2, vals2);
            set_type(3, 2, 74, types2, vals2);
            set_type(4, 2, 76, types2, vals2);
            set_type(5, 2, 78, types2, vals2);
            ret = call_1f750(a, (void *)6, types2, vals2, e);
        }
    } else if (StarRec_PAL_strcmp(name, g_name2a0) == 0)
        ret = read_table((char *)a + 84, 6, d, 1, e);
    else if (StarRec_PAL_strcmp(name, g_name0e4) == 0)
        ret = read_table((char *)a + 88, 6, d, 1, e);
    else if (StarRec_PAL_strcmp(name, g_name1c4) == 0)
        ret = read_table((char *)a + 92, 6, d, 1, e);
    else
        ret = 0x118;
    return ret;
}
