typedef struct {
    char pad0[28];
    int f28;
} Obj;

extern char *g_name_main __asm__("d_0003eaf8");
extern char *g_name_skip __asm__("d_0003eaf4");
extern char *g_name_table __asm__("d_0003eaf0");

extern int StarRec_PAL_strcmp(const char *a, const char *b);
extern void set_type(int i, int type, int val, char *types, int *vals);
extern int call_1f750(void *a, void *b, void *c, void *d, void *e);
extern int read_table(void *out, unsigned type, unsigned d, int check, void *e);

#define ST(k, t, off) set_type(k, t, (int)((char *)a + off) - (int)b, types, vals)

int init_types76(Obj *a, char *name, int type, int d, void *e)
{
    char types[76];
    int vals[76];
    int tmp;
    int ret = 0;

    if (a == 0 || name == 0 || e == 0)
        ret = 0x101;
    else if (StarRec_PAL_strcmp(name, g_name_main) == 0) {
        int n = 76;
        Obj *b;

        b = a;
        switch (type) {
        case 4:
            n = 71;
            break;
        case 5:
            n = 76;
            break;
        }
        switch (type) {
        case 5:
            ST(71, 2, 172);
            ST(72, 2, 174);
            ST(73, 2, 176);
            ST(74, 2, 178);
            ST(75, 2, 180);
        case 4:
            ST(0, 2, 24);
            set_type(1, 2, -1, types, vals);
            ST(2, 2, 36);
            ST(3, 2, 38);
            ST(4, 2, 40);
            ST(5, 2, 42);
            ST(6, 2, 44);
            ST(7, 2, 46);
            ST(8, 2, 48);
            ST(9, 2, 50);
            ST(10, 2, 52);
            ST(11, 2, 54);
            ST(12, 2, 56);
            ST(13, 2, 58);
            ST(14, 2, 60);
            ST(15, 2, 62);
            ST(16, 2, 64);
            ST(17, 2, 66);
            ST(18, 2, 68);
            ST(19, 2, 70);
            ST(20, 2, 72);
            ST(21, 2, 74);
            ST(22, 2, 76);
            ST(23, 2, 78);
            ST(24, 2, 80);
            ST(25, 2, 82);
            ST(26, 2, 84);
            ST(27, 2, 86);
            ST(28, 2, 88);
            ST(29, 2, 90);
            ST(30, 2, 92);
            ST(31, 2, 94);
            ST(32, 2, 98);
            ST(33, 2, 96);
            ST(34, 2, 100);
            ST(35, 2, 102);
            ST(36, 4, 32);
            ST(37, 2, 104);
            ST(38, 2, 106);
            ST(39, 2, 108);
            ST(40, 2, 110);
            ST(41, 2, 112);
            ST(42, 2, 114);
            ST(43, 2, 116);
            ST(44, 2, 118);
            ST(45, 2, 120);
            ST(46, 2, 122);
            ST(47, 2, 124);
            ST(48, 2, 126);
            ST(49, 2, 128);
            ST(50, 2, 130);
            ST(51, 2, 132);
            ST(52, 2, 134);
            ST(53, 2, 136);
            ST(54, 2, 138);
            ST(55, 2, 140);
            ST(56, 2, 142);
            ST(57, 2, 144);
            ST(58, 2, 146);
            ST(59, 2, 148);
            ST(60, 2, 150);
            ST(61, 2, 152);
            ST(62, 2, 158);
            ST(63, 2, 160);
            ST(64, 2, 162);
            ST(65, 2, 164);
            ST(66, 2, 166);
            ST(67, 2, 168);
            ST(68, 2, 170);
            ST(69, 2, 154);
            ST(70, 2, 156);
            break;
        default:
            ret = 0x302;
        }
        if (ret == 0)
            ret = call_1f750(a, (void *)n, types, vals, e);
    } else if (StarRec_PAL_strcmp(name, g_name_skip) == 0)
        ret = 0x302;
    else if (StarRec_PAL_strcmp(name, g_name_table) == 0) {
        tmp = 0;
        ret = read_table(&tmp, 4, d, 0, e);
        if (ret == 0)
            a->f28 = tmp;
    } else
        ret = 0x118;
    return ret;
}
