extern char *g_name __asm__("d_0003eaec");
extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);
typedef struct {
    char p[16];
    int f16, f20, f24, f28;
    short f32, f34;
    int f36, f40, f44;
    short f48, h50;
    int f52, f56, f60, f64, f68, f72;
    short f76, f78;
    short h80, f82, f84, f86, f88;
} O;
#define ST(k, t, f) set_type(k, t, (int)&o->f - (int)b, types, vals)
int init_types22(O *o, char *name, int type, void *d, void *e)
{
    char types[24];
    int vals[23];
    int ret = 0;

    if (o == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name) == 0) {
        int n = 23;
        O *b;

        b = o;
        switch (type) {
        case 3:
            n = 22;
            break;
        case 4:
            n = 23;
            break;
        }
        switch (type) {
        case 4:
            ST(22, 2, h80);
        case 3:
            ST(0, 2, f32);
            ST(1, 2, f34);
            ST(2, 4, f24);
            ST(3, 4, f16);
            ST(4, 4, f28);
            ST(5, 4, f20);
            ST(6, 2, f36);
            ST(7, 4, f40);
            ST(8, 4, f44);
            ST(9, 2, f48);
            ST(10, 4, f52);
            ST(11, 4, f56);
            ST(12, 4, f60);
            ST(13, 4, f64);
            ST(14, 4, f68);
            ST(15, 4, f72);
            ST(16, 2, f76);
            ST(17, 2, f78);
            ST(18, 2, f82);
            ST(19, 2, f84);
            ST(20, 2, f86);
            ST(21, 2, f88);
            break;
        default:
            ret = 0x302;
        }
        if (ret == 0)
            ret = call_1f750(o, (void *)n, types, vals, e);
    } else
        ret = 0x118;
    return ret;
}
