/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */

char *mk0913e288(char *, int) __asm__("FUN_0913e000");
int str0913e288(char *, const void *) __asm__("FUN_080641d0");
void snd0913e288(char *, char *) __asm__("FUN_08093164");
struct B0913e288 {
    int a;
    char x[12];
    int b;
};
void f0913e288(char *self, const int *a, int b, const void *c) __asm__("FUN_0913e288");
void f0913e288(char *self, const int *a, int b, const void *c)
{
    char *m = mk0913e288(self, 10);
    B0913e288 *q = (B0913e288 *)(m + 56);
    q->a = *a;
    q->b = b;
    str0913e288(m + 76, c);
    snd0913e288(self, m);
}

extern char g0915968c[] __asm__("d_09a31390");
void base0915968c(char *) __asm__("FUN_0915496c");
void a0915968c(char *) __asm__("FUN_091549ca");
void b0915968c(char *) __asm__("FUN_09154a74");
void c0915968c(char *) __asm__("FUN_09154c16");
void d0915968c(char *) __asm__("FUN_09154d70");
void e0915968c(char *) __asm__("FUN_09154dfe");
void f0915968c(char *self) __asm__("FUN_0915968c");
void f0915968c(char *self)
{
    base0915968c(self);
    a0915968c(self + 16);
    b0915968c(self + 20);
    c0915968c(self + 32);
    d0915968c(self + 96);
    e0915968c(self + 0x90);
    *(char **)(self + 0xc4) = g0915968c;
}
