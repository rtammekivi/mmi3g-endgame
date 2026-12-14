/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-optimize-sibling-calls */

void snd(char *, char *) __asm__("FUN_08093164");

char *mk0916ed70(char *, int) __asm__("FUN_0916ec6c");
struct D0916ed70 {
    char x[20];
    char b;
    char pad[3];
    int c;
    void setB(const char &v) { b = v; }
};
void f0916ed70(char *self, char b, int c) __asm__("FUN_0916ed70");
void f0916ed70(char *self, char b, int c)
{
    char *m = mk0916ed70(self, 7);
    D0916ed70 *d = (D0916ed70 *)(m + 56);
    d->setB(b);
    d->c = c;
    snd(self, m);
}
void f0916edb4(char *self, char b, int c) __asm__("FUN_0916edb4");
void f0916edb4(char *self, char b, int c)
{
    char *m = mk0916ed70(self, 8);
    D0916ed70 *d = (D0916ed70 *)(m + 56);
    d->setB(b);
    d->c = c;
    snd(self, m);
}

char *mk0917e810(char *, int) __asm__("FUN_0917e3e4");
struct D0917e810 {
    char x[72];
    short s;
    void setS(const short &v) { s = v; }
};
void f0917e810(char *self, short v) __asm__("FUN_0917e810");
void f0917e810(char *self, short v)
{
    char *m = mk0917e810(self, 15);
    ((D0917e810 *)(m + 56))->setS(v);
    snd(self, m);
}
void f0917e84c(char *self, short v) __asm__("FUN_0917e84c");
void f0917e84c(char *self, short v)
{
    char *m = mk0917e810(self, 16);
    ((D0917e810 *)(m + 56))->setS(v);
    snd(self, m);
}
