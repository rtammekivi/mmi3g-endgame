/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T087cbc60 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual int vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(int a);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    void set(int v) __asm__("FUN_087cbc60");
    int m_4[4];
    int m_20;
};

void T087cbc60::set(int v)
{
    if (vf15() == 0) {
        vf23();
        m_20 = v;
    }
}

struct T087cd02e {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual int vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(int a);
    void check() __asm__("FUN_087cd02e");
    void clear() __asm__("FUN_087cd414");
    char m_4[28];
    long long m_32;
};

void T087cd02e::check()
{
    if (vf15() == 1)
        vf20(3);
}

void T087cd02e::clear()
{
    check();
    m_32 = -1;
}

void h087cbf20(char *a, int b) __asm__("FUN_08780c34");
void f087cbf20(char *a, int b, int c) __asm__("FUN_087cbf20");

void f087cbf20(char *a, int b, int c)
{
    h087cbf20(a, b);
    h087cbf20(a + 40, c);
}

struct T087cbb94 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual int vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    void set(const long long &a, const long long &b, const int &c, const int &d, const int &e) __asm__("FUN_087cbb94");
    char m_4[20];
    long long m_24;
    long long m_32;
    int m_40;
    int m_44;
    int m_48;
};

void T087cbb94::set(const long long &a, const long long &b, const int &c, const int &d, const int &e)
{
    if (vf15() == 0) {
        vf23();
        m_24 = a;
        m_32 = b;
        m_40 = c;
        m_44 = d;
        m_48 = e;
    }
}
