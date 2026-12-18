/* asmtree-cflags: -gcc=3.4 -O0 */
struct o0_l { int f; };
struct o12_l { char p[12]; int f; };
struct o8_l { char p[8]; int f; };
extern char s_0816108c[];
extern char s_081610a8[];
extern char s_081610bc[];
int FUN_08047c7c();
int FUN_08048168();
int FUN_08048edc();
int FUN_08049454();
int FUN_0804a628();
int FUN_0804af74();
int FUN_0810cfac();
int FUN_0810cfdc();

int Srec_003(int v0, int v4, int v8) __asm__("FUN_080b33a8");

int Srec_003(int v0, int v4, int v8)
{
    int v12;
    char v16[264];
    v12 = *(int *)v8;
    if (v12 != 0) {
        FUN_08048edc(*(int *)v12);
        FUN_0810cfac((v12 + 4));
        FUN_08049454(*(int *)v8);
        *(int *)v8 = 0;
    }
    if (*(char *)v4 != 0) {
        v12 = FUN_08048168(1, 16);
        if (v12 == 0) {
            FUN_0804a628((v0 + 824), (int)s_0816108c);
            return 9;
        }
        *(int *)v8 = v12;
        FUN_0804a628((int)&v16, v4);
        ((struct o0_l *)v12)->f = FUN_0804af74((int)&v16, 135663780);
        if (*(int *)v12 == 0) {
            FUN_0804a628((v0 + 824), (int)s_081610a8);
            FUN_08047c7c((v0 + 824), v4);
            FUN_08047c7c((v0 + 824), (int)s_081610bc);
            FUN_08049454(*(int *)v8);
            *(int *)v8 = 0;
            return 21;
        }
        ((struct o12_l *)v12)->f = v4;
        if (FUN_0810cfdc(1024, (v12 + 4)) != 0) {
            FUN_08048edc(*(int *)v12);
            FUN_08049454(*(int *)v8);
            *(int *)v8 = 0;
            FUN_0804a628((v0 + 824), (int)s_0816108c);
            return 9;
        }
        ((struct o8_l *)v12)->f = 0;
    }
    return 0;
}
