/* asmtree-cflags: -gcc=3.4 -O0 */
struct o1180_l { char p[1180]; int f; };
struct o16_l { char p[16]; int f; };
extern char s_08161730[];
int FUN_08047c7c();
int FUN_0804a628();
int FUN_0804a6ec();
int FUN_080bfc8c();
int FUN_080bfd5c();

int Srec_GetEnrolledPatternList(int v0, int v4, int v8, int v12) __asm__("FUN_080bfe90");

int Srec_GetEnrolledPatternList(int v0, int v4, int v8, int v12)
{
    char v16[28] = "Srec_GetEnrolledPatternList";
    int v44;
    int v48;
    int v52;
    int v56;
    v44 = FUN_080bfd5c(v0, v4);
    if (v44 >= 0) {
        v56 = 0;
    } else {
        v56 = -1;
    }
    v48 = v56;
    FUN_0804a628((v0 + 824), 135663908);
    if (v44 > 0) {
        v52 = FUN_0804a6ec(((struct o16_l *)((struct o1180_l *)v0)->f)->f, (v44 << 2));
        if (v52 == 0) {
            FUN_08047c7c(FUN_0804a628((v0 + 824), (int)&v16), (int)s_08161730);
            v48 = -2;
            goto L80bff82;
        }
        FUN_080bfc8c(v0, v4, v52);
        *(int *)v12 = v44;
        *(int *)v8 = (((struct o16_l *)((struct o1180_l *)v0)->f)->f = v52);
    } else {
        if (v44 == 0) {
            *(int *)v12 = v44;
            *(int *)v8 = 0;
        }
    }
L80bff82:
    return v48;
}
