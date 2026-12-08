/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9L090c7a4cC1Ei=0x080728b0 _ZN9L090c7a4cD1Ev=0x080728e0 _ZN9L090c7a4c6appendERKi=0x0806dfe8 _ZN9L090c7a4caSERKS_=0x0832d5f8 _ZN9B090e4848C1Ev=0x085cfef0 _ZN9B090e4848D1Ev=0x0855e270 _ZN9S090e4848C1Ev=0x085cee00 _ZN9E090e4a78C1Ev=0x08574b88 _ZN9E090e4a78D1Ev=0x08574ba4 _ZN9L090e4a78C1Ei=0x090e4430 _ZN9L090e4a78D1Ev=0x08574bf8 _ZN9L090e4a786appendERK9E090e4a78=0x08593398 _ZN9L090e4a78aSERKS_=0x08578a6c */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090c7a4c __asm__("d_09cf5e04");
extern const char file090c7a4c[] __asm__("s_099aab64");

struct L090c7a4c {
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
    L090c7a4c(int);
    ~L090c7a4c();
    void append(const int &);
    L090c7a4c &operator=(const L090c7a4c &);
};

struct A090c7a4c {
    int m_0;
    L090c7a4c m_4;
};

struct C090c7a4c {
    int op086ffbb4_0() __asm__("FUN_086ffbb4");
    void f(A090c7a4c &p) __asm__("FUN_090c7a4c");
};

void C090c7a4c::f(A090c7a4c &p)
{
    if (!this)
        hbAssertFailed(500, file090c7a4c);
    int r0 = op086ffbb4_0();
    if (lockStatus(&lock090c7a4c) == -1) {
        p.m_0 = r0;
        int n = op086ffbb4_0();
        if (lockStatus(&lock090c7a4c) == -1) {
            L090c7a4c l(n);
            for (int i = 0; i < n; i++) {
                int v = op086ffbb4_0();
                if (lockStatus(&lock090c7a4c) != -1)
                    return;
                l.append(v);
            }
            p.m_4 = l;
        }
    }
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e4848 __asm__("d_09cf5e04");
extern const char file090e4848[] __asm__("s_099b22c8");

struct B090e4848 {
    char pad[104];
    B090e4848();
    ~B090e4848();
};

struct S090e4848 {
    int a;
    int b;
    S090e4848();
};

struct A090e4848 {
    char pad[104];
    S090e4848 m_104;
    int m_112;
    int set(const B090e4848 &) __asm__("FUN_085655c4");
};

struct C090e4848 {
    void rdB(B090e4848 &) __asm__("FUN_090e4640");
    void rdS(S090e4848 &) __asm__("FUN_090dcbe0");
    int rdI() __asm__("FUN_086ffbb4");
    void f(A090e4848 &p) __asm__("FUN_090e4848");
};

void C090e4848::f(A090e4848 &p)
{
    if (!this)
        hbAssertFailed(3321, file090e4848);
    {
        B090e4848 b;
        rdB(b);
        if (lockStatus(&lock090e4848) != -1)
            return;
        p.set(b);
    }
    S090e4848 s;
    rdS(s);
    if (lockStatus(&lock090e4848) == -1) {
        p.m_104 = s;
        p.m_112 = rdI();
        lockStatus(&lock090e4848);
    }
}

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");

extern char lock090e4a78 __asm__("d_09cf5e04");
extern const char file090e4a78[] __asm__("s_099b22c8");

struct E090e4a78 {
    char pad[60];
    E090e4a78();
    ~E090e4a78();
};

struct L090e4a78 {
    int m_count;
    int m_capacity;
    E090e4a78 *m_data;
    E090e4a78 m_default;
    L090e4a78(int);
    ~L090e4a78();
    void append(const E090e4a78 &);
    L090e4a78 &operator=(const L090e4a78 &);
};

struct A090e4a78 {
    L090e4a78 m_0;
    int m_72;
    int m_76;
};

struct C090e4a78 {
    int rdI() __asm__("FUN_086ffbb4");
    int rdJ() __asm__("FUN_086ffcc0");
    void rdE(E090e4a78 &) __asm__("FUN_090dd070");
    void f(A090e4a78 &p) __asm__("FUN_090e4a78");
};

void C090e4a78::f(A090e4a78 &p)
{
    if (!this)
        hbAssertFailed(3375, file090e4a78);
    int n = rdI();
    if (lockStatus(&lock090e4a78) == -1) {
        {
            L090e4a78 l(n);
            for (int i = 0; i < n; i++) {
                E090e4a78 e;
                rdE(e);
                if (lockStatus(&lock090e4a78) != -1)
                    return;
                l.append(e);
            }
            p.m_0 = l;
        }
        int a = rdJ();
        if (lockStatus(&lock090e4a78) == -1) {
            p.m_72 = a;
            int b = rdJ();
            if (lockStatus(&lock090e4a78) == -1)
                p.m_76 = b;
        }
    }
}
