/* asmtree-cflags: -gcc=3.4 -O0 */
struct o12_l { char p[12]; int f; };
struct o20_l { char p[20]; int f; };
struct o48_l { char p[48]; int f; };
struct o4_l { char p[4]; int f; };
struct o8_l { char p[8]; int f; };
int FUN_08048440();
int FUN_080496d8();
int FUN_08049eb8();
int FUN_0804a6ec();

void Srec_131(int v0, int v4, int v8) __asm__("FUN_080c16c4");

void Srec_131(int v0, int v4, int v8)
{
    int v12;
    int v16;
    int v20;
    int v24;
    int v28;
    int v32;
    v16 = ((struct o12_l *)((struct o48_l *)v0)->f)->f;
    v20 = (((struct o48_l *)v0)->f + 16);
    v24 = (((struct o48_l *)v0)->f + 24);
    v28 = ((struct o20_l *)((struct o48_l *)v0)->f)->f;
    v32 = (((struct o48_l *)v0)->f + 28);
    if (*(int *)v20 >= *(int *)v24) {
        v16 = (((struct o12_l *)((struct o48_l *)v0)->f)->f = FUN_0804a6ec(v16, ((*(int *)v24 * 16) + 1600)));
        *(int *)v24 = (*(int *)v24 + 100);
    }
    v12 = 0;
L80c173a:
    if (*(int *)v20 <= v12) goto L80c1804;
    if (*(int *)((v12 * 16) + v16) == v8) {
        if (FUN_080496d8(((struct o12_l *)((v12 * 16) + v16))->f, v4) == 0) {
            FUN_08048440(((struct o12_l *)((v12 * 16) + v16))->f, v4);
            ((struct o4_l *)(((v12 * 16) + v16)))->f = ((struct o4_l *)((v12 * 16) + v16))->f < v4 ? v4 : 1;
            ((struct o8_l *)((v12 * 16) + v16))->f = (((struct o8_l *)((v12 * 16) + v16))->f + 1);
        }
        return;
    }
    v12 = (v12 + 1);
    goto L80c173a;
L80c1804:
    v12 = (*(int *)v20)++;
    *(int *)((v12 * 16) + v16) = v8;
    if (*(int *)v32 < v12) {
        ((struct o12_l *)((v12 * 16) + v16))->f = FUN_08049eb8(v28);
        *(int *)v32 = v12;
    }
    if (FUN_080496d8(((struct o12_l *)((v12 * 16) + v16))->f, v4) == 0) {
        FUN_08048440(((struct o12_l *)((v12 * 16) + v16))->f, v4);
        ((struct o8_l *)((v12 * 16) + v16))->f = (((struct o8_l *)((v12 * 16) + v16))->f + 1);
    }
    ((struct o4_l *)((v12 * 16) + v16))->f = v4;
}
