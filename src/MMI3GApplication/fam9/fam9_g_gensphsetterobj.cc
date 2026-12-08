/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T0844c530 {
    bool eq(const T0844c530 &v) __asm__("FUN_08f700d4");
    int assign(const T0844c530 &v) __asm__("FUN_08f700b8");
    char m_raw[16];
};

struct S0844c530 {
    void set(const T0844c530 &v) __asm__("FUN_0844c530");
    void notify(unsigned id) __asm__("FUN_0844c26c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0844c530 &obj(int off) { return *(T0844c530 *)((char *)this + off); }
};

void S0844c530::set(const T0844c530 &v)
{
    if (word(240) != 2 || !obj(192).eq(v)) {
        obj(192).assign(v);
        notify(0xc0000000);
    }
}

struct T0844c5f0 {
    bool eq(const T0844c5f0 &v) __asm__("FUN_0844ba9c");
    int assign(const T0844c5f0 &v) __asm__("FUN_0844bb40");
    char m_raw[16];
};

struct S0844c5f0 {
    void set(const T0844c5f0 &v) __asm__("FUN_0844c5f0");
    void notify(unsigned id) __asm__("FUN_0844c26c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0844c5f0 &obj(int off) { return *(T0844c5f0 *)((char *)this + off); }
};

void S0844c5f0::set(const T0844c5f0 &v)
{
    if (word(232) != 2 || !obj(164).eq(v)) {
        obj(164).assign(v);
        notify(0xc0000004);
    }
}

struct T0844c650 {
    bool eq(const T0844c650 &v) __asm__("FUN_08f6ff98");
    int assign(const T0844c650 &v) __asm__("FUN_08f6ff7c");
    char m_raw[16];
};

struct S0844c650 {
    void set(const T0844c650 &v) __asm__("FUN_0844c650");
    void notify(unsigned id) __asm__("FUN_0844c26c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0844c650 &obj(int off) { return *(T0844c650 *)((char *)this + off); }
};

void S0844c650::set(const T0844c650 &v)
{
    if (word(228) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000002);
    }
}

struct T0844c70c {
    bool eq(const T0844c70c &v) __asm__("FUN_0844bc20");
    int assign(const T0844c70c &v) __asm__("FUN_0844c22c");
    char m_raw[16];
};

struct S0844c70c {
    void set(const T0844c70c &v) __asm__("FUN_0844c70c");
    void notify(unsigned id) __asm__("FUN_0844c26c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0844c70c &obj(int off) { return *(T0844c70c *)((char *)this + off); }
};

void S0844c70c::set(const T0844c70c &v)
{
    if (word(244) != 2 || !obj(204).eq(v)) {
        obj(204).assign(v);
        notify(0xc0000005);
    }
}

struct T084586f0 {
    bool eq(const T084586f0 &v) __asm__("FUN_0845796c");
    int assign(const T084586f0 &v) __asm__("FUN_08457b7c");
    char m_raw[16];
};

struct S084586f0 {
    void set(const T084586f0 &v) __asm__("FUN_084586f0");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084586f0 &obj(int off) { return *(T084586f0 *)((char *)this + off); }
};

void S084586f0::set(const T084586f0 &v)
{
    if (word(288) != 2 || !obj(208).eq(v)) {
        obj(208).assign(v);
        notify(0xc0000005);
    }
}

struct T084587b0 {
    bool eq(const T084587b0 &v) __asm__("FUN_084578c8");
    int assign(const T084587b0 &v) __asm__("FUN_08457a74");
    char m_raw[16];
};

struct S084587b0 {
    void set(const T084587b0 &v) __asm__("FUN_084587b0");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084587b0 &obj(int off) { return *(T084587b0 *)((char *)this + off); }
};

void S084587b0::set(const T084587b0 &v)
{
    if (word(280) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000004);
    }
}

struct T0845b790 {
    bool eq(const T0845b790 &v) __asm__("FUN_08f74344");
    int assign(const T0845b790 &v) __asm__("FUN_0845acb4");
    char m_raw[16];
};

struct S0845b790 {
    void set(const T0845b790 &v) __asm__("FUN_0845b790");
    void notify(unsigned id) __asm__("FUN_0845b56c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0845b790 &obj(int off) { return *(T0845b790 *)((char *)this + off); }
};

void S0845b790::set(const T0845b790 &v)
{
    if (word(228) != 2 || !obj(200).eq(v)) {
        obj(200).assign(v);
        notify(0xc0000005);
    }
}

struct T0845b8bc {
    bool eq(const T0845b8bc &v) __asm__("FUN_08f741e0");
    int assign(const T0845b8bc &v) __asm__("FUN_0845ac78");
    char m_raw[16];
};

struct S0845b8bc {
    void set(const T0845b8bc &v) __asm__("FUN_0845b8bc");
    void notify(unsigned id) __asm__("FUN_0845b56c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0845b8bc &obj(int off) { return *(T0845b8bc *)((char *)this + off); }
};

void S0845b8bc::set(const T0845b8bc &v)
{
    if (word(212) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000001);
    }
}

struct T084613c4 {
    bool eq(const T084613c4 &v) __asm__("FUN_0845fda4");
    int assign(const T084613c4 &v) __asm__("FUN_0845fd72");
    char m_raw[16];
};

struct S084613c4 {
    void set(const T084613c4 &v) __asm__("FUN_084613c4");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084613c4 &obj(int off) { return *(T084613c4 *)((char *)this + off); }
};

void S084613c4::set(const T084613c4 &v)
{
    if (word(336) != 2 || !obj(252).eq(v)) {
        obj(252).assign(v);
        notify(0xc000000b);
    }
}

struct T08461424 {
    bool eq(const T08461424 &v) __asm__("FUN_08f75df8");
    int assign(const T08461424 &v) __asm__("FUN_08f75db8");
    char m_raw[16];
};

struct S08461424 {
    void set(const T08461424 &v) __asm__("FUN_08461424");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08461424 &obj(int off) { return *(T08461424 *)((char *)this + off); }
};

void S08461424::set(const T08461424 &v)
{
    if (word(332) != 2 || !obj(228).eq(v)) {
        obj(228).assign(v);
        notify(0xc000000d);
    }
}

struct T08461484 {
    bool eq(const T08461484 &v) __asm__("FUN_08f75f5c");
    int assign(const T08461484 &v) __asm__("FUN_08f75f20");
    char m_raw[16];
};

struct S08461484 {
    void set(const T08461484 &v) __asm__("FUN_08461484");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08461484 &obj(int off) { return *(T08461484 *)((char *)this + off); }
};

void S08461484::set(const T08461484 &v)
{
    if (word(328) != 2 || !obj(208).eq(v)) {
        obj(208).assign(v);
        notify(0xc000000a);
    }
}

struct T0846158c {
    bool eq(const T0846158c &v) __asm__("FUN_0845fd0a");
    int assign(const T0846158c &v) __asm__("FUN_0845fcd0");
    char m_raw[16];
};

struct S0846158c {
    void set(const T0846158c &v) __asm__("FUN_0846158c");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846158c &obj(int off) { return *(T0846158c *)((char *)this + off); }
};

void S0846158c::set(const T0846158c &v)
{
    if (word(316) != 2 || !obj(168).eq(v)) {
        obj(168).assign(v);
        notify(0xc0000006);
    }
}

struct T0846e3b0 {
    bool eq(const T0846e3b0 &v) __asm__("FUN_0806d7e8");
    int assign(const T0846e3b0 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846e3b0 {
    void set(const T0846e3b0 &v) __asm__("FUN_0846e3b0");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e3b0 &obj(int off) { return *(T0846e3b0 *)((char *)this + off); }
};

void S0846e3b0::set(const T0846e3b0 &v)
{
    if (word(712) != 2 || !obj(576).eq(v)) {
        obj(576).assign(v);
        notify(0xc0000021);
    }
}

struct T0846e410 {
    bool eq(const T0846e410 &v) __asm__("FUN_0806d7e8");
    int assign(const T0846e410 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846e410 {
    void set(const T0846e410 &v) __asm__("FUN_0846e410");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e410 &obj(int off) { return *(T0846e410 *)((char *)this + off); }
};

void S0846e410::set(const T0846e410 &v)
{
    if (word(708) != 2 || !obj(572).eq(v)) {
        obj(572).assign(v);
        notify(0xc0000020);
    }
}

struct T0846e470 {
    bool eq(const T0846e470 &v) __asm__("FUN_0806d7e8");
    int assign(const T0846e470 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846e470 {
    void set(const T0846e470 &v) __asm__("FUN_0846e470");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e470 &obj(int off) { return *(T0846e470 *)((char *)this + off); }
};

void S0846e470::set(const T0846e470 &v)
{
    if (word(704) != 2 || !obj(568).eq(v)) {
        obj(568).assign(v);
        notify(0xc000001f);
    }
}

struct T0846e570 {
    bool eq(const T0846e570 &v) __asm__("FUN_08f7dcb4");
    int assign(const T0846e570 &v) __asm__("FUN_0846bb0c");
    char m_raw[16];
};

struct S0846e570 {
    void set(const T0846e570 &v) __asm__("FUN_0846e570");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e570 &obj(int off) { return *(T0846e570 *)((char *)this + off); }
};

void S0846e570::set(const T0846e570 &v)
{
    if (word(692) != 2 || !obj(524).eq(v)) {
        obj(524).assign(v);
        notify(0xc000001b);
    }
}

struct T0846e5d0 {
    bool eq(const T0846e5d0 &v) __asm__("FUN_0806d7e8");
    int assign(const T0846e5d0 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846e5d0 {
    void set(const T0846e5d0 &v) __asm__("FUN_0846e5d0");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e5d0 &obj(int off) { return *(T0846e5d0 *)((char *)this + off); }
};

void S0846e5d0::set(const T0846e5d0 &v)
{
    if (word(688) != 2 || !obj(520).eq(v)) {
        obj(520).assign(v);
        notify(0xc000001a);
    }
}

struct T0846e708 {
    bool eq(const T0846e708 &v) __asm__("FUN_0846ba04");
    int assign(const T0846e708 &v) __asm__("FUN_0846b9d6");
    char m_raw[16];
};

struct S0846e708 {
    void set(const T0846e708 &v) __asm__("FUN_0846e708");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e708 &obj(int off) { return *(T0846e708 *)((char *)this + off); }
};

void S0846e708::set(const T0846e708 &v)
{
    if (word(672) != 2 || !obj(492).eq(v)) {
        obj(492).assign(v);
        notify(0xc0000017);
    }
}

struct T0846e768 {
    bool eq(const T0846e768 &v) __asm__("FUN_0846b988");
    int assign(const T0846e768 &v) __asm__("FUN_0846b940");
    char m_raw[16];
};

struct S0846e768 {
    void set(const T0846e768 &v) __asm__("FUN_0846e768");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e768 &obj(int off) { return *(T0846e768 *)((char *)this + off); }
};

void S0846e768::set(const T0846e768 &v)
{
    if (word(664) != 2 || !obj(468).eq(v)) {
        obj(468).assign(v);
        notify(0xc0000014);
    }
}

struct T0846e7c8 {
    bool eq(const T0846e7c8 &v) __asm__("FUN_081481a8");
    int assign(const T0846e7c8 &v) __asm__("FUN_080d6bd4");
    char m_raw[16];
};

struct S0846e7c8 {
    void set(const T0846e7c8 &v) __asm__("FUN_0846e7c8");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e7c8 &obj(int off) { return *(T0846e7c8 *)((char *)this + off); }
};

void S0846e7c8::set(const T0846e7c8 &v)
{
    if (word(660) != 2 || !obj(452).eq(v)) {
        obj(452).assign(v);
        notify(0xc0000010);
    }
}

struct T0846e828 {
    bool eq(const T0846e828 &v) __asm__("FUN_081481a8");
    int assign(const T0846e828 &v) __asm__("FUN_080d6bd4");
    char m_raw[16];
};

struct S0846e828 {
    void set(const T0846e828 &v) __asm__("FUN_0846e828");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e828 &obj(int off) { return *(T0846e828 *)((char *)this + off); }
};

void S0846e828::set(const T0846e828 &v)
{
    if (word(656) != 2 || !obj(436).eq(v)) {
        obj(436).assign(v);
        notify(0xc000000f);
    }
}

struct T0846e888 {
    bool eq(const T0846e888 &v) __asm__("FUN_08f7e440");
    int assign(const T0846e888 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846e888 {
    void set(const T0846e888 &v) __asm__("FUN_0846e888");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e888 &obj(int off) { return *(T0846e888 *)((char *)this + off); }
};

void S0846e888::set(const T0846e888 &v)
{
    if (word(652) != 2 || !obj(392).eq(v)) {
        obj(392).assign(v);
        notify(0xc000000e);
    }
}

struct T0846e8e8 {
    bool eq(const T0846e8e8 &v) __asm__("FUN_08f7e440");
    int assign(const T0846e8e8 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846e8e8 {
    void set(const T0846e8e8 &v) __asm__("FUN_0846e8e8");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e8e8 &obj(int off) { return *(T0846e8e8 *)((char *)this + off); }
};

void S0846e8e8::set(const T0846e8e8 &v)
{
    if (word(648) != 2 || !obj(348).eq(v)) {
        obj(348).assign(v);
        notify(0xc000000d);
    }
}

struct T0846e948 {
    bool eq(const T0846e948 &v) __asm__("FUN_08f7e440");
    int assign(const T0846e948 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846e948 {
    void set(const T0846e948 &v) __asm__("FUN_0846e948");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e948 &obj(int off) { return *(T0846e948 *)((char *)this + off); }
};

void S0846e948::set(const T0846e948 &v)
{
    if (word(644) != 2 || !obj(304).eq(v)) {
        obj(304).assign(v);
        notify(0xc000000c);
    }
}

struct T0846e9a8 {
    bool eq(const T0846e9a8 &v) __asm__("FUN_08f7e440");
    int assign(const T0846e9a8 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846e9a8 {
    void set(const T0846e9a8 &v) __asm__("FUN_0846e9a8");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e9a8 &obj(int off) { return *(T0846e9a8 *)((char *)this + off); }
};

void S0846e9a8::set(const T0846e9a8 &v)
{
    if (word(640) != 2 || !obj(260).eq(v)) {
        obj(260).assign(v);
        notify(0xc000000b);
    }
}

struct T0846ea08 {
    bool eq(const T0846ea08 &v) __asm__("FUN_08f7e440");
    int assign(const T0846ea08 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846ea08 {
    void set(const T0846ea08 &v) __asm__("FUN_0846ea08");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846ea08 &obj(int off) { return *(T0846ea08 *)((char *)this + off); }
};

void S0846ea08::set(const T0846ea08 &v)
{
    if (word(636) != 2 || !obj(216).eq(v)) {
        obj(216).assign(v);
        notify(0xc0000016);
    }
}

struct T0846ea68 {
    bool eq(const T0846ea68 &v) __asm__("FUN_08f7e440");
    int assign(const T0846ea68 &v) __asm__("FUN_08f7e658");
    char m_raw[16];
};

struct S0846ea68 {
    void set(const T0846ea68 &v) __asm__("FUN_0846ea68");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846ea68 &obj(int off) { return *(T0846ea68 *)((char *)this + off); }
};

void S0846ea68::set(const T0846ea68 &v)
{
    if (word(632) != 2 || !obj(172).eq(v)) {
        obj(172).assign(v);
        notify(0xc000000a);
    }
}

struct T0846eb34 {
    bool eq(const T0846eb34 &v) __asm__("FUN_0806d7e8");
    int assign(const T0846eb34 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846eb34 {
    void set(const T0846eb34 &v) __asm__("FUN_0846eb34");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846eb34 &obj(int off) { return *(T0846eb34 *)((char *)this + off); }
};

void S0846eb34::set(const T0846eb34 &v)
{
    if (word(616) != 2 || !obj(156).eq(v)) {
        obj(156).assign(v);
        notify(0xc0000007);
    }
}

struct T0846edd0 {
    bool eq(const T0846edd0 &v) __asm__("FUN_0846c634");
    int assign(const T0846edd0 &v) __asm__("FUN_0846d860");
    char m_raw[16];
};

struct S0846edd0 {
    void set(const T0846edd0 &v) __asm__("FUN_0846edd0");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846edd0 &obj(int off) { return *(T0846edd0 *)((char *)this + off); }
};

void S0846edd0::set(const T0846edd0 &v)
{
    if (word(668) != 2 || !obj(476).eq(v)) {
        obj(476).assign(v);
        notify(0xc0000015);
    }
}

struct T08477280 {
    bool eq(const T08477280 &v) __asm__("FUN_0847575c");
    int assign(const T08477280 &v) __asm__("FUN_084767d4");
    char m_raw[16];
};

struct S08477280 {
    void set(const T08477280 &v) __asm__("FUN_08477280");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08477280 &obj(int off) { return *(T08477280 *)((char *)this + off); }
};

void S08477280::set(const T08477280 &v)
{
    if (word(588) != 2 || !obj(316).eq(v)) {
        obj(316).assign(v);
        notify(0xc0000011);
    }
}

struct T0847750c {
    bool eq(const T0847750c &v) __asm__("FUN_0807d8e4");
    int assign(const T0847750c &v) __asm__("FUN_0807d6b4");
    char m_raw[16];
};

struct S0847750c {
    void set(const T0847750c &v) __asm__("FUN_0847750c");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0847750c &obj(int off) { return *(T0847750c *)((char *)this + off); }
};

void S0847750c::set(const T0847750c &v)
{
    if (word(548) != 2 || !obj(232).eq(v)) {
        obj(232).assign(v);
        notify(0xc000000d);
    }
}

struct T084776f8 {
    bool eq(const T084776f8 &v) __asm__("FUN_08475800");
    int assign(const T084776f8 &v) __asm__("FUN_08476968");
    char m_raw[16];
};

struct S084776f8 {
    void set(const T084776f8 &v) __asm__("FUN_084776f8");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084776f8 &obj(int off) { return *(T084776f8 *)((char *)this + off); }
};

void S084776f8::set(const T084776f8 &v)
{
    if (word(612) != 2 || !obj(476).eq(v)) {
        obj(476).assign(v);
        notify(0xc0000017);
    }
}

struct T084d6fe0 {
    bool eq(const T084d6fe0 &v) __asm__("FUN_08f7c1b2");
    int assign(const T084d6fe0 &v) __asm__("FUN_08f7c156");
    char m_raw[16];
};

struct S084d6fe0 {
    void set(const T084d6fe0 &v) __asm__("FUN_084d6fe0");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084d6fe0 &obj(int off) { return *(T084d6fe0 *)((char *)this + off); }
};

void S084d6fe0::set(const T084d6fe0 &v)
{
    if (word(420) != 2 || !obj(328).eq(v)) {
        obj(328).assign(v);
        notify(0xc0000008);
    }
}

struct T084d7064 {
    bool eq(const T084d7064 &v) __asm__("FUN_08f7c78c");
    int assign(const T084d7064 &v) __asm__("FUN_08f7cb00");
    char m_raw[16];
};

struct S084d7064 {
    void set(const T084d7064 &v) __asm__("FUN_084d7064");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084d7064 &obj(int off) { return *(T084d7064 *)((char *)this + off); }
};

void S084d7064::set(const T084d7064 &v)
{
    if (word(412) != 2 || !obj(164).eq(v)) {
        obj(164).assign(v);
        notify(0xc0000006);
    }
}

struct T084d7104 {
    bool eq(const T084d7104 &v) __asm__("FUN_08f7c0f8");
    int assign(const T084d7104 &v) __asm__("FUN_08f7c098");
    char m_raw[16];
};

struct S084d7104 {
    void set(const T084d7104 &v) __asm__("FUN_084d7104");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084d7104 &obj(int off) { return *(T084d7104 *)((char *)this + off); }
};

void S084d7104::set(const T084d7104 &v)
{
    if (word(404) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000004);
    }
}

struct T084d71a4 {
    bool eq(const T084d71a4 &v) __asm__("FUN_08f7c004");
    int assign(const T084d71a4 &v) __asm__("FUN_08f7bf68");
    char m_raw[16];
};

struct S084d71a4 {
    void set(const T084d71a4 &v) __asm__("FUN_084d71a4");
    void notify(unsigned id) __asm__("FUN_084d6994");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084d71a4 &obj(int off) { return *(T084d71a4 *)((char *)this + off); }
};

void S084d71a4::set(const T084d71a4 &v)
{
    if (word(396) != 2 || !obj(128).eq(v)) {
        obj(128).assign(v);
        notify(0xc0000003);
    }
}
