/* asmtree-cflags: -gcc=3.4 -O0 */
struct o124_l { char p[124]; int f; };
struct o128_l { char p[128]; int f; };
struct o12_l { char p[12]; int f; };
struct o140_l { char p[140]; int f; };
struct o16_l { char p[16]; int f; };
struct o20_l { char p[20]; int f; };
struct o216_l { char p[216]; int f; };
struct o248_l { char p[248]; int f; };
struct o24_l { char p[24]; int f; };
struct o4540_l { char p[4540]; int f; };
struct o4_l { char p[4]; int f; };
struct o608_l { char p[608]; int f; };
struct o612_l { char p[612]; int f; };
struct o676_l { char p[676]; int f; };
struct o68_l { char p[68]; int f; };
struct o692_l { char p[692]; int f; };
struct o72_l { char p[72]; int f; };
struct o8_l { char p[8]; int f; };
int FUN_080b688c();
int FUN_080b68f4();
struct o40_l { char p[40]; int f; };
int FUN_08103f58();

int Srec_076(int v0) __asm__("FUN_080beca8");

int Srec_076(int v0)
{
    int v4;
    int v8;
    v4 = (v0 + 680);
    v8 = ((struct o216_l *)v0)->f;
    if (((struct o608_l *)v0)->f == 0) {
        if (((struct o612_l *)v0)->f == 1) {
            if (((struct o4540_l *)((struct o248_l *)v0)->f)->f != 0) {
                *(int *)v4 = 5;
                goto L80bed24;
            }
            *(int *)v4 = 1;
        } else {
            if (((struct o124_l *)v8)->f != 0) {
                *(int *)v4 = 3;
                FUN_080b68f4(v0);
                goto L80bed24;
            }
            *(int *)v4 = 0;
        }
L80bed24:
        ((struct o24_l *)v4)->f = 0;
    } else {
        if (((struct o676_l *)v0)->f != 0) {
            *(int *)v4 = 4;
        } else {
            *(int *)v4 = 2;
        }
        ((struct o4_l *)v4)->f = (((struct o68_l *)v8)->f * ((struct o12_l *)v0)->f);
        ((struct o8_l *)v4)->f = (((struct o72_l *)v8)->f * ((struct o12_l *)v0)->f);
        ((struct o16_l *)v4)->f = ((struct o128_l *)v8)->f;
        ((struct o20_l *)v4)->f = ((struct o140_l *)v8)->f;
        if (((struct o692_l *)v0)->f == 0) {
            ((struct o692_l *)v0)->f = (((struct o692_l *)v0)->f + 1);
        }
        ((struct o24_l *)v4)->f = (((struct o248_l *)v0)->f + 80);
    }
    if ((unsigned)(*(int *)v4 + -2) <= (unsigned)2) {
        FUN_080b688c(v0);
    }
    return v4;
}

void Srec_077(int v0, int v4) __asm__("FUN_080bedf0");

void Srec_077(int v0, int v4)
{
    FUN_08103f58(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
}
