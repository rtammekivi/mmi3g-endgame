/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S090845b0 {
    void set(unsigned short v) __asm__("FUN_090845b0");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned short &val(int off) { return *(unsigned short *)((char *)this + off); }
};

void S090845b0::set(unsigned short v)
{
    if (word(236) != 2 || val(186) != v) {
        val(186) = v;
        notify(0xc000000a);
    }
}

struct S090845ec {
    void set(unsigned short v) __asm__("FUN_090845ec");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned short &val(int off) { return *(unsigned short *)((char *)this + off); }
};

void S090845ec::set(unsigned short v)
{
    if (word(232) != 2 || val(184) != v) {
        val(184) = v;
        notify(0xc0000009);
    }
}

struct S091468c0 {
    void set(int v) __asm__("FUN_091468c0");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091468c0::set(int v)
{
    if (word(732) != 2 || val(540) != v) {
        val(540) = v;
        notify(0xc000002b);
    }
}

struct S09146a7c {
    void set(int v) __asm__("FUN_09146a7c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146a7c::set(int v)
{
    if (word(712) != 2 || val(460) != v) {
        val(460) = v;
        notify(0xc0000020);
    }
}

struct S09146ab8 {
    void set(int v) __asm__("FUN_09146ab8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146ab8::set(int v)
{
    if (word(708) != 2 || val(456) != v) {
        val(456) = v;
        notify(0xc000001f);
    }
}

struct S09146af4 {
    void set(int v) __asm__("FUN_09146af4");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146af4::set(int v)
{
    if (word(704) != 2 || val(452) != v) {
        val(452) = v;
        notify(0xc000001e);
    }
}

struct S09146b30 {
    void set(int v) __asm__("FUN_09146b30");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146b30::set(int v)
{
    if (word(700) != 2 || val(448) != v) {
        val(448) = v;
        notify(0xc000001d);
    }
}

struct S09146b6c {
    void set(int v) __asm__("FUN_09146b6c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146b6c::set(int v)
{
    if (word(696) != 2 || val(444) != v) {
        val(444) = v;
        notify(0xc000001c);
    }
}

struct S09146ba8 {
    void set(int v) __asm__("FUN_09146ba8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146ba8::set(int v)
{
    if (word(692) != 2 || val(440) != v) {
        val(440) = v;
        notify(0xc000001b);
    }
}

struct S09146be4 {
    void set(int v) __asm__("FUN_09146be4");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146be4::set(int v)
{
    if (word(688) != 2 || val(436) != v) {
        val(436) = v;
        notify(0xc000001a);
    }
}

struct S09146c20 {
    void set(int v) __asm__("FUN_09146c20");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146c20::set(int v)
{
    if (word(684) != 2 || val(432) != v) {
        val(432) = v;
        notify(0xc0000019);
    }
}

struct S09146cbc {
    void set(const int & v) __asm__("FUN_09146cbc");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146cbc::set(const int & v)
{
    if (word(676) != 2 || val(412) != v) {
        val(412) = v;
        notify(0xc0000018);
    }
}

struct S09146cfc {
    void set(int v) __asm__("FUN_09146cfc");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146cfc::set(int v)
{
    if (word(672) != 2 || val(408) != v) {
        val(408) = v;
        notify(0xc0000017);
    }
}

struct S09146d38 {
    void set(const int & v) __asm__("FUN_09146d38");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146d38::set(const int & v)
{
    if (word(668) != 2 || val(404) != v) {
        val(404) = v;
        notify(0xc0000015);
    }
}

struct S09146d78 {
    void set(const int & v) __asm__("FUN_09146d78");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146d78::set(const int & v)
{
    if (word(664) != 2 || val(400) != v) {
        val(400) = v;
        notify(0xc0000014);
    }
}

struct S09146db8 {
    void set(int v) __asm__("FUN_09146db8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146db8::set(int v)
{
    if (word(660) != 2 || val(396) != v) {
        val(396) = v;
        notify(0xc0000026);
    }
}

struct S09146df4 {
    void set(int v) __asm__("FUN_09146df4");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146df4::set(int v)
{
    if (word(656) != 2 || val(392) != v) {
        val(392) = v;
        notify(0xc0000025);
    }
}

struct S09146e30 {
    void set(int v) __asm__("FUN_09146e30");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146e30::set(int v)
{
    if (word(652) != 2 || val(388) != v) {
        val(388) = v;
        notify(0xc0000024);
    }
}

struct S09146f2c {
    void set(const int & v) __asm__("FUN_09146f2c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146f2c::set(const int & v)
{
    if (word(640) != 2 || val(340) != v) {
        val(340) = v;
        notify(0xc0000023);
    }
}

struct S09146f6c {
    void set(int v) __asm__("FUN_09146f6c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146f6c::set(int v)
{
    if (word(636) != 2 || val(336) != v) {
        val(336) = v;
        notify(0xc0000013);
    }
}

struct S09146fa8 {
    void set(int v) __asm__("FUN_09146fa8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146fa8::set(int v)
{
    if (word(632) != 2 || val(332) != v) {
        val(332) = v;
        notify(0xc0000012);
    }
}

struct S09146fe4 {
    void set(int v) __asm__("FUN_09146fe4");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09146fe4::set(int v)
{
    if (word(628) != 2 || val(328) != v) {
        val(328) = v;
        notify(0xc0000011);
    }
}

struct S09147020 {
    void set(int v) __asm__("FUN_09147020");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09147020::set(int v)
{
    if (word(624) != 2 || val(324) != v) {
        val(324) = v;
        notify(0xc0000010);
    }
}

struct S0914705c {
    void set(int v) __asm__("FUN_0914705c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914705c::set(int v)
{
    if (word(620) != 2 || val(320) != v) {
        val(320) = v;
        notify(0xc000000f);
    }
}

struct S09147218 {
    void set(const int & v) __asm__("FUN_09147218");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09147218::set(const int & v)
{
    if (word(600) != 2 || val(268) != v) {
        val(268) = v;
        notify(0xc000000a);
    }
}

struct S09147258 {
    void set(const int & v) __asm__("FUN_09147258");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09147258::set(const int & v)
{
    if (word(596) != 2 || val(264) != v) {
        val(264) = v;
        notify(0xc0000009);
    }
}

struct S09147298 {
    void set(const int & v) __asm__("FUN_09147298");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09147298::set(const int & v)
{
    if (word(592) != 2 || val(260) != v) {
        val(260) = v;
        notify(0xc0000008);
    }
}

struct S091472d8 {
    void set(const int & v) __asm__("FUN_091472d8");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091472d8::set(const int & v)
{
    if (word(588) != 2 || val(256) != v) {
        val(256) = v;
        notify(0xc0000002);
    }
}

struct S09147378 {
    void set(int v) __asm__("FUN_09147378");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09147378::set(int v)
{
    if (word(580) != 2 || val(236) != v) {
        val(236) = v;
        notify(0xc0000007);
    }
}

struct S091473b4 {
    void set(int v) __asm__("FUN_091473b4");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091473b4::set(int v)
{
    if (word(576) != 2 || val(232) != v) {
        val(232) = v;
        notify(0xc0000006);
    }
}

struct S091473f0 {
    void set(int v) __asm__("FUN_091473f0");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091473f0::set(int v)
{
    if (word(572) != 2 || val(228) != v) {
        val(228) = v;
        notify(0xc0000005);
    }
}

struct S0914742c {
    void set(int v) __asm__("FUN_0914742c");
    void notify(unsigned id) __asm__("FUN_09145a24");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914742c::set(int v)
{
    if (word(568) != 2 || val(224) != v) {
        val(224) = v;
        notify(0xc0000000);
    }
}

struct S0914d578 {
    void set(const int & v) __asm__("FUN_0914d578");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d578::set(const int & v)
{
    if (word(672) != 2 || val(524) != v) {
        val(524) = v;
        notify(0xc0000024);
    }
}

struct S0914d5b8 {
    void set(int v) __asm__("FUN_0914d5b8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d5b8::set(int v)
{
    if (word(668) != 2 || val(520) != v) {
        val(520) = v;
        notify(0xc0000023);
    }
}

struct S0914d5f4 {
    void set(int v) __asm__("FUN_0914d5f4");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d5f4::set(int v)
{
    if (word(664) != 2 || val(516) != v) {
        val(516) = v;
        notify(0xc0000021);
    }
}

struct S0914d630 {
    void set(int v) __asm__("FUN_0914d630");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d630::set(int v)
{
    if (word(660) != 2 || val(512) != v) {
        val(512) = v;
        notify(0xc0000020);
    }
}

struct S0914d66c {
    void set(int v) __asm__("FUN_0914d66c");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d66c::set(int v)
{
    if (word(656) != 2 || val(508) != v) {
        val(508) = v;
        notify(0xc0000022);
    }
}

struct S0914d6a8 {
    void set(int v) __asm__("FUN_0914d6a8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d6a8::set(int v)
{
    if (word(652) != 2 || val(504) != v) {
        val(504) = v;
        notify(0xc000001f);
    }
}

struct S0914d7a4 {
    void set(int v) __asm__("FUN_0914d7a4");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d7a4::set(int v)
{
    if (word(640) != 2 || val(468) != v) {
        val(468) = v;
        notify(0xc000001c);
    }
}

struct S0914d7e0 {
    void set(int v) __asm__("FUN_0914d7e0");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d7e0::set(int v)
{
    if (word(636) != 2 || val(464) != v) {
        val(464) = v;
        notify(0xc000001b);
    }
}

struct S0914d87c {
    void set(int v) __asm__("FUN_0914d87c");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d87c::set(int v)
{
    if (word(628) != 2 || val(444) != v) {
        val(444) = v;
        notify(0xc0000019);
    }
}

struct S0914d8b8 {
    void set(int v) __asm__("FUN_0914d8b8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d8b8::set(int v)
{
    if (word(624) != 2 || val(440) != v) {
        val(440) = v;
        notify(0xc0000018);
    }
}

struct S0914d8f4 {
    void set(int v) __asm__("FUN_0914d8f4");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d8f4::set(int v)
{
    if (word(620) != 2 || val(436) != v) {
        val(436) = v;
        notify(0xc0000017);
    }
}

struct S0914d930 {
    void set(int v) __asm__("FUN_0914d930");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d930::set(int v)
{
    if (word(616) != 2 || val(432) != v) {
        val(432) = v;
        notify(0xc0000016);
    }
}

struct S0914d9cc {
    void set(int v) __asm__("FUN_0914d9cc");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0914d9cc::set(int v)
{
    if (word(608) != 2 || val(372) != v) {
        val(372) = v;
        notify(0xc0000014);
    }
}

struct S0915195c {
    void set(int v) __asm__("FUN_0915195c");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915195c::set(int v)
{
    if (word(312) != 2 || val(232) != v) {
        val(232) = v;
        notify(0xc0000013);
    }
}

struct S091519f8 {
    void set(const int & v) __asm__("FUN_091519f8");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091519f8::set(const int & v)
{
    if (word(304) != 2 || val(224) != v) {
        val(224) = v;
        notify(0xc0000011);
    }
}

struct S09151a38 {
    void set(int v) __asm__("FUN_09151a38");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151a38::set(int v)
{
    if (word(300) != 2 || val(220) != v) {
        val(220) = v;
        notify(0xc0000010);
    }
}

struct S09151a74 {
    void set(const int & v) __asm__("FUN_09151a74");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151a74::set(const int & v)
{
    if (word(296) != 2 || val(216) != v) {
        val(216) = v;
        notify(0xc0000007);
    }
}

struct S09151ab4 {
    void set(const int & v) __asm__("FUN_09151ab4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151ab4::set(const int & v)
{
    if (word(292) != 2 || val(212) != v) {
        val(212) = v;
        notify(0xc0000006);
    }
}

struct S09151b54 {
    void set(const int & v) __asm__("FUN_09151b54");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151b54::set(const int & v)
{
    if (word(284) != 2 || val(200) != v) {
        val(200) = v;
        notify(0xc0000002);
    }
}

struct S09151b94 {
    void set(const int & v) __asm__("FUN_09151b94");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151b94::set(const int & v)
{
    if (word(280) != 2 || val(196) != v) {
        val(196) = v;
        notify(0xc0000001);
    }
}

struct S09151bd4 {
    void set(const int & v) __asm__("FUN_09151bd4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09151bd4::set(const int & v)
{
    if (word(276) != 2 || val(192) != v) {
        val(192) = v;
        notify(0xc0000000);
    }
}

struct S091569e8 {
    void set(int v) __asm__("FUN_091569e8");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091569e8::set(int v)
{
    if (word(552) != 2 || val(460) != v) {
        val(460) = v;
        notify(0xc0000016);
    }
}

struct S09156c04 {
    void set(const int & v) __asm__("FUN_09156c04");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156c04::set(const int & v)
{
    if (word(528) != 2 || val(300) != v) {
        val(300) = v;
        notify(0xc0000010);
    }
}

struct S09156c44 {
    void set(const int & v) __asm__("FUN_09156c44");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156c44::set(const int & v)
{
    if (word(524) != 2 || val(296) != v) {
        val(296) = v;
        notify(0xc000000f);
    }
}

struct S09156c84 {
    void set(const int & v) __asm__("FUN_09156c84");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156c84::set(const int & v)
{
    if (word(520) != 2 || val(292) != v) {
        val(292) = v;
        notify(0xc000000e);
    }
}

struct S09156cc4 {
    void set(const int & v) __asm__("FUN_09156cc4");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156cc4::set(const int & v)
{
    if (word(516) != 2 || val(288) != v) {
        val(288) = v;
        notify(0xc000000d);
    }
}

struct S09156d04 {
    void set(const int & v) __asm__("FUN_09156d04");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156d04::set(const int & v)
{
    if (word(512) != 2 || val(284) != v) {
        val(284) = v;
        notify(0xc000000c);
    }
}

struct S09156d44 {
    void set(const int & v) __asm__("FUN_09156d44");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156d44::set(const int & v)
{
    if (word(508) != 2 || val(280) != v) {
        val(280) = v;
        notify(0xc000000b);
    }
}

struct S09156d84 {
    void set(const int & v) __asm__("FUN_09156d84");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156d84::set(const int & v)
{
    if (word(504) != 2 || val(276) != v) {
        val(276) = v;
        notify(0xc000000a);
    }
}

struct S09156dc4 {
    void set(const int & v) __asm__("FUN_09156dc4");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156dc4::set(const int & v)
{
    if (word(500) != 2 || val(272) != v) {
        val(272) = v;
        notify(0xc0000007);
    }
}

struct S09156e04 {
    void set(const int & v) __asm__("FUN_09156e04");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156e04::set(const int & v)
{
    if (word(496) != 2 || val(268) != v) {
        val(268) = v;
        notify(0xc0000006);
    }
}

struct S09156e44 {
    void set(int v) __asm__("FUN_09156e44");
    void notify(unsigned id) __asm__("FUN_0915625c");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09156e44::set(int v)
{
    if (word(492) != 2 || val(264) != v) {
        val(264) = v;
        notify(0xc0000009);
    }
}

struct S0915a830 {
    void set(int v) __asm__("FUN_0915a830");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a830::set(int v)
{
    if (word(280) != 2 || val(216) != v) {
        val(216) = v;
        notify(0xc0000004);
    }
}

struct S0915a86c {
    void set(int v) __asm__("FUN_0915a86c");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a86c::set(int v)
{
    if (word(276) != 2 || val(212) != v) {
        val(212) = v;
        notify(0xc000000c);
    }
}

struct S0915a8a8 {
    void set(int v) __asm__("FUN_0915a8a8");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a8a8::set(int v)
{
    if (word(272) != 2 || val(208) != v) {
        val(208) = v;
        notify(0xc0000002);
    }
}

struct S0915a8e4 {
    void set(const int & v) __asm__("FUN_0915a8e4");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a8e4::set(const int & v)
{
    if (word(268) != 2 || val(204) != v) {
        val(204) = v;
        notify(0xc0000000);
    }
}

struct S0915a924 {
    void set(int v) __asm__("FUN_0915a924");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a924::set(int v)
{
    if (word(264) != 2 || val(200) != v) {
        val(200) = v;
        notify(0xc0000001);
    }
}

struct S0915a960 {
    void set(int v) __asm__("FUN_0915a960");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915a960::set(int v)
{
    if (word(260) != 2 || val(196) != v) {
        val(196) = v;
        notify(0xc0000003);
    }
}

struct S0915d7bc {
    void set(const int & v) __asm__("FUN_0915d7bc");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d7bc::set(const int & v)
{
    if (word(288) != 2 || val(224) != v) {
        val(224) = v;
        notify(0xc000000f);
    }
}

struct S0915d7fc {
    void set(const int & v) __asm__("FUN_0915d7fc");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d7fc::set(const int & v)
{
    if (word(284) != 2 || val(220) != v) {
        val(220) = v;
        notify(0xc000000e);
    }
}

struct S0915d83c {
    void set(const int & v) __asm__("FUN_0915d83c");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d83c::set(const int & v)
{
    if (word(280) != 2 || val(216) != v) {
        val(216) = v;
        notify(0xc000000d);
    }
}

struct S0915d8dc {
    void set(const int & v) __asm__("FUN_0915d8dc");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d8dc::set(const int & v)
{
    if (word(272) != 2 || val(200) != v) {
        val(200) = v;
        notify(0xc000000b);
    }
}

struct S0915d91c {
    void set(const int & v) __asm__("FUN_0915d91c");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d91c::set(const int & v)
{
    if (word(268) != 2 || val(196) != v) {
        val(196) = v;
        notify(0xc000000a);
    }
}

struct S0915d95c {
    void set(int v) __asm__("FUN_0915d95c");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0915d95c::set(int v)
{
    if (word(264) != 2 || val(192) != v) {
        val(192) = v;
        notify(0xc0000009);
    }
}

struct S0916141c {
    void set(int v) __asm__("FUN_0916141c");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0916141c::set(int v)
{
    if (word(392) != 2 || val(292) != v) {
        val(292) = v;
        notify(0xc0000018);
    }
}

struct S09161458 {
    void set(int v) __asm__("FUN_09161458");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09161458::set(int v)
{
    if (word(388) != 2 || val(288) != v) {
        val(288) = v;
        notify(0xc0000017);
    }
}

struct S09161494 {
    void set(int v) __asm__("FUN_09161494");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09161494::set(int v)
{
    if (word(384) != 2 || val(284) != v) {
        val(284) = v;
        notify(0xc0000016);
    }
}

struct S091614d0 {
    void set(int v) __asm__("FUN_091614d0");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091614d0::set(int v)
{
    if (word(380) != 2 || val(280) != v) {
        val(280) = v;
        notify(0xc0000015);
    }
}

struct S0916150c {
    void set(int v) __asm__("FUN_0916150c");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0916150c::set(int v)
{
    if (word(376) != 2 || val(276) != v) {
        val(276) = v;
        notify(0xc0000014);
    }
}

struct S09161568 {
    void set(int v) __asm__("FUN_09161568");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09161568::set(int v)
{
    if (word(368) != 2 || val(268) != v) {
        val(268) = v;
        notify(0xc0000012);
    }
}

struct S091615a4 {
    void set(int v) __asm__("FUN_091615a4");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091615a4::set(int v)
{
    if (word(364) != 2 || val(264) != v) {
        val(264) = v;
        notify(0xc0000011);
    }
}

struct S091615e0 {
    void set(int v) __asm__("FUN_091615e0");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091615e0::set(int v)
{
    if (word(360) != 2 || val(260) != v) {
        val(260) = v;
        notify(0xc0000010);
    }
}

struct S0916161c {
    void set(int v) __asm__("FUN_0916161c");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0916161c::set(int v)
{
    if (word(356) != 2 || val(256) != v) {
        val(256) = v;
        notify(0xc000000f);
    }
}

struct S09161658 {
    void set(const int & v) __asm__("FUN_09161658");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09161658::set(const int & v)
{
    if (word(352) != 2 || val(252) != v) {
        val(252) = v;
        notify(0xc000000e);
    }
}

struct S091616f8 {
    void set(int v) __asm__("FUN_091616f8");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091616f8::set(int v)
{
    if (word(344) != 2 || val(228) != v) {
        val(228) = v;
        notify(0xc0000007);
    }
}

struct S09161734 {
    void set(unsigned short v) __asm__("FUN_09161734");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned short &val(int off) { return *(unsigned short *)((char *)this + off); }
};

void S09161734::set(unsigned short v)
{
    if (word(340) != 2 || val(226) != v) {
        val(226) = v;
        notify(0xc000000c);
    }
}

struct S09161770 {
    void set(unsigned short v) __asm__("FUN_09161770");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    unsigned short &val(int off) { return *(unsigned short *)((char *)this + off); }
};

void S09161770::set(unsigned short v)
{
    if (word(336) != 2 || val(224) != v) {
        val(224) = v;
        notify(0xc000000b);
    }
}

struct S091617ac {
    void set(int v) __asm__("FUN_091617ac");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091617ac::set(int v)
{
    if (word(332) != 2 || val(220) != v) {
        val(220) = v;
        notify(0xc0000006);
    }
}

struct S091617e8 {
    void set(int v) __asm__("FUN_091617e8");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091617e8::set(int v)
{
    if (word(328) != 2 || val(216) != v) {
        val(216) = v;
        notify(0xc0000005);
    }
}

struct S091618e4 {
    void set(int v) __asm__("FUN_091618e4");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091618e4::set(int v)
{
    if (word(316) != 2 || val(192) != v) {
        val(192) = v;
        notify(0xc000000a);
    }
}

struct S09161920 {
    void set(const int & v) __asm__("FUN_09161920");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09161920::set(const int & v)
{
    if (word(312) != 2 || val(188) != v) {
        val(188) = v;
        notify(0xc0000009);
    }
}

struct S09164368 {
    void set(int v) __asm__("FUN_09164368");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09164368::set(int v)
{
    if (word(372) != 2 || val(288) != v) {
        val(288) = v;
        notify(0xc000000e);
    }
}

struct S091643a4 {
    void set(int v) __asm__("FUN_091643a4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091643a4::set(int v)
{
    if (word(368) != 2 || val(284) != v) {
        val(284) = v;
        notify(0xc000000d);
    }
}

struct S091643e0 {
    void set(int v) __asm__("FUN_091643e0");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091643e0::set(int v)
{
    if (word(364) != 2 || val(280) != v) {
        val(280) = v;
        notify(0xc000000c);
    }
}

struct S0916441c {
    void set(int v) __asm__("FUN_0916441c");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0916441c::set(int v)
{
    if (word(360) != 2 || val(276) != v) {
        val(276) = v;
        notify(0xc000000b);
    }
}

struct S09164458 {
    void set(int v) __asm__("FUN_09164458");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09164458::set(int v)
{
    if (word(356) != 2 || val(272) != v) {
        val(272) = v;
        notify(0xc000000a);
    }
}

struct S09164494 {
    void set(const int & v) __asm__("FUN_09164494");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09164494::set(const int & v)
{
    if (word(352) != 2 || val(268) != v) {
        val(268) = v;
        notify(0xc0000009);
    }
}

struct S091644d4 {
    void set(const int & v) __asm__("FUN_091644d4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091644d4::set(const int & v)
{
    if (word(348) != 2 || val(264) != v) {
        val(264) = v;
        notify(0xc0000008);
    }
}

struct S09164514 {
    void set(const int & v) __asm__("FUN_09164514");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09164514::set(const int & v)
{
    if (word(344) != 2 || val(260) != v) {
        val(260) = v;
        notify(0xc0000007);
    }
}

struct S091645b4 {
    void set(const int & v) __asm__("FUN_091645b4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091645b4::set(const int & v)
{
    if (word(336) != 2 || val(196) != v) {
        val(196) = v;
        notify(0xc0000014);
    }
}

struct S091645f4 {
    void set(const int & v) __asm__("FUN_091645f4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091645f4::set(const int & v)
{
    if (word(332) != 2 || val(192) != v) {
        val(192) = v;
        notify(0xc0000013);
    }
}

struct S09164634 {
    void set(const int & v) __asm__("FUN_09164634");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S09164634::set(const int & v)
{
    if (word(328) != 2 || val(188) != v) {
        val(188) = v;
        notify(0xc0000012);
    }
}

struct S0918d134 {
    void set(int v) __asm__("FUN_0918d134");
    void notify(unsigned id) __asm__("FUN_0918cf44");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S0918d134::set(int v)
{
    if (word(264) != 2 || val(216) != v) {
        val(216) = v;
        notify(0xc0000001);
    }
}

struct S091b40a0 {
    void set(int v) __asm__("FUN_091b40a0");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b40a0::set(int v)
{
    if (word(508) != 2 || val(424) != v) {
        val(424) = v;
        notify(0xc0000014);
    }
}

struct S091b413c {
    void set(int v) __asm__("FUN_091b413c");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b413c::set(int v)
{
    if (word(500) != 2 || val(404) != v) {
        val(404) = v;
        notify(0xc0000012);
    }
}

struct S091b4178 {
    void set(const int & v) __asm__("FUN_091b4178");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b4178::set(const int & v)
{
    if (word(496) != 2 || val(400) != v) {
        val(400) = v;
        notify(0xc0000011);
    }
}

struct S091b4218 {
    void set(const int & v) __asm__("FUN_091b4218");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b4218::set(const int & v)
{
    if (word(484) != 2 || val(296) != v) {
        val(296) = v;
        notify(0xc000000e);
    }
}

struct S091b4258 {
    void set(const int & v) __asm__("FUN_091b4258");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b4258::set(const int & v)
{
    if (word(480) != 2 || val(292) != v) {
        val(292) = v;
        notify(0xc0000006);
    }
}

struct S091b4298 {
    void set(const int & v) __asm__("FUN_091b4298");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b4298::set(const int & v)
{
    if (word(476) != 2 || val(288) != v) {
        val(288) = v;
        notify(0xc0000005);
    }
}

struct S091b42d8 {
    void set(const int & v) __asm__("FUN_091b42d8");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &word(int off) { return *(int *)((char *)this + off); }
    int &val(int off) { return *(int *)((char *)this + off); }
};

void S091b42d8::set(const int & v)
{
    if (word(472) != 2 || val(284) != v) {
        val(284) = v;
        notify(0xc0000003);
    }
}

struct S090848c4 {
    void set(int v) __asm__("FUN_090848c4");
    void notify(unsigned id) __asm__("FUN_09084130");
    int &a1() { return *(int *)((char *)this + 200); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S090848c4::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S09128cbc {
    void set(const int & v) __asm__("FUN_09128cbc");
    void notify(unsigned id) __asm__("FUN_09128a0c");
    struct Sub1 { char m_pad[52]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09128cbc::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000008);
    }
}

struct S09128e08 {
    void set(int v) __asm__("FUN_09128e08");
    void notify(unsigned id) __asm__("FUN_09128a0c");
    struct Sub1 { char m_pad[28]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S09128e08::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S0912eb70 {
    void set(const int & v) __asm__("FUN_0912eb70");
    void notify(unsigned id) __asm__("FUN_0912de24");
    int &a1() { return *(int *)((char *)this + 420); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0912eb70::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000b);
    }
}

struct S09142424 {
    void set(const int & v) __asm__("FUN_09142424");
    void notify(unsigned id) __asm__("FUN_091420a4");
    int &a1() { return *(int *)((char *)this + 336); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S09142424::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0914dca8 {
    void set(int v) __asm__("FUN_0914dca8");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 576); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dca8::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000c);
    }
}

struct S0914dce4 {
    void set(int v) __asm__("FUN_0914dce4");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 572); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dce4::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000b);
    }
}

struct S0914dd20 {
    void set(const int & v) __asm__("FUN_0914dd20");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 568); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dd20::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000a);
    }
}

struct S0914dd60 {
    void set(const int & v) __asm__("FUN_0914dd60");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 564); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dd60::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S0914dda0 {
    void set(int v) __asm__("FUN_0914dda0");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 560); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dda0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000006);
    }
}

struct S0914dddc {
    void set(int v) __asm__("FUN_0914dddc");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 556); }
    struct Sub2 { char m_pad[40]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914dddc::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S0914de18 {
    void set(int v) __asm__("FUN_0914de18");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 552); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914de18::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S0914de54 {
    void set(int v) __asm__("FUN_0914de54");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 548); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914de54::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0914de90 {
    void set(int v) __asm__("FUN_0914de90");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 544); }
    struct Sub2 { char m_pad[28]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914de90::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S0914decc {
    void set(int v) __asm__("FUN_0914decc");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 540); }
    struct Sub2 { char m_pad[24]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914decc::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000007);
    }
}

struct S0914df08 {
    void set(int v) __asm__("FUN_0914df08");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 536); }
    struct Sub2 { char m_pad[20]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914df08::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000008);
    }
}

struct S0914df44 {
    void set(const int & v) __asm__("FUN_0914df44");
    void notify(unsigned id) __asm__("FUN_0914c9ac");
    int &a1() { return *(int *)((char *)this + 532); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0914df44::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S09151c74 {
    void set(const int & v) __asm__("FUN_09151c74");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 268); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151c74::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000e);
    }
}

struct S09151cb4 {
    void set(const int & v) __asm__("FUN_09151cb4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 264); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151cb4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S09151cf4 {
    void set(const int & v) __asm__("FUN_09151cf4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 260); }
    struct Sub2 { char m_pad[40]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151cf4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000c);
    }
}

struct S09151d34 {
    void set(const int & v) __asm__("FUN_09151d34");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 256); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151d34::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000d);
    }
}

struct S09151dd4 {
    void set(const int & v) __asm__("FUN_09151dd4");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 248); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151dd4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000f);
    }
}

struct S09151e14 {
    void set(const int & v) __asm__("FUN_09151e14");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 244); }
    struct Sub2 { char m_pad[12]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151e14::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S09151e54 {
    void set(const int & v) __asm__("FUN_09151e54");
    void notify(unsigned id) __asm__("FUN_091512f0");
    int &a1() { return *(int *)((char *)this + 240); }
    struct Sub2 { char m_pad[8]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09151e54::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0915a9fc {
    void set(int v) __asm__("FUN_0915a9fc");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 252); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915a9fc::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000a);
    }
}

struct S0915aa38 {
    void set(int v) __asm__("FUN_0915aa38");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 248); }
    struct Sub2 { char m_pad[40]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915aa38::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S0915aa74 {
    void set(int v) __asm__("FUN_0915aa74");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 244); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915aa74::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000008);
    }
}

struct S0915aab0 {
    void set(int v) __asm__("FUN_0915aab0");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 240); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915aab0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000007);
    }
}

struct S0915aaec {
    void set(int v) __asm__("FUN_0915aaec");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 236); }
    struct Sub2 { char m_pad[28]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915aaec::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000006);
    }
}

struct S0915ab28 {
    void set(int v) __asm__("FUN_0915ab28");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 232); }
    struct Sub2 { char m_pad[24]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915ab28::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S0915ab64 {
    void set(int v) __asm__("FUN_0915ab64");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 228); }
    struct Sub2 { char m_pad[20]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915ab64::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000e);
    }
}

struct S0915aba0 {
    void set(const int & v) __asm__("FUN_0915aba0");
    void notify(unsigned id) __asm__("FUN_0915a310");
    int &a1() { return *(int *)((char *)this + 224); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915aba0::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000f);
    }
}

struct S0915da58 {
    void set(int v) __asm__("FUN_0915da58");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 252); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915da58::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000006);
    }
}

struct S0915da94 {
    void set(int v) __asm__("FUN_0915da94");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 248); }
    struct Sub2 { char m_pad[28]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915da94::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S0915dad0 {
    void set(int v) __asm__("FUN_0915dad0");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 244); }
    struct Sub2 { char m_pad[24]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915dad0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S0915db0c {
    void set(int v) __asm__("FUN_0915db0c");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 240); }
    struct Sub2 { char m_pad[20]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915db0c::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0915db48 {
    void set(int v) __asm__("FUN_0915db48");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 236); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915db48::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S0915db84 {
    void set(const int & v) __asm__("FUN_0915db84");
    void notify(unsigned id) __asm__("FUN_0915d290");
    int &a1() { return *(int *)((char *)this + 232); }
    struct Sub2 { char m_pad[12]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0915db84::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S09161a5c {
    void set(const int & v) __asm__("FUN_09161a5c");
    void notify(unsigned id) __asm__("FUN_09160c30");
    int &a1() { return *(int *)((char *)this + 296); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S09161a5c::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S09164674 {
    void set(const int & v) __asm__("FUN_09164674");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 324); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09164674::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000011);
    }
}

struct S091646b4 {
    void set(const int & v) __asm__("FUN_091646b4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 320); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091646b4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000010);
    }
}

struct S091646f4 {
    void set(const int & v) __asm__("FUN_091646f4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 316); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091646f4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000f);
    }
}

struct S09164734 {
    void set(const int & v) __asm__("FUN_09164734");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 312); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09164734::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S09164774 {
    void set(const int & v) __asm__("FUN_09164774");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 308); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09164774::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S091647b4 {
    void set(const int & v) __asm__("FUN_091647b4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 304); }
    struct Sub2 { char m_pad[40]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091647b4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S091647f4 {
    void set(const int & v) __asm__("FUN_091647f4");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 300); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091647f4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S09164834 {
    void set(const int & v) __asm__("FUN_09164834");
    void notify(unsigned id) __asm__("FUN_09163cc4");
    int &a1() { return *(int *)((char *)this + 296); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S09164834::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0916e200 {
    void set(int v) __asm__("FUN_0916e200");
    void notify(unsigned id) __asm__("FUN_0916d588");
    int &a1() { return *(int *)((char *)this + 380); }
    struct Sub2 { char m_pad[16]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0916e200::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000010);
    }
}

struct S0916e314 {
    void set(const int & v) __asm__("FUN_0916e314");
    void notify(unsigned id) __asm__("FUN_0916d588");
    int &a1() { return *(int *)((char *)this + 360); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0916e314::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000c);
    }
}

struct S09171ab8 {
    void set(char v) __asm__("FUN_09171ab8");
    void notify(unsigned id) __asm__("FUN_0917173c");
    struct Sub1 { char m_pad[60]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    char &a2() { return *(char *)((char *)this + 145); }
};

void S09171ab8::set(char v)
{
    if (sub1().m_v != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000006);
    }
}

struct S09171af4 {
    void set(char v) __asm__("FUN_09171af4");
    void notify(unsigned id) __asm__("FUN_0917173c");
    struct Sub1 { char m_pad[56]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    char &a2() { return *(char *)((char *)this + 144); }
};

void S09171af4::set(char v)
{
    if (sub1().m_v != 2 || a2() != v) {
        a2() = v;
        notify(0xc0000002);
    }
}

struct S09194c24 {
    void set(const int & v) __asm__("FUN_09194c24");
    void notify(unsigned id) __asm__("FUN_09194aa0");
    struct Sub1 { char m_pad[60]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S09194c24::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0919a178 {
    void set(int v) __asm__("FUN_0919a178");
    void notify(unsigned id) __asm__("FUN_09199ef4");
    struct Sub1 { char m_pad[24]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919a178::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0919a1b4 {
    void set(int v) __asm__("FUN_0919a1b4");
    void notify(unsigned id) __asm__("FUN_09199ef4");
    struct Sub1 { char m_pad[20]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919a1b4::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0919c630 {
    void set(const int & v) __asm__("FUN_0919c630");
    void notify(unsigned id) __asm__("FUN_0919c5bc");
    struct Sub1 { char m_pad[48]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919c630::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0919cef4 {
    void set(const int & v) __asm__("FUN_0919cef4");
    void notify(unsigned id) __asm__("FUN_0919ce80");
    struct Sub1 { char m_pad[48]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919cef4::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S0919fa48 {
    void set(int v) __asm__("FUN_0919fa48");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 220); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fa48::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S0919fa84 {
    void set(int v) __asm__("FUN_0919fa84");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 216); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fa84::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000008);
    }
}

struct S0919fac0 {
    void set(int v) __asm__("FUN_0919fac0");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 212); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fac0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000007);
    }
}

struct S0919fafc {
    void set(int v) __asm__("FUN_0919fafc");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 208); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fafc::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000006);
    }
}

struct S0919fb38 {
    void set(int v) __asm__("FUN_0919fb38");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 204); }
    struct Sub2 { char m_pad[40]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fb38::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000005);
    }
}

struct S0919fb74 {
    void set(int v) __asm__("FUN_0919fb74");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 200); }
    struct Sub2 { char m_pad[36]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fb74::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S0919fbb0 {
    void set(int v) __asm__("FUN_0919fbb0");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 196); }
    struct Sub2 { char m_pad[32]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S0919fbb0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S0919fbec {
    void set(int v) __asm__("FUN_0919fbec");
    void notify(unsigned id) __asm__("FUN_0919f710");
    int &a1() { return *(int *)((char *)this + 188); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919fbec::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S0919fc28 {
    void set(int v) __asm__("FUN_0919fc28");
    void notify(unsigned id) __asm__("FUN_0919f710");
    struct Sub1 { char m_pad[60]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S0919fc28::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S091a25f8 {
    void set(const int & v) __asm__("FUN_091a25f8");
    void notify(unsigned id) __asm__("FUN_091a1ee0");
    int &a1() { return *(int *)((char *)this + 324); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091a25f8::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S091a4a68 {
    void set(const int & v) __asm__("FUN_091a4a68");
    void notify(unsigned id) __asm__("FUN_091a49ac");
    struct Sub1 { char m_pad[56]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091a4a68::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S091a4aa0 {
    void set(const int & v) __asm__("FUN_091a4aa0");
    void notify(unsigned id) __asm__("FUN_091a49ac");
    struct Sub1 { char m_pad[52]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 64); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091a4aa0::set(const int & v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S091a7ba4 {
    void set(const int & v) __asm__("FUN_091a7ba4");
    void notify(unsigned id) __asm__("FUN_091a77ac");
    int &a1() { return *(int *)((char *)this + 204); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091a7ba4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S091b43d8 {
    void set(const int & v) __asm__("FUN_091b43d8");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &a1() { return *(int *)((char *)this + 456); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091b43d8::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000b);
    }
}

struct S091b44d8 {
    void set(int v) __asm__("FUN_091b44d8");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &a1() { return *(int *)((char *)this + 444); }
    struct Sub2 { char m_pad[20]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091b44d8::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000a);
    }
}

struct S091b45d4 {
    void set(const int & v) __asm__("FUN_091b45d4");
    void notify(unsigned id) __asm__("FUN_091b39c0");
    int &a1() { return *(int *)((char *)this + 432); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091b45d4::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S091b5724 {
    void set(int v) __asm__("FUN_091b5724");
    void notify(unsigned id) __asm__("FUN_091b55bc");
    struct Sub1 { char m_pad[12]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091b5724::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S091b8808 {
    void set(const int & v) __asm__("FUN_091b8808");
    void notify(unsigned id) __asm__("FUN_091b858c");
    int &a1() { return *(int *)((char *)this + 196); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091b8808::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S091bc9c0 {
    void set(int v) __asm__("FUN_091bc9c0");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 240); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bc9c0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000b);
    }
}

struct S091bc9fc {
    void set(int v) __asm__("FUN_091bc9fc");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 236); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bc9fc::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc000000a);
    }
}

struct S091bca38 {
    void set(int v) __asm__("FUN_091bca38");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 232); }
    struct Sub2 { char m_pad[52]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bca38::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000009);
    }
}

struct S091bca74 {
    void set(int v) __asm__("FUN_091bca74");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 228); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bca74::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000008);
    }
}

struct S091bcab0 {
    void set(int v) __asm__("FUN_091bcab0");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 224); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bcab0::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000007);
    }
}

struct S091bcbac {
    void set(int v) __asm__("FUN_091bcbac");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 212); }
    struct Sub2 { char m_pad[8]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bcbac::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000002);
    }
}

struct S091bcbe8 {
    void set(int v) __asm__("FUN_091bcbe8");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 208); }
    struct Sub2 { char m_pad[4]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 124); }
};

void S091bcbe8::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S091bcc24 {
    void set(int v) __asm__("FUN_091bcc24");
    void notify(unsigned id) __asm__("FUN_091bc508");
    int &a1() { return *(int *)((char *)this + 204); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091bcc24::set(int v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S091c0634 {
    void set(const int & v) __asm__("FUN_091c0634");
    void notify(unsigned id) __asm__("FUN_091bf7d4");
    int &a1() { return *(int *)((char *)this + 488); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091c0634::set(const int & v)
{
    if (a1() != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}

struct S091c4038 {
    void set(int v) __asm__("FUN_091c4038");
    void notify(unsigned id) __asm__("FUN_091c3d48");
    struct Sub1 { char m_pad[32]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[60]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091c4038::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000004);
    }
}

struct S091c4074 {
    void set(int v) __asm__("FUN_091c4074");
    void notify(unsigned id) __asm__("FUN_091c3d48");
    struct Sub1 { char m_pad[28]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091c4074::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S091cf774 {
    void set(int v) __asm__("FUN_091cf774");
    void notify(unsigned id) __asm__("FUN_091cf528");
    struct Sub1 { char m_pad[20]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[56]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091cf774::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000003);
    }
}

struct S091cf7f0 {
    void set(int v) __asm__("FUN_091cf7f0");
    void notify(unsigned id) __asm__("FUN_091cf528");
    struct Sub1 { char m_pad[12]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[48]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091cf7f0::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000001);
    }
}

struct S091cf82c {
    void set(int v) __asm__("FUN_091cf82c");
    void notify(unsigned id) __asm__("FUN_091cf528");
    struct Sub1 { char m_pad[8]; int m_v; };
    Sub1 &sub1() { return *(Sub1 *)((char *)this + 124); }
    struct Sub2 { char m_pad[44]; int m_v; };
    Sub2 &sub2() { return *(Sub2 *)((char *)this + 64); }
};

void S091cf82c::set(int v)
{
    if (sub1().m_v != 2 || sub2().m_v != v) {
        sub2().m_v = v;
        notify(0xc0000000);
    }
}
