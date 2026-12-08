/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class Src087ba9bc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual int v10();
};

class Disp087ba9bc {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int v13(const char *a);
};

struct Sub087ba9bc {
    int m_0;
    Src087ba9bc *m_4;
};

class Cls087ba9bc {
public:
    void f087ba9bc(const char *a) __asm__("FUN_087ba9bc");
    void g087ba9bc(void *p) __asm__("FUN_0879cea0");
    void h087ba9bc() __asm__("FUN_087b93a4");
    void s087ba9bc() __asm__("FUN_087ba8dc");
    void t087ba9bc() __asm__("FUN_087b9a68");
    char m_pad0[0x1a0];
    char m_1a0[0x300 - 0x1a0];
    Disp087ba9bc *m_300;
};

int cmp087ba9bc(const char *a, const char *b) __asm__("FUN_080af8b8");
int k087ba9bc(void *p, const char *a) __asm__("FUN_087d7a1c");
extern const char l1087ba9bc[] __asm__("d_09d76a90");
extern const char l2087ba9bc[] __asm__("d_09d76a8c");

void Cls087ba9bc::f087ba9bc(const char *a)
{
    g087ba9bc((char *)this + 40);
    h087ba9bc();
    g087ba9bc((char *)this + 44);
    s087ba9bc();
    Sub087ba9bc *s = (Sub087ba9bc *)((char *)this + 0x2fc);
    if (s->m_4) {
        if (cmp087ba9bc(a, l1087ba9bc) != -1 || cmp087ba9bc(a, l2087ba9bc) != -1) {
            g087ba9bc((char *)this + 0x47c);
            g087ba9bc((char *)this + 0x478);
            *(int *)((char *)this + 0x47c) = s->m_4->v10();
        }
    }
    if (m_300)
        m_300->v13(a);
    k087ba9bc((char *)this + 0x1a0, a);
    if (cmp087ba9bc(a, l1087ba9bc) != -1)
        t087ba9bc();
}
