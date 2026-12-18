/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1116_l { char p[1116]; int f; };
struct o1120_l { char p[1120]; int f; };
struct o1128_l { char p[1128]; int f; };
struct o1132_l { char p[1132]; int f; };
struct o1136_l { char p[1136]; int f; };
struct o1140_l { char p[1140]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o576_l { char p[576]; int f; };
struct o72_l { char p[72]; int f; };
struct s28 { char b[28]; };
int FUN_0804948c();
int FUN_080bb1f4();
int FUN_081034c0();

int Srec_061(int v0, int v4, int v8, int v12) __asm__("FUN_080bb2fc");

int Srec_061(int v0, int v4, int v8, int v12)
{
    int v16;
    int v20;
    int v24;
    v20 = -30000;
    v24 = 0;
    switch ((unsigned)v4) {
    case 0:
    case 2:
        v16 = ((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
        if (v4 == 0) {
            if (*(int *)(int)((struct s28 *)v16 + v8) != 0) {
                return -10;
            }
            v24 = FUN_081034c0(((struct o40_l *)((struct o248_l *)v0)->f)->f, v8, v12);
            if (v24 == 0) {
                ((struct o576_l *)v0)->f = v12;
            }
            ((struct o1116_l *)v0)->f = 0;
            ((struct o1120_l *)v0)->f = 100;
        }
        if ((v4 == 2) && (*(int *)(int)((struct s28 *)v16 + v8) == 0)) {
            ((struct o1116_l *)v0)->f = 0;
            ((struct o1120_l *)v0)->f = 100;
        }
    case 1:
        ((struct o1128_l *)v0)->f = 1024;
        ((struct o1132_l *)v0)->f = FUN_0804948c((((struct o1128_l *)v0)->f << 2));
        ((struct o1136_l *)v0)->f = FUN_0804948c((((struct o1128_l *)v0)->f * 2));
        ((struct o1140_l *)v0)->f = FUN_0804948c(((struct o1128_l *)v0)->f);
        if ((((((struct o1132_l *)v0)->f == 0) || (((struct o1136_l *)v0)->f == 0)) || (((struct o1140_l *)v0)->f == 0)) || (!(v24 >= 0))) {
            FUN_080bb1f4(v0);
            v20 = -5;
            break;
        }
        v20 = 0;
    }
    return v20;
}
