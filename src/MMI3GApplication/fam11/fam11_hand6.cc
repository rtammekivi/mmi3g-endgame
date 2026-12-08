/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
void hbAssertFailed(int, const char *) __asm__("FUN_08084cfc");
extern const char as[] __asm__("s_095a86dc");

int a08635108() __asm__("FUN_08681224");
int b08635108(int) __asm__("FUN_0867c7d0");
int f08635108(char *self) __asm__("FUN_08635108");
int f08635108(char *self)
{
    int x = b08635108(a08635108());
    return x == (*(char *)(self + 0x114) == 3);
}

int f0865143e(char *self) __asm__("FUN_0865143e");
int f0865143e(char *self)
{
    if (*(int *)(self + 0x138))
        return *(int *)(self + 0x13c) ? 2 : 1;
    return 2 * (*(int *)(self + 0x13c) != 0);
}

struct V3 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3(int);
};
void s08622edc(char *) __asm__("FUN_08632800");
void f08622edc(char *self) __asm__("FUN_08622edc");
void f08622edc(char *self)
{
    char *q = self + 124;
    s08622edc(self + 20);
    if (!*(V3 **)(q + 32))
        hbAssertFailed(114, as);
    (*(V3 **)(q + 32))->v2();
}
void s08622f28(char *) __asm__("FUN_0863283c");
void f08622f28(char *self, int a) __asm__("FUN_08622f28");
void f08622f28(char *self, int a)
{
    char *q = self + 124;
    s08622f28(self + 20);
    if (!*(V3 **)(q + 32))
        hbAssertFailed(124, as);
    (*(V3 **)(q + 32))->v3(a);
}

char *g0863bc18(char *) __asm__("FUN_08609c86");
int c0863bc18(char *, char *) __asm__("FUN_0804c7c4");
int f0863bc18(char *self, char *b) __asm__("FUN_0863bc18");
int f0863bc18(char *self, char *b)
{
    char *x = g0863bc18(b);
    return c0863bc18(x, g0863bc18(self + 0x22c)) >= 0;
}
