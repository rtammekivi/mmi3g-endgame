/* asmtree-cflags: -gcc=3.4 -O0 */
struct o16_l { char p[16]; int f; };
struct o24_l { char p[24]; int f; };
struct o28_l { char p[28]; int f; };
struct o32_l { char p[32]; int f; };
struct o36_l { char p[36]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
struct s20 { char b[20]; };
int FUN_080c383c();

void Srec_136(int v0, int v4, int v8, int v12, int v56) __asm__("FUN_080c3b7c");

void Srec_136(int v0, int v4, int v8, int v12, int v56)
{
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    int v36;
    int v40;
    int v44;
    v20 = ((struct o40_l *)v0)->f;
    v24 = ((struct o48_l *)v20)->f;
    v28 = ((struct o44_l *)v0)->f;
    v32 = ((struct o24_l *)(v28 + 188))->f;
    v36 = ((struct o32_l *)(v28 + 188))->f;
    v40 = ((struct o16_l *)(v28 + 252))->f;
    v44 = ((struct o36_l *)(v28 + 252))->f;
    if (v8 > 1) {
        FUN_080c383c(v0, v4, v44, v24, ((struct o4_l *)((v8 * 8) + v40))->f, ((struct o4_l *)(((v8 * 8) + v40) + 8))->f, ((struct o36_l *)(v0 + 4604))->f, v12, v56);
        return;
    }
    if (v8 == 1) {
        v16 = 0;
L80c3c28:
        if (((struct o28_l *)(v28 + 188))->f > v16) {
            FUN_080c383c(v0, v4, v44, v24, ((struct o16_l *)(int)((struct s20 *)v32 + *(int *)(int)((int *)v36 + v16)))->f, ((struct o16_l *)((int)((struct s20 *)v32 + *(int *)(int)((int *)v36 + v16)) + 20))->f, ((struct o36_l *)(v0 + 4604))->f, v12, v56);
            v16 = (v16 + 1);
            goto L80c3c28;
        }
    }
}
