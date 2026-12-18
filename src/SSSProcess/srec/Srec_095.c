/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o248_l { char p[248]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o80_l { char p[80]; int f; };
int FUN_080c118c();
int FUN_08103eb8();

int Srec_095(int v0, int v4, int v8) __asm__("FUN_080bfc8c");

int Srec_095(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    v16 = -1;
    v20 = -1;
    v24 = ((struct o40_l *)((struct o248_l *)v0)->f)->f;
    v28 = ((struct o44_l *)v24)->f;
    FUN_08103eb8(v24, v4, (int)&v16, (int)&v12);
    if (v16 >= 0) {
        v20 = 0;
        v32 = 0;
L80bfcda:
        if (*(int *)(((struct o80_l *)v24)->f + (v16 * 16)) > v32) {
            if (FUN_080c118c(*(unsigned char *)((((struct o12_l *)(((struct o80_l *)v24)->f + (v16 * 16)))->f + v32) + v28)) != 0) {
                if (v8 != 0) {
                    *(int *)v8 = v32;
                    v8 = (v8 + 4);
                }
                v20 = (v20 + 1);
            }
            v32 = (v32 + 1);
            goto L80bfcda;
        }
    }
    return v20;
}
