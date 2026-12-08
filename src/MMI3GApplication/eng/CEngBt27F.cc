/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vt089008f0[] __asm__("d_096ba318");
extern const char name089008f0[] __asm__("s_096bb2d0");
extern const long long ll089008f0 __asm__("d_09d0ad54");
extern const int tab089008f0[] __asm__("s_096bc688");
void a089008f0(char *) __asm__("FUN_08075388");
void b089008f0(char *, const char *, int) __asm__("FUN_08c77d14");
int c089008f0(char *) __asm__("FUN_089007d4");


void f089008f0(char *self, char *arg) __asm__("FUN_089008f0");
void f089008f0(char *self, char *arg)
{
    a089008f0(self);
    *(char **)(self + 20) = arg;
    *(char **)self = vt089008f0;
    int z;
    *(int *)(self + 24) = 0;
    *(int *)(self + 28) = 0;
    b089008f0(self + 32, name089008f0, 1);
    char *p = self + 72;
    ((int *)p)[0] = ((const int *)&ll089008f0)[0];
    ((int *)p)[1] = ((const int *)&ll089008f0)[1];
    p -= 8;
    char *o = *(char **)(self + 20);
    ((int *)p)[4] = tab089008f0[0];
    ((int *)p)[5] = tab089008f0[2];
    ((int *)p)[6] = tab089008f0[4];
    ((int *)p)[7] = tab089008f0[6];
    char *vt = *(char **)o;
    z = 0;
    (*(void (**)(char *, int *))(vt + 16))(o, &z);
    *(int *)(self + 28) = c089008f0(self);
}
