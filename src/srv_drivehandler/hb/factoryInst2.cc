/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb */
/* asmtree-syms: _ZN9T08063938C1Eii=0x0806379c _ZN9T08063938nwEj=0x080550a0 _ZN9T08065850C1Ei=0x0806582c _ZN9T08065850nwEj=0x080550a0 _ZN9T08065da0C1Ei=0x08065d7c _ZN9T08065da0nwEj=0x080550a0 _ZN9T08068d50C1Eii=0x08068d04 _ZN9T08068d50nwEj=0x080550a0 _ZN9T0806942cC1Eii=0x080692e4 _ZN9T0806942cnwEj=0x080550a0 _ZN9T0806ec24C1Eii=0x0806eadc _ZN9T0806ec24nwEj=0x080550a0 _ZN9T08071358C1Eii=0x08071008 _ZN9T08071358nwEj=0x080550a0 _ZN9T08073d34C1Eii=0x08073ce0 _ZN9T08073d34nwEj=0x080550a0 */



struct T08063938 {
    T08063938(int, int);
    void *operator new(unsigned size) throw();
    char m_[708];
};

T08063938 *create08063938(int a0, int a1) __asm__("FUN_08063938");

T08063938 *create08063938(int a0, int a1)
{
    return new T08063938(a1, a0);
}

struct T08065850 {
    T08065850(int);
    void *operator new(unsigned size) throw();
    char m_[36];
};

T08065850 *create08065850(int a0) __asm__("FUN_08065850");

T08065850 *create08065850(int a0)
{
    return new T08065850(a0);
}

struct T08065da0 {
    T08065da0(int);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T08065da0 *create08065da0(int a0) __asm__("FUN_08065da0");

T08065da0 *create08065da0(int a0)
{
    return new T08065da0(a0);
}

struct T08068d50 {
    T08068d50(int, int);
    void *operator new(unsigned size) throw();
    char m_[100];
};

T08068d50 *create08068d50(int a0, int a1) __asm__("FUN_08068d50");

T08068d50 *create08068d50(int a0, int a1)
{
    return new T08068d50(a0, a1);
}

struct T0806942c {
    T0806942c(int, int);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0806942c *create0806942c(int a0, int a1) __asm__("FUN_0806942c");

T0806942c *create0806942c(int a0, int a1)
{
    return new T0806942c(a1, a0);
}

struct T0806ec24 {
    T0806ec24(int, int);
    void *operator new(unsigned size) throw();
    char m_[60];
};

T0806ec24 *create0806ec24(int a0, int a1) __asm__("FUN_0806ec24");

T0806ec24 *create0806ec24(int a0, int a1)
{
    return new T0806ec24(a1, a0);
}

struct T08071358 {
    T08071358(int, int);
    void *operator new(unsigned size) throw();
    char m_[56];
};

T08071358 *create08071358(int a0, int a1) __asm__("FUN_08071358");

T08071358 *create08071358(int a0, int a1)
{
    return new T08071358(a1, a0);
}

struct T08073d34 {
    T08073d34(int, int);
    void *operator new(unsigned size) throw();
    char m_[764];
};

T08073d34 *create08073d34(int a0, int a1) __asm__("FUN_08073d34");

T08073d34 *create08073d34(int a0, int a1)
{
    return new T08073d34(a0, a1);
}
