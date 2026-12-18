/* asmtree-cflags: -gcc=3.4 -O0 */
struct o0_l { int f; };
struct o12_l { char p[12]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
int FUN_0804925c();
int FUN_08049a90();
int FUN_08049be0();
int FUN_08049eb8();
int FUN_0804a6ec();

int Srec_132(int v0, int v4, int v8) __asm__("FUN_080c18cc");

int Srec_132(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    v16 = 0;
    v24 = 0;
    v28 = *(int *)((struct o48_l *)v0)->f;
    v36 = (((struct o48_l *)v0)->f + 4);
    v40 = (((struct o48_l *)v0)->f + 8);
    if (*(int *)v36 >= *(int *)v40) {
        v28 = (((struct o0_l *)((struct o48_l *)v0)->f)->f = FUN_0804a6ec(v28, ((*(int *)v40 * 8) + 800)));
        *(int *)v40 = (*(int *)v40 + 100);
        v20 = *(int *)v36;
L80c193c:
        if (*(int *)v40 > v20) {
            *(int *)((v20 * 8) + v28) = 0;
            ((struct o4_l *)((v20 * 8) + v28))->f = 0;
            v20 = (v20 + 1);
            goto L80c193c;
        }
    }
    v32 = ((*(int *)v36 * 8) + v28);
    if (((struct o4_l *)v32)->f == 0) {
        ((struct o4_l *)v32)->f = FUN_08049eb8((((struct o4_l *)v8)->f + 1));
    }
    *(int *)v32 = v4;
    FUN_0804925c(((struct o4_l *)v32)->f, ((struct o12_l *)v8)->f, *(int *)((struct o4_l *)v32)->f);
    v20 = 0;
L80c19bc:
    if (*(int *)v36 > v20) {
        if (((*(int *)((v20 * 8) + v28) == v4) && (*(int *)((struct o4_l *)((v20 * 8) + v28))->f == *(int *)((struct o4_l *)v32)->f)) && (FUN_08049be0(((struct o4_l *)((v20 * 8) + v28))->f, ((struct o4_l *)v32)->f, *(int *)((struct o4_l *)v32)->f) == 0)) {
            v16 = (v20 + 1);
            FUN_08049a90(((struct o4_l *)v32)->f);
            ((struct o4_l *)v32)->f = 0;
            *(int *)v32 = 0;
            v24 = 1;
            goto L80c1a60;
        }
        v20 = (v20 + 1);
        goto L80c19bc;
    }
L80c1a60:
    if (v24 == 0) {
        v16 = (*(int *)v36 = (*(int *)v36 + 1));
    }
    v12 = (-v16);
    return v12;
}
