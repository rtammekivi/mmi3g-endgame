/* asmtree-cflags: -gcc=3.4 -O0 */
struct o40_l { char p[40]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
struct o76_l { char p[76]; int f; };
struct o8_l { char p[8]; int f; };
struct s12 { char b[12]; };
int FUN_080496d8();

int Srec_130(int v0, int v4) __asm__("FUN_080c1610");

int Srec_130(int v0, int v4)
{
    int v8;
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    v12 = ((struct o76_l *)(*(int *)((struct o40_l *)v4)->f))->f;
    v28 = 0;
    if (v0 >= 0) {
        return v0;
    }
    v0 = (v0 * -1);
    v8 = ((*(int *)((struct o48_l *)v4)->f + (v0 * 8)) + -8);
    v16 = *(int *)v8;
    v20 = ((struct o4_l *)((struct o4_l *)v8)->f)->f;
    v24 = ((struct o4_l *)v8)->f;
L80c166a:
    if ((FUN_080496d8(v24, v28) == 0) && ((unsigned)v28 < (unsigned)v20)) {
        v28 = (v28 + 1);
        v16 = ((struct o8_l *)(int)((struct s12 *)v12 + v16))->f;
        goto L80c166a;
    }
    if ((unsigned)v28 < (unsigned)v20) {
        return v16;
    }
    return 0;
}
