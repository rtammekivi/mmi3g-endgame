/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN9O0844a198C1ERK10CHBAddressi=0x0844b3bc _ZN9O0844a198nwEj=0x0807e738 _ZN9O0844ccb4C1ERK10CHBAddressi=0x0844e240 _ZN9O0844ccb4nwEj=0x0807e738 _ZN9O0844e9ecC1ERK10CHBAddressi=0x0844f58c _ZN9O0844e9ecnwEj=0x0807e738 _ZN9O08451240C1ERK10CHBAddressi=0x08452448 _ZN9O08451240nwEj=0x0807e738 _ZN9O08452cdcC1ERK10CHBAddressi=0x084535a8 _ZN9O08452cdcnwEj=0x0807e738 _ZN9O084541dcC1ERK10CHBAddressi=0x084553f0 _ZN9O084541dcnwEj=0x0807e738 _ZN9O08455fd8C1ERK10CHBAddressi=0x0845702c _ZN9O08455fd8nwEj=0x0807e738 _ZN9O0845be3cC1ERK10CHBAddressi=0x0845d99c _ZN9O0845be3cnwEj=0x0807e738 _ZN9O0846f988C1ERK10CHBAddressi=0x084725bc _ZN9O0846f988nwEj=0x0807e738 _ZN9O084728d8C1ERK10CHBAddressi=0x08473600 _ZN9O084728d8nwEj=0x0807e738 _ZN9O0848c99cC1ERK10CHBAddressi=0x0848d86c _ZN9O0848c99cnwEj=0x0807e738 */
class CHBAddress {
public:
    char m_[16];
    ~CHBAddress();
};
class HolderBase {
public:
    CHBAddress address() const __asm__("FUN_0809313c");
};

class O0844a198 {
public:
    O0844a198(const CHBAddress &a, int p) __asm__("FUN_0844b3bc");
    void *operator new(unsigned) throw();
    char m_[72];
};
class F0844a198 : public HolderBase {
public:
    O0844a198 *make(int p) __asm__("FUN_0844a198");
};
O0844a198 *F0844a198::make(int p)
{
    return new O0844a198(address(), p);
}

class O0844ccb4 {
public:
    O0844ccb4(const CHBAddress &a, int p) __asm__("FUN_0844e240");
    void *operator new(unsigned) throw();
    char m_[80];
};
class F0844ccb4 : public HolderBase {
public:
    O0844ccb4 *make(int p) __asm__("FUN_0844ccb4");
};
O0844ccb4 *F0844ccb4::make(int p)
{
    return new O0844ccb4(address(), p);
}

class O0844e9ec {
public:
    O0844e9ec(const CHBAddress &a, int p) __asm__("FUN_0844f58c");
    void *operator new(unsigned) throw();
    char m_[88];
};
class F0844e9ec : public HolderBase {
public:
    O0844e9ec *make(int p) __asm__("FUN_0844e9ec");
};
O0844e9ec *F0844e9ec::make(int p)
{
    return new O0844e9ec(address(), p);
}

class O08451240 {
public:
    O08451240(const CHBAddress &a, int p) __asm__("FUN_08452448");
    void *operator new(unsigned) throw();
    char m_[96];
};
class F08451240 : public HolderBase {
public:
    O08451240 *make(int p) __asm__("FUN_08451240");
};
O08451240 *F08451240::make(int p)
{
    return new O08451240(address(), p);
}

class O08452cdc {
public:
    O08452cdc(const CHBAddress &a, int p) __asm__("FUN_084535a8");
    void *operator new(unsigned) throw();
    char m_[60];
};
class F08452cdc : public HolderBase {
public:
    O08452cdc *make(int p) __asm__("FUN_08452cdc");
};
O08452cdc *F08452cdc::make(int p)
{
    return new O08452cdc(address(), p);
}

class O084541dc {
public:
    O084541dc(const CHBAddress &a, int p) __asm__("FUN_084553f0");
    void *operator new(unsigned) throw();
    char m_[92];
};
class F084541dc : public HolderBase {
public:
    O084541dc *make(int p) __asm__("FUN_084541dc");
};
O084541dc *F084541dc::make(int p)
{
    return new O084541dc(address(), p);
}

class O08455fd8 {
public:
    O08455fd8(const CHBAddress &a, int p) __asm__("FUN_0845702c");
    void *operator new(unsigned) throw();
    char m_[76];
};
class F08455fd8 : public HolderBase {
public:
    O08455fd8 *make(int p) __asm__("FUN_08455fd8");
};
O08455fd8 *F08455fd8::make(int p)
{
    return new O08455fd8(address(), p);
}

class O0845be3c {
public:
    O0845be3c(const CHBAddress &a, int p) __asm__("FUN_0845d99c");
    void *operator new(unsigned) throw();
    char m_[240];
};
class F0845be3c : public HolderBase {
public:
    O0845be3c *make(int p) __asm__("FUN_0845be3c");
};
O0845be3c *F0845be3c::make(int p)
{
    return new O0845be3c(address(), p);
}

class O0846f988 {
public:
    O0846f988(const CHBAddress &a, int p) __asm__("FUN_084725bc");
    void *operator new(unsigned) throw();
    char m_[176];
};
class F0846f988 : public HolderBase {
public:
    O0846f988 *make(int p) __asm__("FUN_0846f988");
};
O0846f988 *F0846f988::make(int p)
{
    return new O0846f988(address(), p);
}

class O084728d8 {
public:
    O084728d8(const CHBAddress &a, int p) __asm__("FUN_08473600");
    void *operator new(unsigned) throw();
    char m_[100];
};
class F084728d8 : public HolderBase {
public:
    O084728d8 *make(int p) __asm__("FUN_084728d8");
};
O084728d8 *F084728d8::make(int p)
{
    return new O084728d8(address(), p);
}

class O0848c99c {
public:
    O0848c99c(const CHBAddress &a, int p) __asm__("FUN_0848d86c");
    void *operator new(unsigned) throw();
    char m_[136];
};
class F0848c99c : public HolderBase {
public:
    O0848c99c *make(int p) __asm__("FUN_0848c99c");
};
O0848c99c *F0848c99c::make(int p)
{
    return new O0848c99c(address(), p);
}

