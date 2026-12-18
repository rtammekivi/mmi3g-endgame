/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o16_l { char p[16]; int f; };
struct o24_l { char p[24]; int f; };
struct o252_l { char p[252]; int f; };
struct o40_l { char p[40]; int f; };
struct o44_l { char p[44]; int f; };
struct o4_l { char p[4]; int f; };
struct o76_l { char p[76]; int f; };
struct o80_l { char p[80]; int f; };
struct s12 { char b[12]; };
int FUN_081040ec();
void Srec_151(int v0, int v4, int v8, int v12, int v36, int v40) __asm__("FUN_080ca884");
void Srec_151(int v0, int v4, int v8, int v12, int v36, int v40)
{
    int v16;
    int v20;
    int v24;
    v16 = ((struct o40_l *)v0)->f;
    *(int *)v40 = -1;
    if (v4 > 1) {
        v24 = *(int *)((char *)(int)((struct s12 *)((struct o76_l *)(*(int *)((struct o40_l *)v0)->f))->f + v4) - 24);
        *(int *)v40 = ((struct o4_l *)((int)((struct s12 *)((struct o76_l *)(*(int *)((struct o40_l *)v0)->f))->f + v4) - 24))->f;
    } else {
        v24 = v4;
    }
    *(int *)v12 = *(int *)(((struct o252_l *)((struct o44_l *)v0)->f)->f + (v24 * 8));
    *(int *)v8 = FUN_081040ec(((struct o40_l *)v0)->f, *(int *)v12);
    if (*(int *)v40 == -1) {
        *(int *)v36 = *(int *)v12;
        return;
    }
    v20 = *(int *)(int)((struct s12 *)((struct o76_l *)v16)->f + (*(int *)v12 - ((struct o16_l *)v16)->f));
    *(int *)v36 = ((*(int *)v40 + ((struct o12_l *)(((struct o80_l *)v16)->f + (v20 * 16)))->f) + (((struct o24_l *)v16)->f - ((struct o16_l *)v16)->f));
}
