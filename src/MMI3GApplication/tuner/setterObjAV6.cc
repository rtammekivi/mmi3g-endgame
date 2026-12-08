/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T09084628 {
    bool eq(const T09084628 &v) __asm__("FUN_081d7d04");
    int assign(const T09084628 &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S09084628 {
    void set(const T09084628 &v) __asm__("FUN_09084628");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09084628 &obj(int off) { return *(T09084628 *)((char *)this + off); }
};

void S09084628::set(const T09084628 &v)
{
    if (word(228) != 2 || !obj(168).eq(v)) {
        obj(168).assign(v);
        notify(0xc0000008);
    }
}

struct T09084688 {
    bool eq(const T09084688 &v) __asm__("FUN_0806d7e8");
    int assign(const T09084688 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S09084688 {
    void set(const T09084688 &v) __asm__("FUN_09084688");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09084688 &obj(int off) { return *(T09084688 *)((char *)this + off); }
};

void S09084688::set(const T09084688 &v)
{
    if (word(224) != 2 || !obj(164).eq(v)) {
        obj(164).assign(v);
        notify(0xc0000007);
    }
}

struct T090846e8 {
    bool eq(const T090846e8 &v) __asm__("FUN_081d7d04");
    int assign(const T090846e8 &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S090846e8 {
    void set(const T090846e8 &v) __asm__("FUN_090846e8");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T090846e8 &obj(int off) { return *(T090846e8 *)((char *)this + off); }
};

void S090846e8::set(const T090846e8 &v)
{
    if (word(220) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000006);
    }
}

struct T09084748 {
    bool eq(const T09084748 &v) __asm__("FUN_0806d7e8");
    int assign(const T09084748 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S09084748 {
    void set(const T09084748 &v) __asm__("FUN_09084748");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09084748 &obj(int off) { return *(T09084748 *)((char *)this + off); }
};

void S09084748::set(const T09084748 &v)
{
    if (word(216) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000005);
    }
}

struct T090847a8 {
    bool eq(const T090847a8 &v) __asm__("FUN_0806d7e8");
    int assign(const T090847a8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S090847a8 {
    void set(const T090847a8 &v) __asm__("FUN_090847a8");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T090847a8 &obj(int off) { return *(T090847a8 *)((char *)this + off); }
};

void S090847a8::set(const T090847a8 &v)
{
    if (word(212) != 2 || !obj(140).eq(v)) {
        obj(140).assign(v);
        notify(0xc0000004);
    }
}

struct T09084808 {
    bool eq(const T09084808 &v) __asm__("FUN_0806d7e8");
    int assign(const T09084808 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S09084808 {
    void set(const T09084808 &v) __asm__("FUN_09084808");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09084808 &obj(int off) { return *(T09084808 *)((char *)this + off); }
};

void S09084808::set(const T09084808 &v)
{
    if (word(208) != 2 || !obj(136).eq(v)) {
        obj(136).assign(v);
        notify(0xc000000c);
    }
}

struct T09142464 {
    bool eq(const T09142464 &v) __asm__("FUN_09142078");
    int assign(const T09142464 &v) __asm__("FUN_08985b70");
    char m_raw[16];
};

struct S09142464 {
    void set(const T09142464 &v) __asm__("FUN_09142464");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09142464 &obj(int off) { return *(T09142464 *)((char *)this + off); }
};

void S09142464::set(const T09142464 &v)
{
    if (word(360) != 2 || !obj(292).eq(v)) {
        obj(292).assign(v);
        notify(0xc0000005);
    }
}

struct T091424c4 {
    bool eq(const T091424c4 &v) __asm__("FUN_09142078");
    int assign(const T091424c4 &v) __asm__("FUN_08985b70");
    char m_raw[16];
};

struct S091424c4 {
    void set(const T091424c4 &v) __asm__("FUN_091424c4");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091424c4 &obj(int off) { return *(T091424c4 *)((char *)this + off); }
};

void S091424c4::set(const T091424c4 &v)
{
    if (word(356) != 2 || !obj(256).eq(v)) {
        obj(256).assign(v);
        notify(0xc0000006);
    }
}

struct T09142524 {
    bool eq(const T09142524 &v) __asm__("FUN_09142078");
    int assign(const T09142524 &v) __asm__("FUN_08985b70");
    char m_raw[16];
};

struct S09142524 {
    void set(const T09142524 &v) __asm__("FUN_09142524");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09142524 &obj(int off) { return *(T09142524 *)((char *)this + off); }
};

void S09142524::set(const T09142524 &v)
{
    if (word(352) != 2 || !obj(220).eq(v)) {
        obj(220).assign(v);
        notify(0xc0000004);
    }
}

struct T09142584 {
    bool eq(const T09142584 &v) __asm__("FUN_09142078");
    int assign(const T09142584 &v) __asm__("FUN_08985b70");
    char m_raw[16];
};

struct S09142584 {
    void set(const T09142584 &v) __asm__("FUN_09142584");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09142584 &obj(int off) { return *(T09142584 *)((char *)this + off); }
};

void S09142584::set(const T09142584 &v)
{
    if (word(348) != 2 || !obj(184).eq(v)) {
        obj(184).assign(v);
        notify(0xc0000003);
    }
}

struct T091425e4 {
    bool eq(const T091425e4 &v) __asm__("FUN_09142078");
    int assign(const T091425e4 &v) __asm__("FUN_08985b70");
    char m_raw[16];
};

struct S091425e4 {
    void set(const T091425e4 &v) __asm__("FUN_091425e4");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091425e4 &obj(int off) { return *(T091425e4 *)((char *)this + off); }
};

void S091425e4::set(const T091425e4 &v)
{
    if (word(344) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000002);
    }
}

struct T09146860 {
    bool eq(const T09146860 &v) __asm__("FUN_09144494");
    int assign(const T09146860 &v) __asm__("FUN_09144454");
    char m_raw[16];
};

struct S09146860 {
    void set(const T09146860 &v) __asm__("FUN_09146860");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09146860 &obj(int off) { return *(T09146860 *)((char *)this + off); }
};

void S09146860::set(const T09146860 &v)
{
    if (word(736) != 2 || !obj(544).eq(v)) {
        obj(544).assign(v);
        notify(0xc000002c);
    }
}

struct T091468fc {
    bool eq(const T091468fc &v) __asm__("FUN_0914484c");
    int assign(const T091468fc &v) __asm__("FUN_0914481a");
    char m_raw[16];
};

struct S091468fc {
    void set(const T091468fc &v) __asm__("FUN_091468fc");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091468fc &obj(int off) { return *(T091468fc *)((char *)this + off); }
};

void S091468fc::set(const T091468fc &v)
{
    if (word(728) != 2 || !obj(524).eq(v)) {
        obj(524).assign(v);
        notify(0xc000002a);
    }
}

struct T0914695c {
    bool eq(const T0914695c &v) __asm__("FUN_0914469e");
    int assign(const T0914695c &v) __asm__("FUN_09144654");
    char m_raw[16];
};

struct S0914695c {
    void set(const T0914695c &v) __asm__("FUN_0914695c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914695c &obj(int off) { return *(T0914695c *)((char *)this + off); }
};

void S0914695c::set(const T0914695c &v)
{
    if (word(724) != 2 || !obj(504).eq(v)) {
        obj(504).assign(v);
        notify(0xc0000029);
    }
}

struct T091469bc {
    bool eq(const T091469bc &v) __asm__("FUN_0914469e");
    int assign(const T091469bc &v) __asm__("FUN_09144654");
    char m_raw[16];
};

struct S091469bc {
    void set(const T091469bc &v) __asm__("FUN_091469bc");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091469bc &obj(int off) { return *(T091469bc *)((char *)this + off); }
};

void S091469bc::set(const T091469bc &v)
{
    if (word(720) != 2 || !obj(484).eq(v)) {
        obj(484).assign(v);
        notify(0xc0000028);
    }
}

struct T09146a1c {
    bool eq(const T09146a1c &v) __asm__("FUN_0914469e");
    int assign(const T09146a1c &v) __asm__("FUN_09144654");
    char m_raw[16];
};

struct S09146a1c {
    void set(const T09146a1c &v) __asm__("FUN_09146a1c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09146a1c &obj(int off) { return *(T09146a1c *)((char *)this + off); }
};

void S09146a1c::set(const T09146a1c &v)
{
    if (word(716) != 2 || !obj(464).eq(v)) {
        obj(464).assign(v);
        notify(0xc0000027);
    }
}

struct T09146c5c {
    bool eq(const T09146c5c &v) __asm__("FUN_09144742");
    int assign(const T09146c5c &v) __asm__("FUN_091446fa");
    char m_raw[16];
};

struct S09146c5c {
    void set(const T09146c5c &v) __asm__("FUN_09146c5c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09146c5c &obj(int off) { return *(T09146c5c *)((char *)this + off); }
};

void S09146c5c::set(const T09146c5c &v)
{
    if (word(680) != 2 || !obj(416).eq(v)) {
        obj(416).assign(v);
        notify(0xc000000e);
    }
}

struct T09146e6c {
    bool eq(const T09146e6c &v) __asm__("FUN_091445e2");
    int assign(const T09146e6c &v) __asm__("FUN_0914458e");
    char m_raw[16];
};

struct S09146e6c {
    void set(const T09146e6c &v) __asm__("FUN_09146e6c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09146e6c &obj(int off) { return *(T09146e6c *)((char *)this + off); }
};

void S09146e6c::set(const T09146e6c &v)
{
    if (word(648) != 2 || !obj(360).eq(v)) {
        obj(360).assign(v);
        notify(0xc0000016);
    }
}

struct T09146ecc {
    bool eq(const T09146ecc &v) __asm__("FUN_091447c8");
    int assign(const T09146ecc &v) __asm__("FUN_09144796");
    char m_raw[16];
};

struct S09146ecc {
    void set(const T09146ecc &v) __asm__("FUN_09146ecc");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09146ecc &obj(int off) { return *(T09146ecc *)((char *)this + off); }
};

void S09146ecc::set(const T09146ecc &v)
{
    if (word(644) != 2 || !obj(344).eq(v)) {
        obj(344).assign(v);
        notify(0xc0000022);
    }
}

struct T09147098 {
    bool eq(const T09147098 &v) __asm__("FUN_09144540");
    int assign(const T09147098 &v) __asm__("FUN_09144512");
    char m_raw[16];
};

struct S09147098 {
    void set(const T09147098 &v) __asm__("FUN_09147098");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09147098 &obj(int off) { return *(T09147098 *)((char *)this + off); }
};

void S09147098::set(const T09147098 &v)
{
    if (word(616) != 2 || !obj(308).eq(v)) {
        obj(308).assign(v);
        notify(0xc000000d);
    }
}

struct T091470f8 {
    bool eq(const T091470f8 &v) __asm__("FUN_09144540");
    int assign(const T091470f8 &v) __asm__("FUN_09144512");
    char m_raw[16];
};

struct S091470f8 {
    void set(const T091470f8 &v) __asm__("FUN_091470f8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091470f8 &obj(int off) { return *(T091470f8 *)((char *)this + off); }
};

void S091470f8::set(const T091470f8 &v)
{
    if (word(612) != 2 || !obj(296).eq(v)) {
        obj(296).assign(v);
        notify(0xc000000c);
    }
}

struct T09147158 {
    bool eq(const T09147158 &v) __asm__("FUN_09144540");
    int assign(const T09147158 &v) __asm__("FUN_09144512");
    char m_raw[16];
};

struct S09147158 {
    void set(const T09147158 &v) __asm__("FUN_09147158");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09147158 &obj(int off) { return *(T09147158 *)((char *)this + off); }
};

void S09147158::set(const T09147158 &v)
{
    if (word(608) != 2 || !obj(284).eq(v)) {
        obj(284).assign(v);
        notify(0xc000000b);
    }
}

struct T091471b8 {
    bool eq(const T091471b8 &v) __asm__("FUN_09144540");
    int assign(const T091471b8 &v) __asm__("FUN_09144512");
    char m_raw[16];
};

struct S091471b8 {
    void set(const T091471b8 &v) __asm__("FUN_091471b8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091471b8 &obj(int off) { return *(T091471b8 *)((char *)this + off); }
};

void S091471b8::set(const T091471b8 &v)
{
    if (word(604) != 2 || !obj(272).eq(v)) {
        obj(272).assign(v);
        notify(0xc0000003);
    }
}

struct T09147318 {
    bool eq(const T09147318 &v) __asm__("FUN_09144494");
    int assign(const T09147318 &v) __asm__("FUN_09144454");
    char m_raw[16];
};

struct S09147318 {
    void set(const T09147318 &v) __asm__("FUN_09147318");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09147318 &obj(int off) { return *(T09147318 *)((char *)this + off); }
};

void S09147318::set(const T09147318 &v)
{
    if (word(584) != 2 || !obj(240).eq(v)) {
        obj(240).assign(v);
        notify(0xc0000001);
    }
}

struct T0914d6e4 {
    bool eq(const T0914d6e4 &v) __asm__("FUN_0914b89e");
    int assign(const T0914d6e4 &v) __asm__("FUN_0914b864");
    char m_raw[16];
};

struct S0914d6e4 {
    void set(const T0914d6e4 &v) __asm__("FUN_0914d6e4");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914d6e4 &obj(int off) { return *(T0914d6e4 *)((char *)this + off); }
};

void S0914d6e4::set(const T0914d6e4 &v)
{
    if (word(648) != 2 || !obj(480).eq(v)) {
        obj(480).assign(v);
        notify(0xc000001e);
    }
}

struct T0914d744 {
    bool eq(const T0914d744 &v) __asm__("FUN_0914b822");
    int assign(const T0914d744 &v) __asm__("FUN_0914b7e4");
    char m_raw[16];
};

struct S0914d744 {
    void set(const T0914d744 &v) __asm__("FUN_0914d744");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914d744 &obj(int off) { return *(T0914d744 *)((char *)this + off); }
};

void S0914d744::set(const T0914d744 &v)
{
    if (word(644) != 2 || !obj(472).eq(v)) {
        obj(472).assign(v);
        notify(0xc000001d);
    }
}

struct T0914d81c {
    bool eq(const T0914d81c &v) __asm__("FUN_0914b796");
    int assign(const T0914d81c &v) __asm__("FUN_0914b750");
    char m_raw[16];
};

struct S0914d81c {
    void set(const T0914d81c &v) __asm__("FUN_0914d81c");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914d81c &obj(int off) { return *(T0914d81c *)((char *)this + off); }
};

void S0914d81c::set(const T0914d81c &v)
{
    if (word(632) != 2 || !obj(448).eq(v)) {
        obj(448).assign(v);
        notify(0xc000001a);
    }
}

struct T0914d96c {
    bool eq(const T0914d96c &v) __asm__("FUN_0914b69a");
    int assign(const T0914d96c &v) __asm__("FUN_0914b640");
    char m_raw[16];
};

struct S0914d96c {
    void set(const T0914d96c &v) __asm__("FUN_0914d96c");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914d96c &obj(int off) { return *(T0914d96c *)((char *)this + off); }
};

void S0914d96c::set(const T0914d96c &v)
{
    if (word(612) != 2 || !obj(376).eq(v)) {
        obj(376).assign(v);
        notify(0xc0000015);
    }
}

struct T0914da08 {
    bool eq(const T0914da08 &v) __asm__("FUN_0914b53c");
    int assign(const T0914da08 &v) __asm__("FUN_0914b506");
    char m_raw[16];
};

struct S0914da08 {
    void set(const T0914da08 &v) __asm__("FUN_0914da08");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914da08 &obj(int off) { return *(T0914da08 *)((char *)this + off); }
};

void S0914da08::set(const T0914da08 &v)
{
    if (word(604) != 2 || !obj(352).eq(v)) {
        obj(352).assign(v);
        notify(0xc0000013);
    }
}

struct T0914da68 {
    bool eq(const T0914da68 &v) __asm__("FUN_0914b5d0");
    int assign(const T0914da68 &v) __asm__("FUN_0914b59a");
    char m_raw[16];
};

struct S0914da68 {
    void set(const T0914da68 &v) __asm__("FUN_0914da68");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914da68 &obj(int off) { return *(T0914da68 *)((char *)this + off); }
};

void S0914da68::set(const T0914da68 &v)
{
    if (word(600) != 2 || !obj(332).eq(v)) {
        obj(332).assign(v);
        notify(0xc0000012);
    }
}

struct T0914dac8 {
    bool eq(const T0914dac8 &v) __asm__("FUN_0914b49e");
    int assign(const T0914dac8 &v) __asm__("FUN_0914b464");
    char m_raw[16];
};

struct S0914dac8 {
    void set(const T0914dac8 &v) __asm__("FUN_0914dac8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914dac8 &obj(int off) { return *(T0914dac8 *)((char *)this + off); }
};

void S0914dac8::set(const T0914dac8 &v)
{
    if (word(596) != 2 || !obj(308).eq(v)) {
        obj(308).assign(v);
        notify(0xc0000011);
    }
}

struct T0914db28 {
    bool eq(const T0914db28 &v) __asm__("FUN_0914b3fa");
    int assign(const T0914db28 &v) __asm__("FUN_0914b3c0");
    char m_raw[16];
};

struct S0914db28 {
    void set(const T0914db28 &v) __asm__("FUN_0914db28");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914db28 &obj(int off) { return *(T0914db28 *)((char *)this + off); }
};

void S0914db28::set(const T0914db28 &v)
{
    if (word(592) != 2 || !obj(284).eq(v)) {
        obj(284).assign(v);
        notify(0xc0000010);
    }
}

struct T0914db88 {
    bool eq(const T0914db88 &v) __asm__("FUN_0914b356");
    int assign(const T0914db88 &v) __asm__("FUN_0914b31c");
    char m_raw[16];
};

struct S0914db88 {
    void set(const T0914db88 &v) __asm__("FUN_0914db88");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914db88 &obj(int off) { return *(T0914db88 *)((char *)this + off); }
};

void S0914db88::set(const T0914db88 &v)
{
    if (word(588) != 2 || !obj(260).eq(v)) {
        obj(260).assign(v);
        notify(0xc000000f);
    }
}

struct T0914dbe8 {
    bool eq(const T0914dbe8 &v) __asm__("FUN_0914b2ac");
    int assign(const T0914dbe8 &v) __asm__("FUN_0914b260");
    char m_raw[16];
};

struct S0914dbe8 {
    void set(const T0914dbe8 &v) __asm__("FUN_0914dbe8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914dbe8 &obj(int off) { return *(T0914dbe8 *)((char *)this + off); }
};

void S0914dbe8::set(const T0914dbe8 &v)
{
    if (word(584) != 2 || !obj(220).eq(v)) {
        obj(220).assign(v);
        notify(0xc000000e);
    }
}

struct T0914dc48 {
    bool eq(const T0914dc48 &v) __asm__("FUN_0914b152");
    int assign(const T0914dc48 &v) __asm__("FUN_0914b110");
    char m_raw[16];
};

struct S0914dc48 {
    void set(const T0914dc48 &v) __asm__("FUN_0914dc48");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0914dc48 &obj(int off) { return *(T0914dc48 *)((char *)this + off); }
};

void S0914dc48::set(const T0914dc48 &v)
{
    if (word(580) != 2 || !obj(188).eq(v)) {
        obj(188).assign(v);
        notify(0xc000000d);
    }
}

struct T09151998 {
    bool eq(const T09151998 &v) __asm__("FUN_0915449c");
    int assign(const T09151998 &v) __asm__("FUN_09154476");
    char m_raw[16];
};

struct S09151998 {
    void set(const T09151998 &v) __asm__("FUN_09151998");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09151998 &obj(int off) { return *(T09151998 *)((char *)this + off); }
};

void S09151998::set(const T09151998 &v)
{
    if (word(308) != 2 || !obj(228).eq(v)) {
        obj(228).assign(v);
        notify(0xc0000012);
    }
}

struct T09151af4 {
    bool eq(const T09151af4 &v) __asm__("FUN_0915443e");
    int assign(const T09151af4 &v) __asm__("FUN_09154414");
    char m_raw[16];
};

struct S09151af4 {
    void set(const T09151af4 &v) __asm__("FUN_09151af4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09151af4 &obj(int off) { return *(T09151af4 *)((char *)this + off); }
};

void S09151af4::set(const T09151af4 &v)
{
    if (word(288) != 2 || !obj(204).eq(v)) {
        obj(204).assign(v);
        notify(0xc000000b);
    }
}

struct T09151c14 {
    bool eq(const T09151c14 &v) __asm__("FUN_091543c6");
    int assign(const T09151c14 &v) __asm__("FUN_09154394");
    char m_raw[16];
};

struct S09151c14 {
    void set(const T09151c14 &v) __asm__("FUN_09151c14");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09151c14 &obj(int off) { return *(T09151c14 *)((char *)this + off); }
};

void S09151c14::set(const T09151c14 &v)
{
    if (word(272) != 2 || !obj(176).eq(v)) {
        obj(176).assign(v);
        notify(0xc000000a);
    }
}

struct T09151d74 {
    bool eq(const T09151d74 &v) __asm__("FUN_0915429e");
    int assign(const T09151d74 &v) __asm__("FUN_0915426c");
    char m_raw[16];
};

struct S09151d74 {
    void set(const T09151d74 &v) __asm__("FUN_09151d74");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09151d74 &obj(int off) { return *(T09151d74 *)((char *)this + off); }
};

void S09151d74::set(const T09151d74 &v)
{
    if (word(252) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000008);
    }
}

struct T09156a24 {
    bool eq(const T09156a24 &v) __asm__("FUN_0806d7e8");
    int assign(const T09156a24 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S09156a24 {
    void set(const T09156a24 &v) __asm__("FUN_09156a24");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156a24 &obj(int off) { return *(T09156a24 *)((char *)this + off); }
};

void S09156a24::set(const T09156a24 &v)
{
    if (word(548) != 2 || !obj(456).eq(v)) {
        obj(456).assign(v);
        notify(0xc0000015);
    }
}

struct T09156a84 {
    bool eq(const T09156a84 &v) __asm__("FUN_0915516e");
    int assign(const T09156a84 &v) __asm__("FUN_0915510c");
    char m_raw[16];
};

struct S09156a84 {
    void set(const T09156a84 &v) __asm__("FUN_09156a84");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156a84 &obj(int off) { return *(T09156a84 *)((char *)this + off); }
};

void S09156a84::set(const T09156a84 &v)
{
    if (word(544) != 2 || !obj(392).eq(v)) {
        obj(392).assign(v);
        notify(0xc0000014);
    }
}

struct T09156ae4 {
    bool eq(const T09156ae4 &v) __asm__("FUN_09155052");
    int assign(const T09156ae4 &v) __asm__("FUN_09154fea");
    char m_raw[16];
};

struct S09156ae4 {
    void set(const T09156ae4 &v) __asm__("FUN_09156ae4");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156ae4 &obj(int off) { return *(T09156ae4 *)((char *)this + off); }
};

void S09156ae4::set(const T09156ae4 &v)
{
    if (word(540) != 2 || !obj(344).eq(v)) {
        obj(344).assign(v);
        notify(0xc0000013);
    }
}

struct T09156b44 {
    bool eq(const T09156b44 &v) __asm__("FUN_09154f74");
    int assign(const T09156b44 &v) __asm__("FUN_09154f3a");
    char m_raw[16];
};

struct S09156b44 {
    void set(const T09156b44 &v) __asm__("FUN_09156b44");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156b44 &obj(int off) { return *(T09156b44 *)((char *)this + off); }
};

void S09156b44::set(const T09156b44 &v)
{
    if (word(536) != 2 || !obj(320).eq(v)) {
        obj(320).assign(v);
        notify(0xc0000012);
    }
}

struct T09156ba4 {
    bool eq(const T09156ba4 &v) __asm__("FUN_09154ee4");
    int assign(const T09156ba4 &v) __asm__("FUN_09154eb2");
    char m_raw[16];
};

struct S09156ba4 {
    void set(const T09156ba4 &v) __asm__("FUN_09156ba4");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156ba4 &obj(int off) { return *(T09156ba4 *)((char *)this + off); }
};

void S09156ba4::set(const T09156ba4 &v)
{
    if (word(532) != 2 || !obj(304).eq(v)) {
        obj(304).assign(v);
        notify(0xc0000011);
    }
}

struct T09156e80 {
    bool eq(const T09156e80 &v) __asm__("FUN_09154e62");
    int assign(const T09156e80 &v) __asm__("FUN_09154e16");
    char m_raw[16];
};

struct S09156e80 {
    void set(const T09156e80 &v) __asm__("FUN_09156e80");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156e80 &obj(int off) { return *(T09156e80 *)((char *)this + off); }
};

void S09156e80::set(const T09156e80 &v)
{
    if (word(488) != 2 || !obj(252).eq(v)) {
        obj(252).assign(v);
        notify(0xc0000008);
    }
}

struct T09156ee0 {
    bool eq(const T09156ee0 &v) __asm__("FUN_09154cbe");
    int assign(const T09156ee0 &v) __asm__("FUN_09154c46");
    char m_raw[16];
};

struct S09156ee0 {
    void set(const T09156ee0 &v) __asm__("FUN_09156ee0");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156ee0 &obj(int off) { return *(T09156ee0 *)((char *)this + off); }
};

void S09156ee0::set(const T09156ee0 &v)
{
    if (word(484) != 2 || !obj(188).eq(v)) {
        obj(188).assign(v);
        notify(0xc0000005);
    }
}

struct T09156f40 {
    bool eq(const T09156f40 &v) __asm__("FUN_09154bbe");
    int assign(const T09156f40 &v) __asm__("FUN_09154b6c");
    char m_raw[16];
};

struct S09156f40 {
    void set(const T09156f40 &v) __asm__("FUN_09156f40");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156f40 &obj(int off) { return *(T09156f40 *)((char *)this + off); }
};

void S09156f40::set(const T09156f40 &v)
{
    if (word(480) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000004);
    }
}

struct T09156fa0 {
    bool eq(const T09156fa0 &v) __asm__("FUN_09154af6");
    int assign(const T09156fa0 &v) __asm__("FUN_09154a98");
    char m_raw[16];
};

struct S09156fa0 {
    void set(const T09156fa0 &v) __asm__("FUN_09156fa0");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09156fa0 &obj(int off) { return *(T09156fa0 *)((char *)this + off); }
};

void S09156fa0::set(const T09156fa0 &v)
{
    if (word(476) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000003);
    }
}

struct T09157000 {
    bool eq(const T09157000 &v) __asm__("FUN_09154a36");
    int assign(const T09157000 &v) __asm__("FUN_091549e8");
    char m_raw[16];
};

struct S09157000 {
    void set(const T09157000 &v) __asm__("FUN_09157000");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09157000 &obj(int off) { return *(T09157000 *)((char *)this + off); }
};

void S09157000::set(const T09157000 &v)
{
    if (word(472) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000002);
    }
}

struct T09157060 {
    bool eq(const T09157060 &v) __asm__("FUN_09154928");
    int assign(const T09157060 &v) __asm__("FUN_091548f2");
    char m_raw[16];
};

struct S09157060 {
    void set(const T09157060 &v) __asm__("FUN_09157060");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09157060 &obj(int off) { return *(T09157060 *)((char *)this + off); }
};

void S09157060::set(const T09157060 &v)
{
    if (word(468) != 2 || !obj(128).eq(v)) {
        obj(128).assign(v);
        notify(0xc0000001);
    }
}

struct T0915a99c {
    bool eq(const T0915a99c &v) __asm__("FUN_09159d8e");
    int assign(const T0915a99c &v) __asm__("FUN_09159d40");
    char m_raw[16];
};

struct S0915a99c {
    void set(const T0915a99c &v) __asm__("FUN_0915a99c");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0915a99c &obj(int off) { return *(T0915a99c *)((char *)this + off); }
};

void S0915a99c::set(const T0915a99c &v)
{
    if (word(256) != 2 || !obj(172).eq(v)) {
        obj(172).assign(v);
        notify(0xc000000b);
    }
}

struct T0915d87c {
    bool eq(const T0915d87c &v) __asm__("FUN_0915ca40");
    int assign(const T0915d87c &v) __asm__("FUN_0915ca12");
    char m_raw[16];
};

struct S0915d87c {
    void set(const T0915d87c &v) __asm__("FUN_0915d87c");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0915d87c &obj(int off) { return *(T0915d87c *)((char *)this + off); }
};

void S0915d87c::set(const T0915d87c &v)
{
    if (word(276) != 2 || !obj(204).eq(v)) {
        obj(204).assign(v);
        notify(0xc000000c);
    }
}

struct T0915d998 {
    bool eq(const T0915d998 &v) __asm__("FUN_0915c9c2");
    int assign(const T0915d998 &v) __asm__("FUN_0915c990");
    char m_raw[16];
};

struct S0915d998 {
    void set(const T0915d998 &v) __asm__("FUN_0915d998");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0915d998 &obj(int off) { return *(T0915d998 *)((char *)this + off); }
};

void S0915d998::set(const T0915d998 &v)
{
    if (word(260) != 2 || !obj(176).eq(v)) {
        obj(176).assign(v);
        notify(0xc0000008);
    }
}

struct T0915d9f8 {
    bool eq(const T0915d9f8 &v) __asm__("FUN_0915c93e");
    int assign(const T0915d9f8 &v) __asm__("FUN_0915c90c");
    char m_raw[16];
};

struct S0915d9f8 {
    void set(const T0915d9f8 &v) __asm__("FUN_0915d9f8");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0915d9f8 &obj(int off) { return *(T0915d9f8 *)((char *)this + off); }
};

void S0915d9f8::set(const T0915d9f8 &v)
{
    if (word(256) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000007);
    }
}

struct T09161698 {
    bool eq(const T09161698 &v) __asm__("FUN_0915fe36");
    int assign(const T09161698 &v) __asm__("FUN_0915fe00");
    char m_raw[16];
};

struct S09161698 {
    void set(const T09161698 &v) __asm__("FUN_09161698");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09161698 &obj(int off) { return *(T09161698 *)((char *)this + off); }
};

void S09161698::set(const T09161698 &v)
{
    if (word(348) != 2 || !obj(232).eq(v)) {
        obj(232).assign(v);
        notify(0xc000000d);
    }
}

struct T09161824 {
    bool eq(const T09161824 &v) __asm__("FUN_0915fdb8");
    int assign(const T09161824 &v) __asm__("FUN_0915fd8a");
    char m_raw[16];
};

struct S09161824 {
    void set(const T09161824 &v) __asm__("FUN_09161824");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09161824 &obj(int off) { return *(T09161824 *)((char *)this + off); }
};

void S09161824::set(const T09161824 &v)
{
    if (word(324) != 2 || !obj(212).eq(v)) {
        obj(212).assign(v);
        notify(0xc0000004);
    }
}

struct T09161884 {
    bool eq(const T09161884 &v) __asm__("FUN_0915fd3a");
    int assign(const T09161884 &v) __asm__("FUN_0915fcf4");
    char m_raw[16];
};

struct S09161884 {
    void set(const T09161884 &v) __asm__("FUN_09161884");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09161884 &obj(int off) { return *(T09161884 *)((char *)this + off); }
};

void S09161884::set(const T09161884 &v)
{
    if (word(320) != 2 || !obj(196).eq(v)) {
        obj(196).assign(v);
        notify(0xc0000003);
    }
}

struct T09161960 {
    bool eq(const T09161960 &v) __asm__("FUN_0915fc2c");
    int assign(const T09161960 &v) __asm__("FUN_0915fbc8");
    char m_raw[16];
};

struct S09161960 {
    void set(const T09161960 &v) __asm__("FUN_09161960");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09161960 &obj(int off) { return *(T09161960 *)((char *)this + off); }
};

void S09161960::set(const T09161960 &v)
{
    if (word(308) != 2 || !obj(132).eq(v)) {
        obj(132).assign(v);
        notify(0xc0000002);
    }
}

struct T09164554 {
    bool eq(const T09164554 &v) __asm__("FUN_09166974");
    int assign(const T09164554 &v) __asm__("FUN_09166916");
    char m_raw[16];
};

struct S09164554 {
    void set(const T09164554 &v) __asm__("FUN_09164554");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09164554 &obj(int off) { return *(T09164554 *)((char *)this + off); }
};

void S09164554::set(const T09164554 &v)
{
    if (word(340) != 2 || !obj(200).eq(v)) {
        obj(200).assign(v);
        notify(0xc0000006);
    }
}

struct T09171998 {
    bool eq(const T09171998 &v) __asm__("FUN_0917116a");
    int assign(const T09171998 &v) __asm__("FUN_09171140");
    char m_raw[16];
};

struct S09171998 {
    void set(const T09171998 &v) __asm__("FUN_09171998");
    void notify(unsigned id) __asm__("FUN_0917173c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09171998 &obj(int off) { return *(T09171998 *)((char *)this + off); }
};

void S09171998::set(const T09171998 &v)
{
    if (word(196) != 2 || !obj(164).eq(v)) {
        obj(164).assign(v);
        notify(0xc0000005);
    }
}

struct T091719f8 {
    bool eq(const T091719f8 &v) __asm__("FUN_0917116a");
    int assign(const T091719f8 &v) __asm__("FUN_09171140");
    char m_raw[16];
};

struct S091719f8 {
    void set(const T091719f8 &v) __asm__("FUN_091719f8");
    void notify(unsigned id) __asm__("FUN_0917173c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091719f8 &obj(int off) { return *(T091719f8 *)((char *)this + off); }
};

void S091719f8::set(const T091719f8 &v)
{
    if (word(192) != 2 || !obj(156).eq(v)) {
        obj(156).assign(v);
        notify(0xc0000004);
    }
}

struct T09171a58 {
    bool eq(const T09171a58 &v) __asm__("FUN_0917116a");
    int assign(const T09171a58 &v) __asm__("FUN_09171140");
    char m_raw[16];
};

struct S09171a58 {
    void set(const T09171a58 &v) __asm__("FUN_09171a58");
    void notify(unsigned id) __asm__("FUN_0917173c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09171a58 &obj(int off) { return *(T09171a58 *)((char *)this + off); }
};

void S09171a58::set(const T09171a58 &v)
{
    if (word(188) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000003);
    }
}

struct T0918d170 {
    bool eq(const T0918d170 &v) __asm__("FUN_0918cd30");
    int assign(const T0918d170 &v) __asm__("FUN_0918ce30");
    char m_raw[16];
};

struct S0918d170 {
    void set(const T0918d170 &v) __asm__("FUN_0918d170");
    void notify(unsigned id) __asm__("FUN_0918cf44");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0918d170 &obj(int off) { return *(T0918d170 *)((char *)this + off); }
};

void S0918d170::set(const T0918d170 &v)
{
    if (word(260) != 2 || !obj(176).eq(v)) {
        obj(176).assign(v);
        notify(0xc0000002);
    }
}

struct T091a7a54 {
    bool eq(const T091a7a54 &v) __asm__("FUN_0806d7e8");
    int assign(const T091a7a54 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S091a7a54 {
    void set(const T091a7a54 &v) __asm__("FUN_091a7a54");
    void notify(unsigned id) __asm__("FUN_091a77ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091a7a54 &obj(int off) { return *(T091a7a54 *)((char *)this + off); }
};

void S091a7a54::set(const T091a7a54 &v)
{
    if (word(224) != 2 || !obj(196).eq(v)) {
        obj(196).assign(v);
        notify(0xc0000005);
    }
}

struct T091a7be4 {
    bool eq(const T091a7be4 &v) __asm__("FUN_091a70c8");
    int assign(const T091a7be4 &v) __asm__("FUN_08964190");
    char m_raw[16];
};

struct S091a7be4 {
    void set(const T091a7be4 &v) __asm__("FUN_091a7be4");
    void notify(unsigned id) __asm__("FUN_091a77ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091a7be4 &obj(int off) { return *(T091a7be4 *)((char *)this + off); }
};

void S091a7be4::set(const T091a7be4 &v)
{
    if (word(216) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000003);
    }
}

struct T091b40dc {
    bool eq(const T091b40dc &v) __asm__("FUN_081d7d04");
    int assign(const T091b40dc &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S091b40dc {
    void set(const T091b40dc &v) __asm__("FUN_091b40dc");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b40dc &obj(int off) { return *(T091b40dc *)((char *)this + off); }
};

void S091b40dc::set(const T091b40dc &v)
{
    if (word(504) != 2 || !obj(408).eq(v)) {
        obj(408).assign(v);
        notify(0xc0000013);
    }
}

struct T091b4318 {
    bool eq(const T091b4318 &v) __asm__("FUN_091b2a34");
    int assign(const T091b4318 &v) __asm__("FUN_08732f30");
    char m_raw[16];
};

struct S091b4318 {
    void set(const T091b4318 &v) __asm__("FUN_091b4318");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4318 &obj(int off) { return *(T091b4318 *)((char *)this + off); }
};

void S091b4318::set(const T091b4318 &v)
{
    if (word(464) != 2 || !obj(220).eq(v)) {
        obj(220).assign(v);
        notify(0xc0000007);
    }
}

struct T091b4378 {
    bool eq(const T091b4378 &v) __asm__("FUN_08736a50");
    int assign(const T091b4378 &v) __asm__("FUN_08736984");
    char m_raw[16];
};

struct S091b4378 {
    void set(const T091b4378 &v) __asm__("FUN_091b4378");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4378 &obj(int off) { return *(T091b4378 *)((char *)this + off); }
};

void S091b4378::set(const T091b4378 &v)
{
    if (word(460) != 2 || !obj(180).eq(v)) {
        obj(180).assign(v);
        notify(0xc000000c);
    }
}

struct T091b4418 {
    bool eq(const T091b4418 &v) __asm__("FUN_08736910");
    int assign(const T091b4418 &v) __asm__("FUN_0873688c");
    char m_raw[16];
};

struct S091b4418 {
    void set(const T091b4418 &v) __asm__("FUN_091b4418");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4418 &obj(int off) { return *(T091b4418 *)((char *)this + off); }
};

void S091b4418::set(const T091b4418 &v)
{
    if (word(452) != 2 || !obj(164).eq(v)) {
        obj(164).assign(v);
        notify(0xc0000004);
    }
}

struct T091b4478 {
    bool eq(const T091b4478 &v) __asm__("FUN_08736bfc");
    int assign(const T091b4478 &v) __asm__("FUN_08736b74");
    char m_raw[16];
};

struct S091b4478 {
    void set(const T091b4478 &v) __asm__("FUN_091b4478");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4478 &obj(int off) { return *(T091b4478 *)((char *)this + off); }
};

void S091b4478::set(const T091b4478 &v)
{
    if (word(448) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000002);
    }
}

struct T091b4514 {
    bool eq(const T091b4514 &v) __asm__("FUN_0873684a");
    int assign(const T091b4514 &v) __asm__("FUN_0873680a");
    char m_raw[16];
};

struct S091b4514 {
    void set(const T091b4514 &v) __asm__("FUN_091b4514");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4514 &obj(int off) { return *(T091b4514 *)((char *)this + off); }
};

void S091b4514::set(const T091b4514 &v)
{
    if (word(440) != 2 || !obj(136).eq(v)) {
        obj(136).assign(v);
        notify(0xc0000001);
    }
}

struct T091b4574 {
    bool eq(const T091b4574 &v) __asm__("FUN_087367ce");
    int assign(const T091b4574 &v) __asm__("FUN_0873678e");
    char m_raw[16];
};

struct S091b4574 {
    void set(const T091b4574 &v) __asm__("FUN_091b4574");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4574 &obj(int off) { return *(T091b4574 *)((char *)this + off); }
};

void S091b4574::set(const T091b4574 &v)
{
    if (word(436) != 2 || !obj(128).eq(v)) {
        obj(128).assign(v);
        notify(0xc000000f);
    }
}

struct T091b4670 {
    bool eq(const T091b4670 &v) __asm__("FUN_091b2ad8");
    int assign(const T091b4670 &v) __asm__("FUN_0873307c");
    char m_raw[16];
};

struct S091b4670 {
    void set(const T091b4670 &v) __asm__("FUN_091b4670");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b4670 &obj(int off) { return *(T091b4670 *)((char *)this + off); }
};

void S091b4670::set(const T091b4670 &v)
{
    if (word(468) != 2 || !obj(264).eq(v)) {
        obj(264).assign(v);
        notify(0xc0000008);
    }
}

struct T091bcaec {
    bool eq(const T091bcaec &v) __asm__("FUN_081d7d04");
    int assign(const T091bcaec &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S091bcaec {
    void set(const T091bcaec &v) __asm__("FUN_091bcaec");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091bcaec &obj(int off) { return *(T091bcaec *)((char *)this + off); }
};

void S091bcaec::set(const T091bcaec &v)
{
    if (word(220) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000006);
    }
}

struct T091bcb4c {
    bool eq(const T091bcb4c &v) __asm__("FUN_081d7d04");
    int assign(const T091bcb4c &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S091bcb4c {
    void set(const T091bcb4c &v) __asm__("FUN_091bcb4c");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091bcb4c &obj(int off) { return *(T091bcb4c *)((char *)this + off); }
};

void S091bcb4c::set(const T091bcb4c &v)
{
    if (word(216) != 2 || !obj(136).eq(v)) {
        obj(136).assign(v);
        notify(0xc0000005);
    }
}
