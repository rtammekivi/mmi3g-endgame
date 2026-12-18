/* asmtree-cflags: -gcc=3.4 -O0 */
extern char s_08161550[];
int FUN_0804b1dc();
int FUN_080b3308();
struct o1_B { char p[1]; unsigned char f; };
struct o244_l { char p[244]; int f; };
struct o2_B { char p[2]; unsigned char f; };
struct o4_l { char p[4]; int f; };
struct o552_l { char p[552]; int f; };
struct o592_l { char p[592]; int f; };
struct o8_l { char p[8]; int f; };
extern char s_08161558[];
int FUN_0804ad98();
int FUN_080b3358();
int FUN_080b8daa();
int FUN_080b93a0();
int FUN_080cc048();
int FUN_080cc0ee();
int FUN_080cc120();
struct o12_l { char p[12]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o64_l { char p[64]; int f; };
struct o80_l { char p[80]; int f; };
int FUN_080c118c();
struct o72_l { char p[72]; int f; };
struct s28 { char b[28]; };
int FUN_080baf20();
int FUN_080c6284();
int FUN_081014a0();
int FUN_08102262();

int Srec_048(int v0, int v4, int v8, int v12) __asm__("FUN_080b93a0");

int Srec_048(int v0, int v4, int v8, int v12)
{
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    v16 = 66051;
    v20 = 50462976;
    v40 = 0;
    if (FUN_0804b1dc(v0, v4, 4) != 0) {
        v40 = -1;
    }
    if ((v40 == 0) && (FUN_0804b1dc((v0 + 4), (v4 + 4), 4) > 0)) {
        v40 = -2;
    }
    if ((v40 == 0) && (FUN_0804b1dc((v0 + 8), (int)s_08161550, 4) != 0)) {
        v40 = -3;
    }
    if (v40 == 0) {
        if (FUN_0804b1dc((v0 + 12), (int)&v16, 4) == 0) {
            *(int *)v12 = 1;
            goto L80b9464;
        }
        if (FUN_0804b1dc((v0 + 12), (int)&v20, 4) == 0) {
            *(int *)v12 = 0;
            goto L80b9464;
        }
        v40 = -3;
    }
L80b9464:
    if (v40 == 0) {
        v36 = FUN_080b3308((v0 + 16));
        *(int *)v8 = v36;
        if (v36 != 0) {
            v24 = FUN_080b3308((v0 + 20));
            v28 = 0;
            v0 = (v0 + 24);
            v32 = 0;
L80b94a0:
            if (v32 < v36) {
                v28 = ((int)(unsigned char)*(char *)(v0 + v32) + v28);
                v32 = (v32 + 1);
                goto L80b94a0;
            }
            if (v24 != v28) {
                v40 = -3;
            }
        }
    }
    return v40;
}

int Srec_049(int v0, int v4, int v8) __asm__("FUN_080b94f4");

int Srec_049(int v0, int v4, int v8)
{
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
    int v52;
    v12 = ((struct o244_l *)v0)->f;
    if (FUN_080b8daa(v0) == 0) {
        FUN_080cc120(v12, v4);
    }
    if (v8 == 0) {
        return 0;
    }
    v48 = FUN_080b93a0(v8, (int)s_08161558, (int)&v24, (int)&v52);
    if (v48 != 0) {
        return v48;
    }
    if (v24 == 0) {
        return 0;
    }
    if (v52 != 1) {
        return -3;
    }
    v8 = (v8 + 24);
    v36 = FUN_080b3308((v8 + 8));
    if (((struct o552_l *)v0)->f != v36) {
        return -4;
    }
    v20 = *(unsigned char *)v8;
    v40 = ((struct o1_B *)v8)->f;
    v44 = ((struct o2_B *)v8)->f;
    v28 = FUN_080b3358((v8 + 4));
    v32 = FUN_080b3358((v8 + 6));
    if (v44 != 1) {
        return -3;
    }
    if (FUN_080b8daa(v0) != 0) goto L80b96b8;
    if (v40 == 1) {
        return -3;
    }
    v16 = FUN_080cc048(v12, v4);
    if (v16 == 0) {
        return -5;
    }
    v8 = (v8 + v20);
    FUN_0804ad98(*(int *)v16, v8, (v28 << 2));
    v8 = (int)((int *)v8 + v28);
    FUN_0804ad98(((struct o4_l *)v16)->f, v8, (v28 << 2));
    v8 = (int)((int *)v8 + v28);
    FUN_0804ad98(((struct o8_l *)v16)->f, v8, ((v32 * v28) << 2));
    FUN_080cc0ee(v12, v16);
    goto L80b9724;
L80b96b8:
    if (v40 == 0) {
        return -3;
    }
    v8 = (v8 + v20);
    FUN_0804ad98(((struct o4_l *)((struct o592_l *)v0)->f)->f, v8, (v28 << 2));
    v8 = (int)((int *)v8 + v28);
    v8 = (int)((int *)v8 + v28);
    FUN_0804ad98(((struct o8_l *)((struct o592_l *)v0)->f)->f, v8, ((v28 * v32) << 2));
L80b9724:
    return 0;
}

int Srec_050(int v0, int v4, int v8) __asm__("FUN_080b9748");

int Srec_050(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    int v24;
    v12 = ((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    v16 = ((struct o80_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    if (((struct o8_l *)((v4 * 16) + v12))->f <= v8) {
        if (*(int *)((v4 * 16) + v16) > v8) goto L80b97aa;
    }
    v24 = -7;
    goto L80b97fc;
L80b97aa:
    v20 = ((v8 - ((struct o8_l *)((v4 * 16) + v12))->f) + ((struct o12_l *)((v4 * 16) + v16))->f);
    if (FUN_080c118c(*(unsigned char *)(((struct o44_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v20)) != 0) {
        v24 = -10;
    } else {
        v24 = -12;
    }
L80b97fc:
    return v24;
}

int Srec_051(int v0, int v4, int v8, int v12) __asm__("FUN_080b9814");

int Srec_051(int v0, int v4, int v8, int v12)
{
    int v16;
    v16 = 0;
    v16 = FUN_080baf20(v0, v4, v8, v12);
    if (v16 != 0) {
        if (v16 == -3) {
            v16 = -5;
            goto L80b9856;
        }
        v16 = -30000;
    }
L80b9856:
    if ((v16 == 0) && (*(int *)(int)((struct s28 *)((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v4) != 0)) {
        v16 = FUN_081014a0(*(int *)(int)((struct s28 *)((struct o72_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v4));
    }
    if (v16 == 0) {
        FUN_08102262(((struct o40_l *)((struct o248_l *)v0)->f)->f, 1);
        v16 = FUN_080c6284((v0 + 272), ((struct o248_l *)v0)->f);
    }
    return v16;
}
