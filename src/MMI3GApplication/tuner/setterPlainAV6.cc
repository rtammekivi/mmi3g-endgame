/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S09174eb8 {
    void set(const int &v) __asm__("FUN_09174eb8");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[48]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09174eb8::set(const int &v)
{
    sub().m_v = v;
    notify(0xc000000a);
}

struct S09174f2c {
    void set(const int &v) __asm__("FUN_09174f2c");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[12]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09174f2c::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000007);
}

struct S09174f70 {
    void set(const int &v) __asm__("FUN_09174f70");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[4]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09174f70::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000005);
}

struct S09174f94 {
    void set(const int &v) __asm__("FUN_09174f94");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[60]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S09174f94::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000004);
}

struct S09174fb8 {
    void set(const int &v) __asm__("FUN_09174fb8");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[56]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S09174fb8::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000003);
}

struct S09174fdc {
    void set(const int &v) __asm__("FUN_09174fdc");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[52]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S09174fdc::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000002);
}

struct S09175000 {
    void set(const int &v) __asm__("FUN_09175000");
    void notify(unsigned id) __asm__("FUN_09174a68");
    struct Sub { char m_pad[48]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S09175000::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000001);
}

struct S091b1a18 {
    void set(const int &v) __asm__("FUN_091b1a18");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[32]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1a18::set(const int &v)
{
    sub().m_v = v;
    notify(0xc000000c);
}

struct S091b1a3c {
    void set(const int &v) __asm__("FUN_091b1a3c");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[28]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1a3c::set(const int &v)
{
    sub().m_v = v;
    notify(0xc000000a);
}

struct S091b1a60 {
    void set(const int &v) __asm__("FUN_091b1a60");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[24]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1a60::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000009);
}

struct S091b1a84 {
    void set(const int &v) __asm__("FUN_091b1a84");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[20]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1a84::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000008);
}

struct S091b1aa8 {
    void set(const int &v) __asm__("FUN_091b1aa8");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[16]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1aa8::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000007);
}

struct S091b1acc {
    void set(const int &v) __asm__("FUN_091b1acc");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[12]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1acc::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000006);
}

struct S091b1af0 {
    void set(const int &v) __asm__("FUN_091b1af0");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[8]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1af0::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000005);
}

struct S091b1b14 {
    void set(const int &v) __asm__("FUN_091b1b14");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[4]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091b1b14::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000004);
}

struct S091b1b38 {
    void set(const int &v) __asm__("FUN_091b1b38");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[60]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091b1b38::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000003);
}

struct S091b1b5c {
    void set(const int &v) __asm__("FUN_091b1b5c");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[56]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091b1b5c::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000002);
}

struct S091b1b80 {
    void set(const int &v) __asm__("FUN_091b1b80");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[52]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091b1b80::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000001);
}

struct S091b1ba4 {
    void set(const int &v) __asm__("FUN_091b1ba4");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[48]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091b1ba4::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000000);
}

struct S091b1bc8 {
    void set(const int &v) __asm__("FUN_091b1bc8");
    void notify(unsigned id) __asm__("FUN_091b1610");
    struct Sub { char m_pad[44]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091b1bc8::set(const int &v)
{
    sub().m_v = v;
    notify(0xc000000b);
}

struct S091c6470 {
    void set(const int &v) __asm__("FUN_091c6470");
    void notify(unsigned id) __asm__("FUN_091c63b0");
    struct Sub { char m_pad[48]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091c6470::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000001);
}

struct S091c955c {
    void set(const int &v) __asm__("FUN_091c955c");
    void notify(unsigned id) __asm__("FUN_091c94e8");
    struct Sub { char m_pad[44]; int m_v; };
    Sub &sub() { return *(Sub *)((char *)this + 64); }
};

void S091c955c::set(const int &v)
{
    sub().m_v = v;
    notify(0xc0000000);
}

