/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T0907f920C1EPKiii=0x0907fd74 _ZN9T0907f920nwEj=0x0807e738 _ZN9T09121988C1EPKiii=0x09121ddc _ZN9T09121988nwEj=0x0807e738 _ZN9T091224c4C1EPKiii=0x08707204 _ZN9T091224c4nwEj=0x0807e738 _ZN9T091289ccC1EPKiii=0x09129f38 _ZN9T091289ccnwEj=0x0807e738 _ZN9T091314fcC1EPKiii=0x09132898 _ZN9T091314fcnwEj=0x0807e738 _ZN9T09138cc8C1EPKiii=0x0913a728 _ZN9T09138cc8nwEj=0x0807e738 _ZN9T0913b264C1EPKiii=0x0913c6ec _ZN9T0913b264nwEj=0x0807e738 _ZN9T0913fe50C1EPKiii=0x091411dc _ZN9T0913fe50nwEj=0x0807e738 _ZN9T09167134C1EPKiii=0x09167cd0 _ZN9T09167134nwEj=0x0807e738 _ZN9T09171668C1EPKiii=0x09173054 _ZN9T09171668nwEj=0x0807e738 _ZN9T09173a50C1EPKiii=0x091743d0 _ZN9T09173a50nwEj=0x0807e738 _ZN9T09176e78C1EPKiii=0x09178890 _ZN9T09176e78nwEj=0x0807e738 _ZN9T09179228C1EPKiii=0x091796d4 _ZN9T09179228nwEj=0x0807e738 _ZN9T0917a918C1EPKiii=0x0917c3c8 _ZN9T0917a918nwEj=0x0807e738 _ZN9T0917cd50C1EPKiii=0x0917d640 _ZN9T0917cd50nwEj=0x0807e738 _ZN9T0917dca8C1EPKiii=0x0917f0e0 _ZN9T0917dca8nwEj=0x0807e738 _ZN9T0917fa74C1EPKiii=0x091803a4 _ZN9T0917fa74nwEj=0x0807e738 _ZN9T09180da4C1EPKiii=0x09181df8 _ZN9T09180da4nwEj=0x0807e738 _ZN9T091886f0C1EPKiii=0x091895ec _ZN9T091886f0nwEj=0x0807e738 _ZN9T09189d84C1EPKiii=0x0918a9fc _ZN9T09189d84nwEj=0x0807e738 _ZN9T0918b174C1EPKiii=0x0918beac _ZN9T0918b174nwEj=0x0807e738 _ZN9T09193160C1EPKiii=0x09193fe4 _ZN9T09193160nwEj=0x0807e738 _ZN9T09194818C1EPKiii=0x09195c30 _ZN9T09194818nwEj=0x0807e738 _ZN9T09196460C1EPKiii=0x0919676c _ZN9T09196460nwEj=0x0807e738 _ZN9T09196d08C1EPKiii=0x09197b58 _ZN9T09196d08nwEj=0x0807e738 _ZN9T091982d0C1EPKiii=0x091990ac _ZN9T091982d0nwEj=0x0807e738 _ZN9T09199dd8C1EPKiii=0x0919b118 _ZN9T09199dd8nwEj=0x0807e738 _ZN9T0919ce40C1EPKiii=0x0919dba8 _ZN9T0919ce40nwEj=0x0807e738 _ZN9T091a2c98C1EPKiii=0x091a3ffc _ZN9T091a2c98nwEj=0x0807e738 _ZN9T091a496cC1EPKiii=0x091a5764 _ZN9T091a496cnwEj=0x0807e738 _ZN9T091afa18C1EPKiii=0x091b0d0c _ZN9T091afa18nwEj=0x0807e738 _ZN9T091b1530C1EPKiii=0x0871e9a0 _ZN9T091b1530nwEj=0x0807e738 _ZN9T091b557cC1EPKiii=0x091b64b8 _ZN9T091b557cnwEj=0x0807e738 _ZN9T091b6d8cC1EPKiii=0x091b7b1c _ZN9T091b6d8cnwEj=0x0807e738 _ZN9T091ba4b0C1EPKiii=0x091bb584 _ZN9T091ba4b0nwEj=0x0807e738 _ZN9T091bd478C1EPKiii=0x091be574 _ZN9T091bd478nwEj=0x0807e738 _ZN9T091c6248C1EPKiii=0x091c72c0 _ZN9T091c6248nwEj=0x0807e738 _ZN9T091c7e24C1EPKiii=0x091c8bd4 _ZN9T091c7e24nwEj=0x0807e738 _ZN9T091c9418C1EPKiii=0x091ca158 _ZN9T091c9418nwEj=0x0807e738 _ZN9T091cae44C1EPKiii=0x091cc0b0 _ZN9T091cae44nwEj=0x0807e738 _ZN9T091cceb4C1EPKiii=0x091ce14c _ZN9T091cceb4nwEj=0x0807e738 _ZN9T091cf188C1EPKiii=0x091d07f0 _ZN9T091cf188nwEj=0x0807e738 */

struct T0907f920 {
    T0907f920(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0907f920 *create0907f920(void *x, const int *p) __asm__("FUN_0907f920");

T0907f920 *create0907f920(void *x, const int *p)
{
    return new T0907f920(p + 2, 514, *p);
}

struct T09121988 {
    T09121988(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T09121988 *create09121988(void *x, const int *p) __asm__("FUN_09121988");

T09121988 *create09121988(void *x, const int *p)
{
    return new T09121988(p + 2, 514, *p);
}

struct T091224c4 {
    T091224c4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[84];
};

T091224c4 *create091224c4(void *x, const int *p) __asm__("FUN_091224c4");

T091224c4 *create091224c4(void *x, const int *p)
{
    return new T091224c4(p + 2, 514, *p);
}

struct T091289cc {
    T091289cc(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[92];
};

T091289cc *create091289cc(void *x, const int *p) __asm__("FUN_091289cc");

T091289cc *create091289cc(void *x, const int *p)
{
    return new T091289cc(p + 2, 514, *p);
}

struct T091314fc {
    T091314fc(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[72];
};

T091314fc *create091314fc(void *x, const int *p) __asm__("FUN_091314fc");

T091314fc *create091314fc(void *x, const int *p)
{
    return new T091314fc(p + 2, 514, *p);
}

struct T09138cc8 {
    T09138cc8(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[104];
};

T09138cc8 *create09138cc8(void *x, const int *p) __asm__("FUN_09138cc8");

T09138cc8 *create09138cc8(void *x, const int *p)
{
    return new T09138cc8(p + 2, 514, *p);
}

struct T0913b264 {
    T0913b264(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[88];
};

T0913b264 *create0913b264(void *x, const int *p) __asm__("FUN_0913b264");

T0913b264 *create0913b264(void *x, const int *p)
{
    return new T0913b264(p + 2, 514, *p);
}

struct T0913fe50 {
    T0913fe50(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[100];
};

T0913fe50 *create0913fe50(void *x, const int *p) __asm__("FUN_0913fe50");

T0913fe50 *create0913fe50(void *x, const int *p)
{
    return new T0913fe50(p + 2, 514, *p);
}

struct T09167134 {
    T09167134(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T09167134 *create09167134(void *x, const int *p) __asm__("FUN_09167134");

T09167134 *create09167134(void *x, const int *p)
{
    return new T09167134(p + 2, 514, *p);
}

struct T09171668 {
    T09171668(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[124];
};

T09171668 *create09171668(void *x, const int *p) __asm__("FUN_09171668");

T09171668 *create09171668(void *x, const int *p)
{
    return new T09171668(p + 2, 514, *p);
}

struct T09173a50 {
    T09173a50(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T09173a50 *create09173a50(void *x, const int *p) __asm__("FUN_09173a50");

T09173a50 *create09173a50(void *x, const int *p)
{
    return new T09173a50(p + 2, 514, *p);
}

struct T09176e78 {
    T09176e78(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[80];
};

T09176e78 *create09176e78(void *x, const int *p) __asm__("FUN_09176e78");

T09176e78 *create09176e78(void *x, const int *p)
{
    return new T09176e78(p + 2, 514, *p);
}

struct T09179228 {
    T09179228(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T09179228 *create09179228(void *x, const int *p) __asm__("FUN_09179228");

T09179228 *create09179228(void *x, const int *p)
{
    return new T09179228(p + 2, 514, *p);
}

struct T0917a918 {
    T0917a918(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[96];
};

T0917a918 *create0917a918(void *x, const int *p) __asm__("FUN_0917a918");

T0917a918 *create0917a918(void *x, const int *p)
{
    return new T0917a918(p + 2, 514, *p);
}

struct T0917cd50 {
    T0917cd50(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0917cd50 *create0917cd50(void *x, const int *p) __asm__("FUN_0917cd50");

T0917cd50 *create0917cd50(void *x, const int *p)
{
    return new T0917cd50(p + 2, 514, *p);
}

struct T0917dca8 {
    T0917dca8(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[88];
};

T0917dca8 *create0917dca8(void *x, const int *p) __asm__("FUN_0917dca8");

T0917dca8 *create0917dca8(void *x, const int *p)
{
    return new T0917dca8(p + 2, 514, *p);
}

struct T0917fa74 {
    T0917fa74(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0917fa74 *create0917fa74(void *x, const int *p) __asm__("FUN_0917fa74");

T0917fa74 *create0917fa74(void *x, const int *p)
{
    return new T0917fa74(p + 2, 514, *p);
}

struct T09180da4 {
    T09180da4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[96];
};

T09180da4 *create09180da4(void *x, const int *p) __asm__("FUN_09180da4");

T09180da4 *create09180da4(void *x, const int *p)
{
    return new T09180da4(p + 2, 514, *p);
}

struct T091886f0 {
    T091886f0(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[68];
};

T091886f0 *create091886f0(void *x, const int *p) __asm__("FUN_091886f0");

T091886f0 *create091886f0(void *x, const int *p)
{
    return new T091886f0(p + 2, 514, *p);
}

struct T09189d84 {
    T09189d84(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T09189d84 *create09189d84(void *x, const int *p) __asm__("FUN_09189d84");

T09189d84 *create09189d84(void *x, const int *p)
{
    return new T09189d84(p + 2, 514, *p);
}

struct T0918b174 {
    T0918b174(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T0918b174 *create0918b174(void *x, const int *p) __asm__("FUN_0918b174");

T0918b174 *create0918b174(void *x, const int *p)
{
    return new T0918b174(p + 2, 514, *p);
}

struct T09193160 {
    T09193160(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[68];
};

T09193160 *create09193160(void *x, const int *p) __asm__("FUN_09193160");

T09193160 *create09193160(void *x, const int *p)
{
    return new T09193160(p + 2, 514, *p);
}

struct T09194818 {
    T09194818(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[116];
};

T09194818 *create09194818(void *x, const int *p) __asm__("FUN_09194818");

T09194818 *create09194818(void *x, const int *p)
{
    return new T09194818(p + 2, 514, *p);
}

struct T09196460 {
    T09196460(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T09196460 *create09196460(void *x, const int *p) __asm__("FUN_09196460");

T09196460 *create09196460(void *x, const int *p)
{
    return new T09196460(p + 2, 514, *p);
}

struct T09196d08 {
    T09196d08(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[72];
};

T09196d08 *create09196d08(void *x, const int *p) __asm__("FUN_09196d08");

T09196d08 *create09196d08(void *x, const int *p)
{
    return new T09196d08(p + 2, 514, *p);
}

struct T091982d0 {
    T091982d0(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[72];
};

T091982d0 *create091982d0(void *x, const int *p) __asm__("FUN_091982d0");

T091982d0 *create091982d0(void *x, const int *p)
{
    return new T091982d0(p + 2, 514, *p);
}

struct T09199dd8 {
    T09199dd8(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[92];
};

T09199dd8 *create09199dd8(void *x, const int *p) __asm__("FUN_09199dd8");

T09199dd8 *create09199dd8(void *x, const int *p)
{
    return new T09199dd8(p + 2, 514, *p);
}

struct T0919ce40 {
    T0919ce40(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0919ce40 *create0919ce40(void *x, const int *p) __asm__("FUN_0919ce40");

T0919ce40 *create0919ce40(void *x, const int *p)
{
    return new T0919ce40(p + 2, 514, *p);
}

struct T091a2c98 {
    T091a2c98(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[96];
};

T091a2c98 *create091a2c98(void *x, const int *p) __asm__("FUN_091a2c98");

T091a2c98 *create091a2c98(void *x, const int *p)
{
    return new T091a2c98(p + 2, 514, *p);
}

struct T091a496c {
    T091a496c(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T091a496c *create091a496c(void *x, const int *p) __asm__("FUN_091a496c");

T091a496c *create091a496c(void *x, const int *p)
{
    return new T091a496c(p + 2, 514, *p);
}

struct T091afa18 {
    T091afa18(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[84];
};

T091afa18 *create091afa18(void *x, const int *p) __asm__("FUN_091afa18");

T091afa18 *create091afa18(void *x, const int *p)
{
    return new T091afa18(p + 2, 514, *p);
}

struct T091b1530 {
    T091b1530(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[116];
};

T091b1530 *create091b1530(void *x, const int *p) __asm__("FUN_091b1530");

T091b1530 *create091b1530(void *x, const int *p)
{
    return new T091b1530(p + 2, 514, *p);
}

struct T091b557c {
    T091b557c(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[72];
};

T091b557c *create091b557c(void *x, const int *p) __asm__("FUN_091b557c");

T091b557c *create091b557c(void *x, const int *p)
{
    return new T091b557c(p + 2, 514, *p);
}

struct T091b6d8c {
    T091b6d8c(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T091b6d8c *create091b6d8c(void *x, const int *p) __asm__("FUN_091b6d8c");

T091b6d8c *create091b6d8c(void *x, const int *p)
{
    return new T091b6d8c(p + 2, 514, *p);
}

struct T091ba4b0 {
    T091ba4b0(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[80];
};

T091ba4b0 *create091ba4b0(void *x, const int *p) __asm__("FUN_091ba4b0");

T091ba4b0 *create091ba4b0(void *x, const int *p)
{
    return new T091ba4b0(p + 2, 514, *p);
}

struct T091bd478 {
    T091bd478(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[68];
};

T091bd478 *create091bd478(void *x, const int *p) __asm__("FUN_091bd478");

T091bd478 *create091bd478(void *x, const int *p)
{
    return new T091bd478(p + 2, 514, *p);
}

struct T091c6248 {
    T091c6248(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[72];
};

T091c6248 *create091c6248(void *x, const int *p) __asm__("FUN_091c6248");

T091c6248 *create091c6248(void *x, const int *p)
{
    return new T091c6248(p + 2, 514, *p);
}

struct T091c7e24 {
    T091c7e24(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T091c7e24 *create091c7e24(void *x, const int *p) __asm__("FUN_091c7e24");

T091c7e24 *create091c7e24(void *x, const int *p)
{
    return new T091c7e24(p + 2, 514, *p);
}

struct T091c9418 {
    T091c9418(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T091c9418 *create091c9418(void *x, const int *p) __asm__("FUN_091c9418");

T091c9418 *create091c9418(void *x, const int *p)
{
    return new T091c9418(p + 2, 514, *p);
}

struct T091cae44 {
    T091cae44(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[80];
};

T091cae44 *create091cae44(void *x, const int *p) __asm__("FUN_091cae44");

T091cae44 *create091cae44(void *x, const int *p)
{
    return new T091cae44(p + 2, 514, *p);
}

struct T091cceb4 {
    T091cceb4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[104];
};

T091cceb4 *create091cceb4(void *x, const int *p) __asm__("FUN_091cceb4");

T091cceb4 *create091cceb4(void *x, const int *p)
{
    return new T091cceb4(p + 2, 514, *p);
}

struct T091cf188 {
    T091cf188(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[96];
};

T091cf188 *create091cf188(void *x, const int *p) __asm__("FUN_091cf188");

T091cf188 *create091cf188(void *x, const int *p)
{
    return new T091cf188(p + 2, 514, *p);
}

