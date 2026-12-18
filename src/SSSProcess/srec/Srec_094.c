/* asmtree-cflags: -gcc=3.4 -O0 */
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o52_l { char p[52]; int f; };
struct o56_l { char p[56]; int f; };
struct o60_l { char p[60]; int f; };
struct o64_l { char p[64]; int f; };
struct o80_l { char p[80]; int f; };
int FUN_08103eb8();

int Srec_094(int v0, int v4) __asm__("FUN_080bfb9c");

int Srec_094(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    FUN_08103eb8(((struct o40_l *)((struct o248_l *)v0)->f)->f, v4, (int)&v12, (int)&v8);
    if (v12 < 0) {
        return -1;
    }
    v20 = ((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    v24 = ((struct o80_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    v28 = *(int *)((v12 * 16) + v20);
    v16 = ((((struct o52_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + ((struct o56_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f) + ((struct o60_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f);
    v32 = 0;
L80bfc36:
    if (v12 < v16) {
        if (*(int *)((v12 * 16) + v20) != v28) goto L80bfc74;
        v32 = (v32 + *(int *)((v12 * 16) + v24));
        v12 = (v12 + 1);
        goto L80bfc36;
    }
L80bfc74:
    return v32;
}
