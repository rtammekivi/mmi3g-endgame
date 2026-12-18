/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1180_l { char p[1180]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o64_l { char p[64]; int f; };
struct o68_l { char p[68]; int f; };
extern char s_08161708[];
int FUN_08049ca4();
int FUN_080bf600();
int FUN_080bf988();
struct o52_l { char p[52]; int f; };
struct o56_l { char p[56]; int f; };
int FUN_080bf9c4();

int Srec_092(int v0) __asm__("FUN_080bfa10");

int Srec_092(int v0)
{
    int v4;
    int v8;
    int v12;
    int v16;
    v4 = (((struct o1180_l *)v0)->f + 12);
    v16 = ((struct o68_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
    if (((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f != 0) {
        v12 = *(int *)((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f;
        v16 = (((struct o68_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + v12);
        if (FUN_08049ca4(v16, (int)s_08161708) == 0) {
            v12 = *(int *)(((struct o64_l *)((struct o40_l *)((struct o248_l *)v0)->f)->f)->f + 16);
            v16 = (v16 + v12);
        }
    }
    v8 = FUN_080bf600(v16, FUN_080bf988(v0), v4);
    if (v8 == 0) {
        return *(int *)v4;
    }
    return 0;
}

int Srec_093(int v0) __asm__("FUN_080bfaf0");

int Srec_093(int v0)
{
    int v4;
    int v8;
    int v12;
    int v16;
    int v20;
    v4 = 0;
    v8 = ((struct o40_l *)((struct o248_l *)v0)->f)->f;
    if (((((struct o56_l *)v8)->f > 0) && (((struct o64_l *)v8)->f != 0)) && (((struct o68_l *)v8)->f != 0)) {
        v12 = (((struct o1180_l *)v0)->f + 8);
        v16 = *(int *)(((struct o64_l *)v8)->f + (((struct o52_l *)v8)->f * 16));
        v20 = FUN_080bf600((((struct o68_l *)v8)->f + v16), FUN_080bf9c4(v0), v12);
        if (v20 == 0) {
            v4 = *(int *)v12;
        }
    }
    return v4;
}
