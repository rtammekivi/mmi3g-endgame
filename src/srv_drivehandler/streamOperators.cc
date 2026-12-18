/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms:  */

struct CHBStream {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual CHBStream &write(const void *data, int size);
};

CHBStream &op0804e768(void *self, CHBStream &s) __asm__("FUN_0804e768");
CHBStream &op0804e788(void *self, CHBStream &s) __asm__("FUN_0804e788");
CHBStream &op0804c770(void *self, CHBStream &s) __asm__("FUN_0804c770");
CHBStream &op0804c170(void *self, CHBStream &s) __asm__("FUN_0804c170");
CHBStream &op0804c7c8(void *self, CHBStream &s, int deep) __asm__("FUN_0804c7c8");
CHBStream &op0805ee04(CHBStream &s, const void *v) __asm__("FUN_0805ee04");
CHBStream &op0805eddc(CHBStream &s, const void *v) __asm__("FUN_0805eddc");
CHBStream &op080500e4(CHBStream &s, const void *v) __asm__("FUN_080500e4");
CHBStream &op0805242c(CHBStream &s, const void *v) __asm__("FUN_0805242c");
CHBStream &op0805244a(CHBStream &s, const void *v) __asm__("FUN_0805244a");
CHBStream &op08047cc4(CHBStream &s, const void *v) __asm__("FUN_08047cc4");
CHBStream &op08047ce2(CHBStream &s, const void *v) __asm__("FUN_08047ce2");
CHBStream &op08063a48(CHBStream &s, const void *v) __asm__("FUN_08063a48");
CHBStream &op08063a66(CHBStream &s, const void *v) __asm__("FUN_08063a66");
CHBStream &op0806ce90(CHBStream &s, const void *v) __asm__("FUN_0806ce90");
CHBStream &op0806ceae(CHBStream &s, const void *v) __asm__("FUN_0806ceae");


CHBStream &write08049b80(char *self, CHBStream &s) __asm__("FUN_08049b80");

CHBStream &write08049b80(char *self, CHBStream &s)
{
    op0804c770(self, s);
    s.write(self + 40, 16);
    return s;
}

CHBStream &write0805be04(char *self, CHBStream &s) __asm__("FUN_0805be04");

CHBStream &write0805be04(char *self, CHBStream &s)
{
    op0804e768(self, s);
    s.write(self + 20, 12);
    return s;
}

CHBStream &write0805be38(char *self, CHBStream &s) __asm__("FUN_0805be38");

CHBStream &write0805be38(char *self, CHBStream &s)
{
    op0804e788(self, s);
    s.write(self + 20, 12);
    return s;
}

CHBStream &write0807125c(char *self, CHBStream &s) __asm__("FUN_0807125c");

CHBStream &write0807125c(char *self, CHBStream &s)
{
    op0804c170(self, s);
    s.write(self + 28, 16);
    return s;
}

CHBStream &write08049bb4(char *self, CHBStream &s, int deep) __asm__("FUN_08049bb4");

CHBStream &write08049bb4(char *self, CHBStream &s, int deep)
{
    if (deep)
        op0804c7c8(self, s, deep);
    s.write(self + 40, 16);
    return s;
}

CHBStream &write0805f08c(char *self, CHBStream &s) __asm__("FUN_0805f08c");

CHBStream &write0805f08c(char *self, CHBStream &s)
{
    op0804e768(self, s);
    s.write(self + 20, 2);
    op0805ee04(s, self + 24);
    return s;
}

CHBStream &write0805f0cc(char *self, CHBStream &s) __asm__("FUN_0805f0cc");

CHBStream &write0805f0cc(char *self, CHBStream &s)
{
    op0804e788(self, s);
    s.write(self + 20, 2);
    op0805eddc(s, self + 24);
    return s;
}

struct Blob {
    int m_0;
    int m_4;
    int m_8;
    char m_12[5];
    char m_17[1];
};

CHBStream &op0804fe5c(CHBStream &s, Blob *const &v) __asm__("FUN_0804fe5c");

CHBStream &op0804fe5c(CHBStream &s, Blob *const &v)
{
    int size = v->m_8;
    op08047ce2(s, &size);
    s.write(v->m_17, size);
    return s;
}

CHBStream &op080673a4(CHBStream &s, const char *v) __asm__("FUN_080673a4");

CHBStream &op080673a4(CHBStream &s, const char *v)
{
    op080500e4(s, v);
    op0805242c(s, v + 4);
    op08047cc4(s, v + 8);
    op08063a48(s, v + 12);
    return s;
}

CHBStream &op08067354(CHBStream &s, const char *v) __asm__("FUN_08067354");

CHBStream &op08067354(CHBStream &s, const char *v)
{
    op0804fe5c(s, *(Blob *const *)v);
    op0805244a(s, v + 4);
    op08047ce2(s, v + 8);
    op08063a66(s, v + 12);
    return s;
}

CHBStream &op08063ab0(CHBStream &s, const char *v) __asm__("FUN_08063ab0");

CHBStream &op08063ab0(CHBStream &s, const char *v)
{
    op080673a4(s, v);
    op0805242c(s, v + 16);
    op08063a48(s, v + 20);
    op0806ce90(s, v + 24);
    return s;
}

CHBStream &op08063b30(CHBStream &s, const char *v) __asm__("FUN_08063b30");

CHBStream &op08063b30(CHBStream &s, const char *v)
{
    op08067354(s, v);
    op0805244a(s, v + 16);
    op08063a66(s, v + 20);
    op0806ceae(s, v + 24);
    return s;
}
