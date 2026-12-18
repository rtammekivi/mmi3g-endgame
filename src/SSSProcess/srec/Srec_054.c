/* asmtree-cflags: -gcc=3.4 -O0 */
struct o120_l { char p[120]; int f; };
struct o216_l { char p[216]; int f; };
struct o248_l { char p[248]; int f; };
struct o32_l { char p[32]; int f; };
struct o36_l { char p[36]; int f; };
struct o40_l { char p[40]; int f; };
struct o528_l { char p[528]; int f; };
struct o80_l { char p[80]; int f; };
struct o84_l { char p[84]; int f; };
struct o96_l { char p[96]; int f; };
extern char s_08161574[];
int FUN_08047cb4();
int FUN_08048248();
int FUN_0804acf0();
int FUN_080b2742();
int FUN_080b7958();
int FUN_080bedf0();
int FUN_080bffd8();
int FUN_080c6284();
int FUN_080c645c();
int FUN_08102262();
int FUN_0810430a();

int Srec_054(int v0, int v4) __asm__("FUN_080ba434");

int Srec_054(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    int v44;
    int v48;
    v8 = ((struct o528_l *)v0)->f;
    v12 = -1;
    v16 = 0;
    FUN_08102262(((struct o40_l *)((struct o248_l *)v0)->f)->f, 1);
    v16 = FUN_080c6284((v0 + 272), ((struct o248_l *)v0)->f);
    if (v16 == 0) {
        v16 = FUN_080c645c(((struct o248_l *)v0)->f, 2);
    }
    FUN_080b2742(((struct o216_l *)v0)->f);
    if (v16 == 0) {
        v16 = FUN_080b7958(v0, 4);
    }
    if (v16 == 0) {
        v20 = 0;
L80ba4c8:
        if (((struct o80_l *)((struct o248_l *)v0)->f)->f <= v20) goto L80ba6d8;
        v24 = 0;
        v28 = 1;
L80ba4e6:
        if ((v28 == 1) && (*(int *)(int)((int *)((struct o84_l *)((struct o248_l *)v0)->f)->f + v20) > v24)) {
            v28 = FUN_080bffd8(v0, *(int *)(int)((int *)(*(int *)(int)((int *)((struct o96_l *)((struct o248_l *)v0)->f)->f + v20)) + v24));
            v24 = (v24 + 1);
            goto L80ba4e6;
        }
        v24 = (v24 + -1);
        if (v28 == 1) {
            if (*(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v20) < ((struct o40_l *)(*(int *)((struct o528_l *)v0)->f))->f) {
                ((struct o40_l *)(*(int *)((struct o528_l *)v0)->f))->f = *(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v20);
            }
        } else {
            v32 = 0;
            v40 = FUN_080bedf0(v0, *(int *)(int)((int *)(*(int *)(int)((int *)((struct o96_l *)((struct o248_l *)v0)->f)->f + v20)) + v24));
            if ((FUN_08048248(v40, (int)s_08161574, 6) == 0) && (v12 == -1)) {
                v48 = FUN_0810430a(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4);
                v36 = FUN_08047cb4(v48);
                if (FUN_08048248(v40, v48, v36) == 0) {
                    v44 = ((v40 + v36) + 1);
                    v12 = FUN_0804acf0(v44);
                }
            }
            if ((((struct o32_l *)(*(int *)v8))->f == 2500000) && (*(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v20) < ((struct o32_l *)(*(int *)v8))->f)) {
                ((struct o32_l *)(*(int *)v8))->f = *(int *)(int)((int *)((struct o120_l *)((struct o248_l *)v0)->f)->f + v20);
                ((struct o36_l *)(*(int *)v8))->f = v12;
            }
        }
        v20 = (v20 + 1);
        goto L80ba4c8;
    }
L80ba6d8:
    return v16;
}
