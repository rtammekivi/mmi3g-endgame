/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o20_l { char p[20]; int f; };
struct o248_l { char p[248]; int f; };
struct o268_l { char p[268]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o4_l { char p[4]; int f; };
struct o528_l { char p[528]; int f; };
struct o52_l { char p[52]; int f; };
struct o64_l { char p[64]; int f; };
struct o72_l { char p[72]; int f; };
struct o80_l { char p[80]; int f; };
struct o8_l { char p[8]; int f; };
struct s28 { char b[28]; };
int FUN_080b688c();
int FUN_080ba6e8();
int FUN_080baf20();
int FUN_080bcca8();
int FUN_08101650();
int FUN_0810f050();
int FUN_081102a8();
int FUN_08110344();
int FUN_081103f4();
int FUN_08110470();

int Srec_056(int v0, int v4, int v8, int v12) __asm__("FUN_080bac78");

int Srec_056(int v0, int v4, int v8, int v12)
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
    int v56;
    int v60;
    int v64;
    int v68;
    v48 = ((struct o528_l *)v0)->f;
    v52 = ((struct o40_l *)((struct o248_l *)v0)->f)->f;
    v28 = ((struct o64_l *)v52)->f;
    v56 = ((struct o72_l *)v52)->f;
    v32 = ((struct o80_l *)v52)->f;
    v36 = ((struct o52_l *)v52)->f;
    if (v4 >= v36) {
        return -9;
    }
    if (((struct o8_l *)((v4 * 16) + v28))->f <= v8) {
        if (*(int *)((v4 * 16) + v32) >= v8) goto L80bad08;
    }
    return -9;
L80bad08:
    v40 = (v8 - ((struct o8_l *)((v4 * 16) + v28))->f);
    v16 = (((struct o20_l *)(int)((struct s28 *)v56 + v4))->f + (v40 * 8));
    if ((v16 != 0) && (((struct o4_l *)v16)->f != 0)) {
        return -1;
    }
    v20 = FUN_080ba6e8(v0, v4, v12, (int)&v64, (int)&v68);
    if (v20 == 0) {
        v20 = FUN_08110470(v48, v64, v68);
    }
    if (v20 == 0) {
        v20 = FUN_08110344(v48, v16);
    }
    if (v20 == 0) {
        v60 = *(int *)(int)((struct s28 *)v56 + v4);
        if (v60 != 0) {
            v20 = FUN_08101650(v60);
        }
        if (v20 != 0) {
            v20 = -128;
        }
    }
    if (v20 == 0) {
        v20 = FUN_080baf20(v0, v4, v40, v40);
        if ((v20 != 0) && (v20 != -3)) {
            v20 = -128;
        }
    }
    if (v20 != 0) {
        FUN_081103f4(v16);
    } else {
        v44 = (((struct o12_l *)((v4 * 16) + v32))->f + v40);
        *(char *)(((struct o44_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v44) = (*(char *)(((struct o44_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v44) | 2);
        ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 2);
    }
    v24 = FUN_080bcca8(v0, 2, v4);
    if (v24 == -5) {
        v20 = -3;
    } else {
        if (v24 != 0) {
            v20 = -128;
        }
    }
    FUN_081102a8((v0 + 528));
    FUN_0810f050((v0 + 660));
    ((struct o268_l *)v0)->f = (((struct o268_l *)v0)->f | 1);
    FUN_080b688c(v0);
    return v20;
}
