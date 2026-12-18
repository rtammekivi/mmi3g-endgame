/* asmtree-cflags: -gcc=3.4 -O0 */
struct o120_l { char p[120]; int f; };
struct o216_l { char p[216]; int f; };
struct o248_l { char p[248]; int f; };
struct o80_l { char p[80]; int f; };
struct o84_l { char p[84]; int f; };
struct o96_l { char p[96]; int f; };
extern char s_08161564[];
int FUN_08048248();
int FUN_0804acf0();
int FUN_080b2742();
int FUN_080b7958();
int FUN_080bedf0();
int FUN_080bffd8();
int FUN_080c645c();

int Srec_052(int v0, int v4, int v8, int v12, int v64) __asm__("FUN_080b98fc");

int Srec_052(int v0, int v4, int v8, int v12, int v64)
{
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    int v44;
    int v48;
    int v52;
    v16 = 0;
    v24 = 2500000;
    v16 = FUN_080c645c(((struct o248_l *)v0)->f, 2);
    FUN_080b2742(((struct o216_l *)v0)->f);
    if (v16 == 0) {
        v16 = FUN_080b7958(v0, 4);
    }
    v20 = 0;
L80b994e:
    if (v20 < v12) {
        *(int *)(int)((int *)v4 + v20) = 2500000;
        v20 = (v20 + 1);
        goto L80b994e;
    }
    if (v16 == 0) {
        v28 = 0;
L80b9978:
        if (((struct o80_l *)((struct o248_l *)v0)->f)->f <= v28) goto L80b9afc;
        v32 = 0;
        v36 = 1;
L80b9996:
        if ((v36 == 1) && (*(int *)(int)((int *)((struct o84_l *)((struct o248_l *)v0)->f)->f + v28) > v32)) {
            v36 = FUN_080bffd8(v0, *(int *)(int)((int *)(*(int *)(int)((int *)((struct o96_l *)((struct o248_l *)v0)->f)->f + v28)) + v32));
            v32 = (v32 + 1);
            goto L80b9996;
        }
        v32 = (v32 + -1);
        v44 = 0;
        v48 = FUN_080bedf0(v0, *(int *)(int)((int *)(*(int *)(int)((int *)((struct o96_l *)((struct o248_l *)v0)->f)->f + v28)) + v32));
        if (FUN_08048248(v48, (int)s_08161564, 12) == 0) {
            v52 = (v48 + 12);
            v40 = FUN_0804acf0(v52);
            v40 = (v40 - v64);
            if (((v40 >= 0) && (v40 < v12)) && (*(int *)(int)((int *)v4 + v40) > *(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v28))) {
                *(int *)(int)((int *)v4 + v40) = *(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v28);
                if (*(int *)(int)((int *)v4 + v40) < v24) {
                    v24 = *(int *)(int)((int *)v4 + v40);
                }
            }
        }
        v28 = (v28 + 1);
        goto L80b9978;
    }
L80b9afc:
    *(int *)v8 = v24;
    return v16;
}
