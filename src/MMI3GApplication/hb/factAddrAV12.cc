/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CHBAddressD1Ev=0x0806b194 _ZN9O08608380C1ERK10CHBAddressi=0x08609640 _ZN9O08608380nwEj=0x0807e738 _ZN9O09060794C1ERK10CHBAddressi=0x09061518 _ZN9O09060794nwEj=0x0807e738 _ZN9O09065074C1ERK10CHBAddressi=0x090682f4 _ZN9O09065074nwEj=0x0807e738 _ZN9O09069380C1ERK10CHBAddressi=0x0906a070 _ZN9O09069380nwEj=0x0807e738 _ZN9O0906b590C1ERK10CHBAddressi=0x0906ca60 _ZN9O0906b590nwEj=0x0807e738 _ZN9O0906d70cC1ERK10CHBAddressi=0x0906e2c0 _ZN9O0906d70cnwEj=0x0807e738 _ZN9O0906eeb0C1ERK10CHBAddressi=0x0906fc8c _ZN9O0906eeb0nwEj=0x0807e738 */
class CHBAddress {
public:
    char m_[16];
    ~CHBAddress();
};
class HolderBase {
public:
    CHBAddress address() const __asm__("FUN_0809313c");
};

class O08608380 {
public:
    O08608380(const CHBAddress &a, int p) __asm__("FUN_08609640");
    void *operator new(unsigned) throw();
    char m_[108];
};
class F08608380 : public HolderBase {
public:
    O08608380 *make(int p) __asm__("FUN_08608380");
};
O08608380 *F08608380::make(int p)
{
    return new O08608380(address(), p);
}

class O09060794 {
public:
    O09060794(const CHBAddress &a, int p) __asm__("FUN_09061518");
    void *operator new(unsigned) throw();
    char m_[68];
};
class F09060794 : public HolderBase {
public:
    O09060794 *make(int p) __asm__("FUN_09060794");
};
O09060794 *F09060794::make(int p)
{
    return new O09060794(address(), p);
}

class O09065074 {
public:
    O09065074(const CHBAddress &a, int p) __asm__("FUN_090682f4");
    void *operator new(unsigned) throw();
    char m_[620];
};
class F09065074 : public HolderBase {
public:
    O09065074 *make(int p) __asm__("FUN_09065074");
};
O09065074 *F09065074::make(int p)
{
    return new O09065074(address(), p);
}

class O09069380 {
public:
    O09069380(const CHBAddress &a, int p) __asm__("FUN_0906a070");
    void *operator new(unsigned) throw();
    char m_[60];
};
class F09069380 : public HolderBase {
public:
    O09069380 *make(int p) __asm__("FUN_09069380");
};
O09069380 *F09069380::make(int p)
{
    return new O09069380(address(), p);
}

class O0906b590 {
public:
    O0906b590(const CHBAddress &a, int p) __asm__("FUN_0906ca60");
    void *operator new(unsigned) throw();
    char m_[84];
};
class F0906b590 : public HolderBase {
public:
    O0906b590 *make(int p) __asm__("FUN_0906b590");
};
O0906b590 *F0906b590::make(int p)
{
    return new O0906b590(address(), p);
}

class O0906d70c {
public:
    O0906d70c(const CHBAddress &a, int p) __asm__("FUN_0906e2c0");
    void *operator new(unsigned) throw();
    char m_[68];
};
class F0906d70c : public HolderBase {
public:
    O0906d70c *make(int p) __asm__("FUN_0906d70c");
};
O0906d70c *F0906d70c::make(int p)
{
    return new O0906d70c(address(), p);
}

class O0906eeb0 {
public:
    O0906eeb0(const CHBAddress &a, int p) __asm__("FUN_0906fc8c");
    void *operator new(unsigned) throw();
    char m_[60];
};
class F0906eeb0 : public HolderBase {
public:
    O0906eeb0 *make(int p) __asm__("FUN_0906eeb0");
};
O0906eeb0 *F0906eeb0::make(int p)
{
    return new O0906eeb0(address(), p);
}

