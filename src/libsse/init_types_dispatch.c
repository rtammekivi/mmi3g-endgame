typedef struct {
    char pad0[56];
    int f56;
    int f60;
} Obj;

extern char *g_name1d4 __asm__("d_0003eacc");
extern char *g_name1b0 __asm__("d_0003eac8");
extern char *g_name118 __asm__("d_0003eaac");
extern char *g_name148 __asm__("d_0003eaa8");
extern char *g_name234 __asm__("d_0003eab4");
extern char *g_name0ec __asm__("d_0003eab0");
extern char *g_name174 __asm__("d_0003eabc");
extern char *g_name26c __asm__("d_0003eab8");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);
extern int dispatch_call(int a, unsigned type, void *c);
extern int dispatch_call2(int a, unsigned type, void *c);

int init_types_dispatch(Obj *a, char *name, int type, int d, void *e)
{
    char types[12];
    int vals[11];
    int tmp;
    int ret = 0;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name1d4) == 0 || StarRec_PAL_strcmp(name, g_name1b0) == 0) {
        if (type != 1)
            ret = 0x302;
        else {
            set_type(0, 6, 64, types, vals);
            set_type(1, 4, 68, types, vals);
            set_type(2, 4, 72, types, vals);
            set_type(3, 6, 76, types, vals);
            set_type(4, 6, 80, types, vals);
            set_type(5, 6, 84, types, vals);
            set_type(6, 3, 88, types, vals);
            set_type(7, 6, 92, types, vals);
            set_type(8, 6, 96, types, vals);
            set_type(9, 6, 100, types, vals);
            set_type(10, 3, 104, types, vals);
            ret = call_1f750(a, (void *)11, types, vals, e);
        }
    } else if (StarRec_PAL_strcmp(name, g_name118) == 0 || StarRec_PAL_strcmp(name, g_name148) == 0) {
        if (type != 1)
            ret = 0x302;
        else {
            set_type(0, 4, 108, types, vals);
            set_type(1, 4, 112, types, vals);
            set_type(2, 4, 124, types, vals);
            set_type(3, 4, 148, types, vals);
            set_type(4, 6, 116, types, vals);
            set_type(5, 6, 120, types, vals);
            set_type(6, 6, 128, types, vals);
            set_type(7, 6, 132, types, vals);
            set_type(8, 6, 136, types, vals);
            set_type(9, 6, 140, types, vals);
            set_type(10, 6, 144, types, vals);
            ret = call_1f750(a, (void *)11, types, vals, e);
        }
    } else if (StarRec_PAL_strcmp(name, g_name234) == 0 || StarRec_PAL_strcmp(name, g_name0ec) == 0) {
        if (d != 4)
            ret = 0x304;
        else
            ret = dispatch_call((int)a + 40, 6, e);
    } else if (StarRec_PAL_strcmp(name, g_name174) == 0 || StarRec_PAL_strcmp(name, g_name26c) == 0) {
        ret = dispatch_call2((int)&tmp, 6, e);
        if (ret == 0) {
            a->f56 = tmp;
            a->f60 = d;
        }
    } else
        ret = 0x118;
    return ret;
}
