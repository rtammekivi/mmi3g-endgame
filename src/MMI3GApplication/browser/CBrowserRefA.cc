/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN9I0839e1bcD1Ev=0x083aa3d8 _ZN9H0839e1bcD1Ev=0x0839e190 _ZN9I0839e2bcD1Ev=0x083a7bbc _ZN9H0839e2bcD1Ev=0x0839e290 _ZN9I0839e3bcD1Ev=0x083a78c8 _ZN9H0839e3bcD1Ev=0x0839e390 _ZN9I0839ee74D1Ev=0x0839ee4c _ZN9H0839ee74D1Ev=0x0839e164 */

int atomicAdd(void *p, int n) __asm__("FUN_0804aac8");

struct I0839e1bc {
    ~I0839e1bc();
};

struct H0839e1bc {
    int m_0;
    I0839e1bc *m_4;
    ~H0839e1bc();
};

void release0839e1bc(H0839e1bc *p) __asm__("FUN_0839e1bc");

void release0839e1bc(H0839e1bc *p)
{
    int differs = atomicAdd(p, 1) != 1;
    if (!differs) {
        delete p->m_4;
        delete p;
    }
}

struct I0839e2bc {
    ~I0839e2bc();
};

struct H0839e2bc {
    int m_0;
    I0839e2bc *m_4;
    ~H0839e2bc();
};

void release0839e2bc(H0839e2bc *p) __asm__("FUN_0839e2bc");

void release0839e2bc(H0839e2bc *p)
{
    int differs = atomicAdd(p, 1) != 1;
    if (!differs) {
        delete p->m_4;
        delete p;
    }
}

struct I0839e3bc {
    ~I0839e3bc();
};

struct H0839e3bc {
    int m_0;
    I0839e3bc *m_4;
    ~H0839e3bc();
};

void release0839e3bc(H0839e3bc *p) __asm__("FUN_0839e3bc");

void release0839e3bc(H0839e3bc *p)
{
    int differs = atomicAdd(p, 1) != 1;
    if (!differs) {
        delete p->m_4;
        delete p;
    }
}

struct I0839ee74 {
    ~I0839ee74();
};

struct H0839ee74 {
    int m_0;
    I0839ee74 *m_4;
    ~H0839ee74();
};

void release0839ee74(H0839ee74 *p) __asm__("FUN_0839ee74");

void release0839ee74(H0839ee74 *p)
{
    int differs = atomicAdd(p, 1) != 1;
    if (!differs) {
        delete p->m_4;
        delete p;
    }
}

struct R0839e1bc {
    H0839e1bc *m_p;
    R0839e1bc &operator=(const R0839e1bc &o) __asm__("FUN_0839e24c");
};

void retain0839e1bc(H0839e1bc *p) __asm__("FUN_0839b364");

R0839e1bc &R0839e1bc::operator=(const R0839e1bc &o)
{
    if (m_p != o.m_p) {
        if (m_p)
            release0839e1bc(m_p);
        m_p = o.m_p;
        if (m_p)
            retain0839e1bc(m_p);
    }
    return *this;
}

struct R0839e2bc {
    H0839e2bc *m_p;
    R0839e2bc &operator=(const R0839e2bc &o) __asm__("FUN_0839e34c");
};

void retain0839e2bc(H0839e2bc *p) __asm__("FUN_0839b37c");

R0839e2bc &R0839e2bc::operator=(const R0839e2bc &o)
{
    if (m_p != o.m_p) {
        if (m_p)
            release0839e2bc(m_p);
        m_p = o.m_p;
        if (m_p)
            retain0839e2bc(m_p);
    }
    return *this;
}

struct R0839e3bc {
    H0839e3bc *m_p;
    R0839e3bc &operator=(const R0839e3bc &o) __asm__("FUN_0839e44c");
};

void retain0839e3bc(H0839e3bc *p) __asm__("FUN_0839b394");

R0839e3bc &R0839e3bc::operator=(const R0839e3bc &o)
{
    if (m_p != o.m_p) {
        if (m_p)
            release0839e3bc(m_p);
        m_p = o.m_p;
        if (m_p)
            retain0839e3bc(m_p);
    }
    return *this;
}

struct R0839ee74 {
    H0839ee74 *m_p;
    R0839ee74 &operator=(const R0839ee74 &o) __asm__("FUN_0839eedc");
};

void retain0839ee74(H0839ee74 *p) __asm__("FUN_0839b34c");

R0839ee74 &R0839ee74::operator=(const R0839ee74 &o)
{
    if (m_p != o.m_p) {
        if (m_p)
            release0839ee74(m_p);
        m_p = o.m_p;
        if (m_p)
            retain0839ee74(m_p);
    }
    return *this;
}

