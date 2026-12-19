/* asmtree-cflags: -gcc=3.4 -Os -fno-strict-aliasing -fdelayed-branch -fno-optimize-sibling-calls -fno-rerun-cse-after-loop */
#define F(p, o, t) (*(t *)((char *)(p) + (o)))
extern char d_09a31390[];
extern char d_09cdc2cc[];
extern char s_0951aca0[];
int FUN_0807d6fc();
int FUN_0844081c();
void FUN_08077774_v() __asm__("FUN_08077774");
void FUN_0807970c_v() __asm__("FUN_0807970c");
void FUN_08079758_v() __asm__("FUN_08079758");
void FUN_08079ddc_v() __asm__("FUN_08079ddc");
void FUN_0807a1cc_v() __asm__("FUN_0807a1cc");
void FUN_08441060_v() __asm__("FUN_08441060");

void f_084410cc(void *a0, void *a1) __asm__("FUN_084410cc");
void f_084410cc(void *a0, void *a1)
{
    int fr[2];
    FUN_08079758_v((int)fr, (int)d_09cdc2cc);
    F((int)fr, 4, int) = (int)d_09a31390;
    FUN_0807d6fc(a1, ((int)fr + 4));
    FUN_08079ddc_v((int)fr, (int)s_0951aca0, 148, F(a1, 16, int), (F((int)fr, 4, int) + 17));
    if ((F(a1, 16, int) == 148))
        goto L2;
    FUN_0807a1cc_v(a1);
    FUN_08441060_v(a0, a1, 148);
    F(a0, 420, int) = 1;
L2:
    FUN_0844081c(a0, a1);
    FUN_08077774_v(((int)fr + 4));
    FUN_0807970c_v((int)fr);
}
