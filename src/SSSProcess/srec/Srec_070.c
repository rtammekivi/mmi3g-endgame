/* asmtree-cflags: -gcc=3.4 -O0 */
struct o228_l { char p[228]; int f; };
struct o248_l { char p[248]; int f; };
struct o24_l { char p[24]; int f; };
struct o268_l { char p[268]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o576_l { char p[576]; int f; };
struct o72_l { char p[72]; int f; };
struct s28 { char b[28]; };
int FUN_080bb1f4();
int FUN_08100e08();
int FUN_081014a0();

int Srec_070(int v0, int v4, int v8) __asm__("FUN_080bcca8");

int Srec_070(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    v16 = 0;
    v12 = ((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    switch (v4) {
    case 2:
        v20 = ((struct o228_l *)((struct o44_l *)((struct o248_l *)v0)->f)->f)->f;
        FUN_08100e08(v12, v20);
        ((struct o24_l *)(int)((struct s28 *)v12 + v20))->f = 0;
    case 0:
        if (*(int *)(int)((struct s28 *)v12 + v8) != 0) {
            v16 = FUN_081014a0(*(int *)(int)((struct s28 *)v12 + v8));
        }
        if (v4 == 0) {
            ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 4);
            ((struct o576_l *)v0)->f = 0;
        } else {
            ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 2);
        }
        FUN_080bb1f4(v0);
    }
    switch (v16) {
    case 0:
        v16 = 0;
        break;
    case 52240:
        v16 = -5;
        break;
    default:
        v16 = -30000;
    }
    return v16;
}
