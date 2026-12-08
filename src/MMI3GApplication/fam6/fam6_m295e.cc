/* cflags: -gcc=2.95 -O1 -fno-function-cse -fno-delayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -Isrc/MMI3GApplication/hb */
/* asmtree-syms:  */
int gget() __asm__("FUN_089f75ae");
extern const char s3b4[] __asm__("s_097327c1");
int h1(int, const char *, int) __asm__("FUN_08a459e0");
void h2(int, int) __asm__("FUN_08a4547c");
void h3(int) __asm__("FUN_08a182e0");
void f089ff3b4() __asm__("FUN_089ff3b4");
void f089ff3b4()
{
    int o = gget();
    int r = h1(o, s3b4, *(int *)(o + 0x12d1c));
    h2(o, r);
    h3(o);
}
int k6a4(int) __asm__("FUN_08a1b91c");
void fill6a4(int, int *) __asm__("FUN_08a1bdc0");
void app6a4(int, int *) __asm__("FUN_08a1bde4");
void f089ff6a4(int, int a) __asm__("FUN_089ff6a4");
void f089ff6a4(int, int a)
{
    int buf[48];
    int o = k6a4(gget());
    fill6a4(o, buf);
    buf[46] = a;
    app6a4(o, buf);
}
void f089ff700(int, int a) __asm__("FUN_089ff700");
void f089ff700(int, int a)
{
    int buf[48];
    int o = k6a4(gget());
    fill6a4(o, buf);
    buf[47] = a;
    app6a4(o, buf);
}
void f089ff75c(int, int a) __asm__("FUN_089ff75c");
void f089ff75c(int, int a)
{
    int buf[48];
    int o = k6a4(gget());
    fill6a4(o, buf);
    buf[0] = a;
    app6a4(o, buf);
}
int hc4c4(int *) __asm__("FUN_08a46d14");
int gc4c4(char *, int, int, int, int) __asm__("FUN_089fc424");
int f089fc4c4(char *self) __asm__("FUN_089fc4c4");
int f089fc4c4(char *self)
{
    int *o = *(int **)(self + 0x2ac) + 4;
    return gc4c4(self, o[1], o[2], hc4c4(o), o[3]);
}
