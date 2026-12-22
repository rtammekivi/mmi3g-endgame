/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 */

struct S08455c10 {
    void set(const int & v) __asm__("FUN_08455c10");
    void notify(unsigned id) __asm__("FUN_08455b9c");
    struct Sub1 { char m_pad[48]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S08455c10::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S08458620 {
    void set(int v) __asm__("FUN_08458620");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &a1() { return *(int *)((char *)this + 300); }
    int &a2() { return *(int *)((char *)this + 240); }
};

void S08458620::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000006);
    }
}

struct S0845865c {
    void set(int v) __asm__("FUN_0845865c");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &a1() { return *(int *)((char *)this + 296); }
    int &a2() { return *(int *)((char *)this + 236); }
};

void S0845865c::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000001);
    }
}

struct S084588d0 {
    void set(int v) __asm__("FUN_084588d0");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &a1() { return *(int *)((char *)this + 268); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084588d0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0846166c {
    void set(const int & v) __asm__("FUN_0846166c");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &a1() { return *(int *)((char *)this + 304); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846166c::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S08461708 {
    void set(const int & v) __asm__("FUN_08461708");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &a1() { return *(int *)((char *)this + 296); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S08461708::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S084617a4 {
    void set(const int & v) __asm__("FUN_084617a4");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &a1() { return *(int *)((char *)this + 288); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084617a4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000007);
    }
}

struct S084655dc {
    void set(const int & v) __asm__("FUN_084655dc");
    void notify(unsigned id) __asm__("FUN_08465398");
    struct Sub1 { char m_pad[44]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[24]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S084655dc::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S0846ae90 {
    void set(int v) __asm__("FUN_0846ae90");
    void notify(unsigned id) __asm__("FUN_0846aca4");
    struct Sub1 { char m_pad[16]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0846ae90::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0846aecc {
    void set(int v) __asm__("FUN_0846aecc");
    void notify(unsigned id) __asm__("FUN_0846aca4");
    struct Sub1 { char m_pad[12]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0846aecc::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0846e4d0 {
    void set(unsigned char v) __asm__("FUN_0846e4d0");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 700); }
    unsigned char &a2() { return *(unsigned char *)((char *)this + 564); }
};

void S0846e4d0::set(unsigned char v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000001e);
    }
}

struct S0846e630 {
    void set(int v) __asm__("FUN_0846e630");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 684); }
    int &a2() { return *(int *)((char *)this + 516); }
};

void S0846e630::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000019);
    }
}

struct S0846e6c8 {
    void set(const int & v) __asm__("FUN_0846e6c8");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 676); }
    int &a2() { return *(int *)((char *)this + 504); }
};

void S0846e6c8::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000001d);
    }
}

struct S0846eb94 {
    void set(unsigned short v) __asm__("FUN_0846eb94");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 612); }
    unsigned short &a2() { return *(unsigned short *)((char *)this + 152); }
};

void S0846eb94::set(unsigned short v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000006);
    }
}

struct S0846ebf4 {
    void set(const int & v) __asm__("FUN_0846ebf4");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 604); }
    struct Sub2 { char m_pad[20]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846ebf4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0846ec34 {
    void set(const int & v) __asm__("FUN_0846ec34");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 600); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846ec34::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S0846ec74 {
    void set(const int & v) __asm__("FUN_0846ec74");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 596); }
    struct Sub2 { char m_pad[12]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846ec74::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0846ecb4 {
    void set(const int & v) __asm__("FUN_0846ecb4");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 592); }
    struct Sub2 { char m_pad[8]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846ecb4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000012);
    }
}

struct S0846ecf4 {
    void set(const int & v) __asm__("FUN_0846ecf4");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &a1() { return *(int *)((char *)this + 588); }
    struct Sub2 { char m_pad[4]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0846ecf4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S084771e4 {
    void set(const int & v) __asm__("FUN_084771e4");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 600); }
    int &a2() { return *(int *)((char *)this + 448); }
};

void S084771e4::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000014);
    }
}

struct S084772e0 {
    void set(unsigned char v) __asm__("FUN_084772e0");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 584); }
    unsigned char &a2() { return *(unsigned char *)((char *)this + 312); }
};

void S084772e0::set(unsigned char v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000010);
    }
}

struct S0847731c {
    void set(int v) __asm__("FUN_0847731c");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 580); }
    int &a2() { return *(int *)((char *)this + 308); }
};

void S0847731c::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000f);
    }
}

struct S08477358 {
    void set(const int & v) __asm__("FUN_08477358");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 576); }
    int &a2() { return *(int *)((char *)this + 304); }
};

void S08477358::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000e);
    }
}

struct S08477398 {
    void set(const int & v) __asm__("FUN_08477398");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 572); }
    int &a2() { return *(int *)((char *)this + 300); }
};

void S08477398::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000c);
    }
}

struct S0847745c {
    void set(unsigned char v) __asm__("FUN_0847745c");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 560); }
    unsigned char &a2() { return *(unsigned char *)((char *)this + 284); }
};

void S0847745c::set(unsigned char v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000009);
    }
}

struct S084774c8 {
    void set(const unsigned char & v) __asm__("FUN_084774c8");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 552); }
    unsigned char &a2() { return *(unsigned char *)((char *)this + 256); }
};

void S084774c8::set(const unsigned char & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000007);
    }
}

struct S0847756c {
    void set(unsigned char v) __asm__("FUN_0847756c");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 544); }
    unsigned char &a2() { return *(unsigned char *)((char *)this + 228); }
};

void S0847756c::set(unsigned char v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000006);
    }
}

struct S084775d8 {
    void set(const int & v) __asm__("FUN_084775d8");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 536); }
    int &a2() { return *(int *)((char *)this + 196); }
};

void S084775d8::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000003);
    }
}

struct S08477618 {
    void set(int v) __asm__("FUN_08477618");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 532); }
    int &a2() { return *(int *)((char *)this + 192); }
};

void S08477618::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000002);
    }
}

struct S08477654 {
    void set(int v) __asm__("FUN_08477654");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 528); }
    int &a2() { return *(int *)((char *)this + 188); }
};

void S08477654::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000001);
    }
}

struct S08477690 {
    void set(int v) __asm__("FUN_08477690");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &a1() { return *(int *)((char *)this + 524); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S08477690::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0847d868 {
    void set(int v) __asm__("FUN_0847d868");
    void notify(unsigned id) __asm__("FUN_0847d73c");
    struct Sub1 { char m_pad[4]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0847d868::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S084ce6b8 {
    void set(int v) __asm__("FUN_084ce6b8");
    void notify(unsigned id) __asm__("FUN_084ce5a4");
    struct Sub1 { char m_pad[4]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084ce6b8::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S084ce6f4 {
    void set(const int & v) __asm__("FUN_084ce6f4");
    void notify(unsigned id) __asm__("FUN_084ce5a4");
    struct Sub1 { char m_pad[60]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084ce6f4::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S084d1e64 {
    void set(int v) __asm__("FUN_084d1e64");
    void notify(unsigned id) __asm__("FUN_084d1c94");
    struct Sub1 { char m_pad[16]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084d1e64::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S084d1ea0 {
    void set(int v) __asm__("FUN_084d1ea0");
    void notify(unsigned id) __asm__("FUN_084d1c94");
    struct Sub1 { char m_pad[12]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084d1ea0::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S084d1f1c {
    void set(int v) __asm__("FUN_084d1f1c");
    void notify(unsigned id) __asm__("FUN_084d1c94");
    struct Sub1 { char m_pad[4]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084d1f1c::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S084d6e6c {
    void set(const int & v) __asm__("FUN_084d6e6c");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 444); }
    int &a2() { return *(int *)((char *)this + 384); }
};

void S084d6e6c::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000e);
    }
}

struct S084d6ee8 {
    void set(const int & v) __asm__("FUN_084d6ee8");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 436); }
    int &a2() { return *(int *)((char *)this + 376); }
};

void S084d6ee8::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000c);
    }
}

struct S084d6f28 {
    void set(const int & v) __asm__("FUN_084d6f28");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 432); }
    int &a2() { return *(int *)((char *)this + 372); }
};

void S084d6f28::set(const int & v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000b);
    }
}

struct S084d6f68 {
    void set(int v) __asm__("FUN_084d6f68");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 428); }
    int &a2() { return *(int *)((char *)this + 368); }
};

void S084d6f68::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc000000a);
    }
}

struct S084d6fa4 {
    void set(int v) __asm__("FUN_084d6fa4");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 424); }
    int &a2() { return *(int *)((char *)this + 364); }
};

void S084d6fa4::set(int v)
{
    if (a1() != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000009);
    }
}

struct S084d70c4 {
    void set(const int & v) __asm__("FUN_084d70c4");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 408); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S084d70c4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S084d7164 {
    void set(const int & v) __asm__("FUN_084d7164");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 400); }
    struct Sub2 { char m_pad[24]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S084d7164::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S084d7260 {
    void set(const int & v) __asm__("FUN_084d7260");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &a1() { return *(int *)((char *)this + 388); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S084d7260::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct T08477224 {
    int m_v[3];
};

struct S08477224 {
    void set(const T08477224 &v) __asm__("FUN_08477224");
    void notify(unsigned id) __asm__("FUN_084769a8");
    T08477224 &a2() { return *(T08477224 *)((char *)this + 436); }
};

void S08477224::set(const T08477224 &v)
{
    a2() = v;
    notify(0xc0000013);
}
