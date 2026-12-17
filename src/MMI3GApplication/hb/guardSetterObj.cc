/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void *cpy(void *, const void *, unsigned) __asm__("FUN_08049910");

struct T0810459c {
    bool eq(const T0810459c &v) __asm__("FUN_083366f8");
    int assign(const T0810459c &v) __asm__("FUN_083368cc");
    char m_raw[16];
};

struct S0810459c {
    void set(const T0810459c &v) __asm__("FUN_0810459c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810459c &obj(int off) { return *(T0810459c *)((char *)this + off); }
};

void S0810459c::set(const T0810459c &v)
{
    if (word(5084) != 2 || !obj(4744).eq(v)) {
        obj(4744).assign(v);
        notify(0xc000003b);
    }
}

struct T081045fc {
    bool eq(const T081045fc &v) __asm__("FUN_080ff37c");
    int assign(const T081045fc &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S081045fc {
    void set(const T081045fc &v) __asm__("FUN_081045fc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081045fc &obj(int off) { return *(T081045fc *)((char *)this + off); }
};

void S081045fc::set(const T081045fc &v)
{
    if (word(5080) != 2 || !obj(4364).eq(v)) {
        obj(4364).assign(v);
        notify(0xc000002d);
    }
}

struct T0810469c {
    bool eq(const T0810469c &v) __asm__("FUN_083394e4");
    int assign(const T0810469c &v) __asm__("FUN_08339528");
    char m_raw[16];
};

struct S0810469c {
    void set(const T0810469c &v) __asm__("FUN_0810469c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810469c &obj(int off) { return *(T0810469c *)((char *)this + off); }
};

void S0810469c::set(const T0810469c &v)
{
    if (word(5072) != 2 || !obj(4344).eq(v)) {
        obj(4344).assign(v);
        notify(0xc000002e);
    }
}

struct T081046fc {
    bool eq(const T081046fc &v) __asm__("FUN_08335c04");
    int assign(const T081046fc &v) __asm__("FUN_08335c3c");
    char m_raw[16];
};

struct S081046fc {
    void set(const T081046fc &v) __asm__("FUN_081046fc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081046fc &obj(int off) { return *(T081046fc *)((char *)this + off); }
};

void S081046fc::set(const T081046fc &v)
{
    if (word(5068) != 2 || !obj(4328).eq(v)) {
        obj(4328).assign(v);
        notify(0xc000003e);
    }
}

struct T0810475c {
    bool eq(const T0810475c &v) __asm__("FUN_083392f4");
    int assign(const T0810475c &v) __asm__("FUN_083392cc");
    char m_raw[16];
};

struct S0810475c {
    void set(const T0810475c &v) __asm__("FUN_0810475c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810475c &obj(int off) { return *(T0810475c *)((char *)this + off); }
};

void S0810475c::set(const T0810475c &v)
{
    if (word(5064) != 2 || !obj(4316).eq(v)) {
        obj(4316).assign(v);
        notify(0xc0000032);
    }
}

struct T081047bc {
    bool eq(const T081047bc &v) __asm__("FUN_08339200");
    int assign(const T081047bc &v) __asm__("FUN_083391e0");
    char m_raw[16];
};

struct S081047bc {
    void set(const T081047bc &v) __asm__("FUN_081047bc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081047bc &obj(int off) { return *(T081047bc *)((char *)this + off); }
};

void S081047bc::set(const T081047bc &v)
{
    if (word(5060) != 2 || !obj(4312).eq(v)) {
        obj(4312).assign(v);
        notify(0xc0000033);
    }
}

struct T0810481c {
    bool eq(const T0810481c &v) __asm__("FUN_0834483c");
    int assign(const T0810481c &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S0810481c {
    void set(const T0810481c &v) __asm__("FUN_0810481c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810481c &obj(int off) { return *(T0810481c *)((char *)this + off); }
};

void S0810481c::set(const T0810481c &v)
{
    if (word(5056) != 2 || !obj(4280).eq(v)) {
        obj(4280).assign(v);
        notify(0xc000000b);
    }
}

struct T0810487c {
    bool eq(const T0810487c &v) __asm__("FUN_0833c7b4");
    int assign(const T0810487c &v) __asm__("FUN_0833c806");
    char m_raw[16];
};

struct S0810487c {
    void set(const T0810487c &v) __asm__("FUN_0810487c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810487c &obj(int off) { return *(T0810487c *)((char *)this + off); }
};

void S0810487c::set(const T0810487c &v)
{
    if (word(5052) != 2 || !obj(4252).eq(v)) {
        obj(4252).assign(v);
        notify(0xc000002b);
    }
}

struct T081048dc {
    bool eq(const T081048dc &v) __asm__("FUN_0833c954");
    int assign(const T081048dc &v) __asm__("FUN_0833c9e0");
    char m_raw[16];
};

struct S081048dc {
    void set(const T081048dc &v) __asm__("FUN_081048dc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081048dc &obj(int off) { return *(T081048dc *)((char *)this + off); }
};

void S081048dc::set(const T081048dc &v)
{
    if (word(5048) != 2 || !obj(4232).eq(v)) {
        obj(4232).assign(v);
        notify(0xc000000a);
    }
}

struct T0810493c {
    bool eq(const T0810493c &v) __asm__("FUN_080ff37c");
    int assign(const T0810493c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S0810493c {
    void set(const T0810493c &v) __asm__("FUN_0810493c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810493c &obj(int off) { return *(T0810493c *)((char *)this + off); }
};

void S0810493c::set(const T0810493c &v)
{
    if (word(5044) != 2 || !obj(3852).eq(v)) {
        obj(3852).assign(v);
        notify(0xc0000035);
    }
}

struct T0810499c {
    bool eq(const T0810499c &v) __asm__("FUN_080ff37c");
    int assign(const T0810499c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S0810499c {
    void set(const T0810499c &v) __asm__("FUN_0810499c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810499c &obj(int off) { return *(T0810499c *)((char *)this + off); }
};

void S0810499c::set(const T0810499c &v)
{
    if (word(5040) != 2 || !obj(3472).eq(v)) {
        obj(3472).assign(v);
        notify(0xc0000034);
    }
}

struct T081049fc {
    bool eq(const T081049fc &v) __asm__("FUN_080ff37c");
    int assign(const T081049fc &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S081049fc {
    void set(const T081049fc &v) __asm__("FUN_081049fc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081049fc &obj(int off) { return *(T081049fc *)((char *)this + off); }
};

void S081049fc::set(const T081049fc &v)
{
    if (word(5036) != 2 || !obj(3092).eq(v)) {
        obj(3092).assign(v);
        notify(0xc000003c);
    }
}

struct T08104a5c {
    bool eq(const T08104a5c &v) __asm__("FUN_080ff37c");
    int assign(const T08104a5c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08104a5c {
    void set(const T08104a5c &v) __asm__("FUN_08104a5c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104a5c &obj(int off) { return *(T08104a5c *)((char *)this + off); }
};

void S08104a5c::set(const T08104a5c &v)
{
    if (word(5032) != 2 || !obj(2712).eq(v)) {
        obj(2712).assign(v);
        notify(0xc0000042);
    }
}

struct T08104abc {
    bool eq(const T08104abc &v) __asm__("FUN_080ff37c");
    int assign(const T08104abc &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08104abc {
    void set(const T08104abc &v) __asm__("FUN_08104abc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104abc &obj(int off) { return *(T08104abc *)((char *)this + off); }
};

void S08104abc::set(const T08104abc &v)
{
    if (word(5028) != 2 || !obj(2332).eq(v)) {
        obj(2332).assign(v);
        notify(0xc0000036);
    }
}

struct T08104b1c {
    bool eq(const T08104b1c &v) __asm__("FUN_0833b7dc");
    int assign(const T08104b1c &v) __asm__("FUN_0833be90");
    char m_raw[16];
};

struct S08104b1c {
    void set(const T08104b1c &v) __asm__("FUN_08104b1c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104b1c &obj(int off) { return *(T08104b1c *)((char *)this + off); }
};

void S08104b1c::set(const T08104b1c &v)
{
    if (word(5024) != 2 || !obj(1964).eq(v)) {
        obj(1964).assign(v);
        notify(0xc000002c);
    }
}

struct T08104b7c {
    bool eq(const T08104b7c &v) __asm__("FUN_080ff37c");
    int assign(const T08104b7c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08104b7c {
    void set(const T08104b7c &v) __asm__("FUN_08104b7c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104b7c &obj(int off) { return *(T08104b7c *)((char *)this + off); }
};

void S08104b7c::set(const T08104b7c &v)
{
    if (word(5020) != 2 || !obj(1584).eq(v)) {
        obj(1584).assign(v);
        notify(0xc0000017);
    }
}

struct T08104bdc {
    bool eq(const T08104bdc &v) __asm__("FUN_080ff37c");
    int assign(const T08104bdc &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08104bdc {
    void set(const T08104bdc &v) __asm__("FUN_08104bdc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104bdc &obj(int off) { return *(T08104bdc *)((char *)this + off); }
};

void S08104bdc::set(const T08104bdc &v)
{
    if (word(5016) != 2 || !obj(1204).eq(v)) {
        obj(1204).assign(v);
        notify(0xc0000015);
    }
}

struct T08104dd4 {
    bool eq(const T08104dd4 &v) __asm__("FUN_08339f38");
    int assign(const T08104dd4 &v) __asm__("FUN_08339f92");
    char m_raw[16];
};

struct S08104dd4 {
    void set(const T08104dd4 &v) __asm__("FUN_08104dd4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104dd4 &obj(int off) { return *(T08104dd4 *)((char *)this + off); }
};

void S08104dd4::set(const T08104dd4 &v)
{
    if (word(4984) != 2 || !obj(764).eq(v)) {
        obj(764).assign(v);
        notify(0xc0000023);
    }
}

struct T08104ea0 {
    bool eq(const T08104ea0 &v) __asm__("FUN_0806d7e8");
    int assign(const T08104ea0 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08104ea0 {
    void set(const T08104ea0 &v) __asm__("FUN_08104ea0");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104ea0 &obj(int off) { return *(T08104ea0 *)((char *)this + off); }
};

void S08104ea0::set(const T08104ea0 &v)
{
    if (word(4972) != 2 || !obj(744).eq(v)) {
        obj(744).assign(v);
        notify(0xc0000002);
    }
}

struct T08104f78 {
    bool eq(const T08104f78 &v) __asm__("FUN_08341394");
    int assign(const T08104f78 &v) __asm__("FUN_08341458");
    char m_raw[16];
};

struct S08104f78 {
    void set(const T08104f78 &v) __asm__("FUN_08104f78");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08104f78 &obj(int off) { return *(T08104f78 *)((char *)this + off); }
};

void S08104f78::set(const T08104f78 &v)
{
    if (word(4960) != 2 || !obj(712).eq(v)) {
        obj(712).assign(v);
        notify(0xc0000026);
    }
}

struct T08105094 {
    bool eq(const T08105094 &v) __asm__("FUN_083390e4");
    int assign(const T08105094 &v) __asm__("FUN_08339140");
    char m_raw[16];
};

struct S08105094 {
    void set(const T08105094 &v) __asm__("FUN_08105094");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105094 &obj(int off) { return *(T08105094 *)((char *)this + off); }
};

void S08105094::set(const T08105094 &v)
{
    if (word(4944) != 2 || !obj(672).eq(v)) {
        obj(672).assign(v);
        notify(0xc0000030);
    }
}

struct T081050f4 {
    bool eq(const T081050f4 &v) __asm__("FUN_0807d8e4");
    int assign(const T081050f4 &v) __asm__("FUN_0807d6b4");
    char m_raw[16];
};

struct S081050f4 {
    void set(const T081050f4 &v) __asm__("FUN_081050f4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081050f4 &obj(int off) { return *(T081050f4 *)((char *)this + off); }
};

void S081050f4::set(const T081050f4 &v)
{
    if (word(4940) != 2 || !obj(648).eq(v)) {
        obj(648).assign(v);
        notify(0xc0000031);
    }
}

struct T08105154 {
    bool eq(const T08105154 &v) __asm__("FUN_0833fcec");
    int assign(const T08105154 &v) __asm__("FUN_08340234");
    char m_raw[16];
};

struct S08105154 {
    void set(const T08105154 &v) __asm__("FUN_08105154");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105154 &obj(int off) { return *(T08105154 *)((char *)this + off); }
};

void S08105154::set(const T08105154 &v)
{
    if (word(4936) != 2 || !obj(624).eq(v)) {
        obj(624).assign(v);
        notify(0xc0000039);
    }
}

struct T081051b4 {
    bool eq(const T081051b4 &v) __asm__("FUN_0833fcec");
    int assign(const T081051b4 &v) __asm__("FUN_08340234");
    char m_raw[16];
};

struct S081051b4 {
    void set(const T081051b4 &v) __asm__("FUN_081051b4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081051b4 &obj(int off) { return *(T081051b4 *)((char *)this + off); }
};

void S081051b4::set(const T081051b4 &v)
{
    if (word(4932) != 2 || !obj(600).eq(v)) {
        obj(600).assign(v);
        notify(0xc0000004);
    }
}

struct T08105214 {
    bool eq(const T08105214 &v) __asm__("FUN_0807d8e4");
    int assign(const T08105214 &v) __asm__("FUN_0807d6b4");
    char m_raw[16];
};

struct S08105214 {
    void set(const T08105214 &v) __asm__("FUN_08105214");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105214 &obj(int off) { return *(T08105214 *)((char *)this + off); }
};

void S08105214::set(const T08105214 &v)
{
    if (word(4928) != 2 || !obj(576).eq(v)) {
        obj(576).assign(v);
        notify(0xc0000045);
    }
}

struct T08105274 {
    bool eq(const T08105274 &v) __asm__("FUN_0807d8e4");
    int assign(const T08105274 &v) __asm__("FUN_0807d6b4");
    char m_raw[16];
};

struct S08105274 {
    void set(const T08105274 &v) __asm__("FUN_08105274");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105274 &obj(int off) { return *(T08105274 *)((char *)this + off); }
};

void S08105274::set(const T08105274 &v)
{
    if (word(4924) != 2 || !obj(552).eq(v)) {
        obj(552).assign(v);
        notify(0xc0000024);
    }
}

struct T081052d4 {
    bool eq(const T081052d4 &v) __asm__("FUN_081016f0");
    int assign(const T081052d4 &v) __asm__("FUN_08101824");
    char m_raw[16];
};

struct S081052d4 {
    void set(const T081052d4 &v) __asm__("FUN_081052d4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081052d4 &obj(int off) { return *(T081052d4 *)((char *)this + off); }
};

void S081052d4::set(const T081052d4 &v)
{
    if (word(4920) != 2 || !obj(488).eq(v)) {
        obj(488).assign(v);
        notify(0xc0000014);
    }
}

struct T08105334 {
    bool eq(const T08105334 &v) __asm__("FUN_0833a11c");
    int assign(const T08105334 &v) __asm__("FUN_0833a168");
    char m_raw[16];
};

struct S08105334 {
    void set(const T08105334 &v) __asm__("FUN_08105334");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105334 &obj(int off) { return *(T08105334 *)((char *)this + off); }
};

void S08105334::set(const T08105334 &v)
{
    if (word(4916) != 2 || !obj(468).eq(v)) {
        obj(468).assign(v);
        notify(0xc0000025);
    }
}

struct T08105394 {
    bool eq(const T08105394 &v) __asm__("FUN_08335714");
    int assign(const T08105394 &v) __asm__("FUN_0833574c");
    char m_raw[16];
};

struct S08105394 {
    void set(const T08105394 &v) __asm__("FUN_08105394");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105394 &obj(int off) { return *(T08105394 *)((char *)this + off); }
};

void S08105394::set(const T08105394 &v)
{
    if (word(4912) != 2 || !obj(452).eq(v)) {
        obj(452).assign(v);
        notify(0xc000003f);
    }
}

struct T081053f4 {
    bool eq(const T081053f4 &v) __asm__("FUN_0834562c");
    int assign(const T081053f4 &v) __asm__("FUN_08345608");
    char m_raw[16];
};

struct S081053f4 {
    void set(const T081053f4 &v) __asm__("FUN_081053f4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081053f4 &obj(int off) { return *(T081053f4 *)((char *)this + off); }
};

void S081053f4::set(const T081053f4 &v)
{
    if (word(4908) != 2 || !obj(436).eq(v)) {
        obj(436).assign(v);
        notify(0xc0000003);
    }
}

struct T081054cc {
    bool eq(const T081054cc &v) __asm__("FUN_0806d7e8");
    int assign(const T081054cc &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S081054cc {
    void set(const T081054cc &v) __asm__("FUN_081054cc");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081054cc &obj(int off) { return *(T081054cc *)((char *)this + off); }
};

void S081054cc::set(const T081054cc &v)
{
    if (word(4896) != 2 || !obj(424).eq(v)) {
        obj(424).assign(v);
        notify(0xc0000001);
    }
}

struct T081055a4 {
    bool eq(const T081055a4 &v) __asm__("FUN_0833537c");
    int assign(const T081055a4 &v) __asm__("FUN_083353c8");
    char m_raw[16];
};

struct S081055a4 {
    void set(const T081055a4 &v) __asm__("FUN_081055a4");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081055a4 &obj(int off) { return *(T081055a4 *)((char *)this + off); }
};

void S081055a4::set(const T081055a4 &v)
{
    if (word(4884) != 2 || !obj(384).eq(v)) {
        obj(384).assign(v);
        notify(0xc0000040);
    }
}

struct T0810571c {
    bool eq(const T0810571c &v) __asm__("FUN_0834483c");
    int assign(const T0810571c &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S0810571c {
    void set(const T0810571c &v) __asm__("FUN_0810571c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810571c &obj(int off) { return *(T0810571c *)((char *)this + off); }
};

void S0810571c::set(const T0810571c &v)
{
    if (word(4856) != 2 || !obj(288).eq(v)) {
        obj(288).assign(v);
        notify(0xc0000028);
    }
}

struct T0810577c {
    bool eq(const T0810577c &v) __asm__("FUN_0833f060");
    int assign(const T0810577c &v) __asm__("FUN_0833f170");
    char m_raw[16];
};

struct S0810577c {
    void set(const T0810577c &v) __asm__("FUN_0810577c");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810577c &obj(int off) { return *(T0810577c *)((char *)this + off); }
};

void S0810577c::set(const T0810577c &v)
{
    if (word(4852) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000029);
    }
}

struct T08105a34 {
    bool eq(const T08105a34 &v) __asm__("FUN_080ff2dc");
    int assign(const T08105a34 &v) __asm__("FUN_08101e50");
    char m_raw[16];
};

struct S08105a34 {
    void set(const T08105a34 &v) __asm__("FUN_08105a34");
    void notify(unsigned id) __asm__("FUN_08102f14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08105a34 &obj(int off) { return *(T08105a34 *)((char *)this + off); }
};

void S08105a34::set(const T08105a34 &v)
{
    if (word(4860) != 2 || !obj(320).eq(v)) {
        obj(320).assign(v);
        notify(0xc000003a);
    }
}

struct T0810dec4 {
    bool eq(const T0810dec4 &v) __asm__("FUN_080ed85c");
    int assign(const T0810dec4 &v) __asm__("FUN_080eda8c");
    char m_raw[16];
};

struct S0810dec4 {
    void set(const T0810dec4 &v) __asm__("FUN_0810dec4");
    void notify(unsigned id) __asm__("FUN_0810db74");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0810dec4 &obj(int off) { return *(T0810dec4 *)((char *)this + off); }
};

void S0810dec4::set(const T0810dec4 &v)
{
    if (word(192) != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000005);
    }
}

struct T081679f8 {
    bool eq(const T081679f8 &v) __asm__("FUN_08166c0c");
    int assign(const T081679f8 &v) __asm__("FUN_08166d5c");
    char m_raw[16];
};

struct S081679f8 {
    void set(const T081679f8 &v) __asm__("FUN_081679f8");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081679f8 &obj(int off) { return *(T081679f8 *)((char *)this + off); }
};

void S081679f8::set(const T081679f8 &v)
{
    if (word(888) != 2 || !obj(724).eq(v)) {
        obj(724).assign(v);
        notify(0xc0000023);
    }
}

struct T08167ad4 {
    bool eq(const T08167ad4 &v) __asm__("FUN_08d315a8");
    int assign(const T08167ad4 &v) __asm__("FUN_08d31550");
    char m_raw[16];
};

struct S08167ad4 {
    void set(const T08167ad4 &v) __asm__("FUN_08167ad4");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08167ad4 &obj(int off) { return *(T08167ad4 *)((char *)this + off); }
};

void S08167ad4::set(const T08167ad4 &v)
{
    if (word(872) != 2 || !obj(640).eq(v)) {
        obj(640).assign(v);
        notify(0xc0000005);
    }
}

struct T08167b34 {
    bool eq(const T08167b34 &v) __asm__("FUN_08d6735e");
    int assign(const T08167b34 &v) __asm__("FUN_08d6731c");
    char m_raw[16];
};

struct S08167b34 {
    void set(const T08167b34 &v) __asm__("FUN_08167b34");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08167b34 &obj(int off) { return *(T08167b34 *)((char *)this + off); }
};

void S08167b34::set(const T08167b34 &v)
{
    if (word(868) != 2 || !obj(620).eq(v)) {
        obj(620).assign(v);
        notify(0xc0000019);
    }
}

struct T08167cb4 {
    bool eq(const T08167cb4 &v) __asm__("FUN_08166ab4");
    int assign(const T08167cb4 &v) __asm__("FUN_08121778");
    char m_raw[16];
};

struct S08167cb4 {
    void set(const T08167cb4 &v) __asm__("FUN_08167cb4");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08167cb4 &obj(int off) { return *(T08167cb4 *)((char *)this + off); }
};

void S08167cb4::set(const T08167cb4 &v)
{
    if (word(844) != 2 || !obj(496).eq(v)) {
        obj(496).assign(v);
        notify(0xc0000012);
    }
}

struct T08167d14 {
    bool eq(const T08167d14 &v) __asm__("FUN_08166ab4");
    int assign(const T08167d14 &v) __asm__("FUN_08121778");
    char m_raw[16];
};

struct S08167d14 {
    void set(const T08167d14 &v) __asm__("FUN_08167d14");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08167d14 &obj(int off) { return *(T08167d14 *)((char *)this + off); }
};

void S08167d14::set(const T08167d14 &v)
{
    if (word(840) != 2 || !obj(476).eq(v)) {
        obj(476).assign(v);
        notify(0xc000000d);
    }
}

struct T081682c4 {
    bool eq(const T081682c4 &v) __asm__("FUN_08166b58");
    int assign(const T081682c4 &v) __asm__("FUN_08123e94");
    char m_raw[16];
};

struct S081682c4 {
    void set(const T081682c4 &v) __asm__("FUN_081682c4");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081682c4 &obj(int off) { return *(T081682c4 *)((char *)this + off); }
};

void S081682c4::set(const T081682c4 &v)
{
    if (word(884) != 2 || !obj(672).eq(v)) {
        obj(672).assign(v);
        notify(0xc0000022);
    }
}

struct T08173848 {
    bool eq(const T08173848 &v) __asm__("FUN_08339d94");
    int assign(const T08173848 &v) __asm__("FUN_08339cbc");
    char m_raw[16];
};

struct S08173848 {
    void set(const T08173848 &v) __asm__("FUN_08173848");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173848 &obj(int off) { return *(T08173848 *)((char *)this + off); }
};

void S08173848::set(const T08173848 &v)
{
    if (word(4688) != 2 || !obj(4144).eq(v)) {
        obj(4144).assign(v);
        notify(0xc0000029);
    }
}

struct T081738a8 {
    bool eq(const T081738a8 &v) __asm__("FUN_0834483c");
    int assign(const T081738a8 &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S081738a8 {
    void set(const T081738a8 &v) __asm__("FUN_081738a8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081738a8 &obj(int off) { return *(T081738a8 *)((char *)this + off); }
};

void S081738a8::set(const T081738a8 &v)
{
    if (word(4684) != 2 || !obj(4112).eq(v)) {
        obj(4112).assign(v);
        notify(0xc000001d);
    }
}

struct T08173908 {
    bool eq(const T08173908 &v) __asm__("FUN_0833c7b4");
    int assign(const T08173908 &v) __asm__("FUN_0833c806");
    char m_raw[16];
};

struct S08173908 {
    void set(const T08173908 &v) __asm__("FUN_08173908");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173908 &obj(int off) { return *(T08173908 *)((char *)this + off); }
};

void S08173908::set(const T08173908 &v)
{
    if (word(4680) != 2 || !obj(4084).eq(v)) {
        obj(4084).assign(v);
        notify(0xc0000059);
    }
}

struct T08173968 {
    bool eq(const T08173968 &v) __asm__("FUN_0833c954");
    int assign(const T08173968 &v) __asm__("FUN_0833c9e0");
    char m_raw[16];
};

struct S08173968 {
    void set(const T08173968 &v) __asm__("FUN_08173968");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173968 &obj(int off) { return *(T08173968 *)((char *)this + off); }
};

void S08173968::set(const T08173968 &v)
{
    if (word(4676) != 2 || !obj(4064).eq(v)) {
        obj(4064).assign(v);
        notify(0xc000001c);
    }
}

struct T08173a80 {
    bool eq(const T08173a80 &v) __asm__("FUN_0833e9b4");
    int assign(const T08173a80 &v) __asm__("FUN_0833e998");
    char m_raw[16];
};

struct S08173a80 {
    void set(const T08173a80 &v) __asm__("FUN_08173a80");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173a80 &obj(int off) { return *(T08173a80 *)((char *)this + off); }
};

void S08173a80::set(const T08173a80 &v)
{
    if (word(4656) != 2 || !obj(3492).eq(v)) {
        obj(3492).assign(v);
        notify(0xc000003f);
    }
}

struct T08173ae0 {
    bool eq(const T08173ae0 &v) __asm__("FUN_08344e74");
    int assign(const T08173ae0 &v) __asm__("FUN_08344ee0");
    char m_raw[16];
};

struct S08173ae0 {
    void set(const T08173ae0 &v) __asm__("FUN_08173ae0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173ae0 &obj(int off) { return *(T08173ae0 *)((char *)this + off); }
};

void S08173ae0::set(const T08173ae0 &v)
{
    if (word(4652) != 2 || !obj(3392).eq(v)) {
        obj(3392).assign(v);
        notify(0xc000003e);
    }
}

struct T08173b7c {
    bool eq(const T08173b7c &v) __asm__("FUN_083392f4");
    int assign(const T08173b7c &v) __asm__("FUN_083392cc");
    char m_raw[16];
};

struct S08173b7c {
    void set(const T08173b7c &v) __asm__("FUN_08173b7c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173b7c &obj(int off) { return *(T08173b7c *)((char *)this + off); }
};

void S08173b7c::set(const T08173b7c &v)
{
    if (word(4644) != 2 || !obj(3376).eq(v)) {
        obj(3376).assign(v);
        notify(0xc0000055);
    }
}

struct T08173bdc {
    bool eq(const T08173bdc &v) __asm__("FUN_08339200");
    int assign(const T08173bdc &v) __asm__("FUN_083391e0");
    char m_raw[16];
};

struct S08173bdc {
    void set(const T08173bdc &v) __asm__("FUN_08173bdc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173bdc &obj(int off) { return *(T08173bdc *)((char *)this + off); }
};

void S08173bdc::set(const T08173bdc &v)
{
    if (word(4640) != 2 || !obj(3372).eq(v)) {
        obj(3372).assign(v);
        notify(0xc0000054);
    }
}

struct T08173c6c {
    bool eq(const T08173c6c &v) __asm__("FUN_0806d7e8");
    int assign(const T08173c6c &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08173c6c {
    void set(const T08173c6c &v) __asm__("FUN_08173c6c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173c6c &obj(int off) { return *(T08173c6c *)((char *)this + off); }
};

void S08173c6c::set(const T08173c6c &v)
{
    if (word(4632) != 2 || !obj(3356).eq(v)) {
        obj(3356).assign(v);
        notify(0xc0000003);
    }
}

struct T08173ccc {
    bool eq(const T08173ccc &v) __asm__("FUN_08341394");
    int assign(const T08173ccc &v) __asm__("FUN_08341458");
    char m_raw[16];
};

struct S08173ccc {
    void set(const T08173ccc &v) __asm__("FUN_08173ccc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173ccc &obj(int off) { return *(T08173ccc *)((char *)this + off); }
};

void S08173ccc::set(const T08173ccc &v)
{
    if (word(4628) != 2 || !obj(3332).eq(v)) {
        obj(3332).assign(v);
        notify(0xc000004a);
    }
}

struct T08173d2c {
    bool eq(const T08173d2c &v) __asm__("FUN_080ff37c");
    int assign(const T08173d2c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08173d2c {
    void set(const T08173d2c &v) __asm__("FUN_08173d2c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173d2c &obj(int off) { return *(T08173d2c *)((char *)this + off); }
};

void S08173d2c::set(const T08173d2c &v)
{
    if (word(4624) != 2 || !obj(2952).eq(v)) {
        obj(2952).assign(v);
        notify(0xc000005a);
    }
}

struct T08173d8c {
    bool eq(const T08173d8c &v) __asm__("FUN_0833f060");
    int assign(const T08173d8c &v) __asm__("FUN_0833f170");
    char m_raw[16];
};

struct S08173d8c {
    void set(const T08173d8c &v) __asm__("FUN_08173d8c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173d8c &obj(int off) { return *(T08173d8c *)((char *)this + off); }
};

void S08173d8c::set(const T08173d8c &v)
{
    if (word(4620) != 2 || !obj(2816).eq(v)) {
        obj(2816).assign(v);
        notify(0xc0000040);
    }
}

struct T08173dec {
    bool eq(const T08173dec &v) __asm__("FUN_080ff37c");
    int assign(const T08173dec &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08173dec {
    void set(const T08173dec &v) __asm__("FUN_08173dec");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173dec &obj(int off) { return *(T08173dec *)((char *)this + off); }
};

void S08173dec::set(const T08173dec &v)
{
    if (word(4616) != 2 || !obj(2436).eq(v)) {
        obj(2436).assign(v);
        notify(0xc0000057);
    }
}

struct T08173e88 {
    bool eq(const T08173e88 &v) __asm__("FUN_0833fcec");
    int assign(const T08173e88 &v) __asm__("FUN_08340234");
    char m_raw[16];
};

struct S08173e88 {
    void set(const T08173e88 &v) __asm__("FUN_08173e88");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173e88 &obj(int off) { return *(T08173e88 *)((char *)this + off); }
};

void S08173e88::set(const T08173e88 &v)
{
    if (word(4608) != 2 || !obj(2408).eq(v)) {
        obj(2408).assign(v);
        notify(0xc000004b);
    }
}

struct T08173ee8 {
    bool eq(const T08173ee8 &v) __asm__("FUN_0833fcec");
    int assign(const T08173ee8 &v) __asm__("FUN_08340234");
    char m_raw[16];
};

struct S08173ee8 {
    void set(const T08173ee8 &v) __asm__("FUN_08173ee8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173ee8 &obj(int off) { return *(T08173ee8 *)((char *)this + off); }
};

void S08173ee8::set(const T08173ee8 &v)
{
    if (word(4604) != 2 || !obj(2384).eq(v)) {
        obj(2384).assign(v);
        notify(0xc0000006);
    }
}

struct T08173f48 {
    bool eq(const T08173f48 &v) __asm__("FUN_0834562c");
    int assign(const T08173f48 &v) __asm__("FUN_08345608");
    char m_raw[16];
};

struct S08173f48 {
    void set(const T08173f48 &v) __asm__("FUN_08173f48");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08173f48 &obj(int off) { return *(T08173f48 *)((char *)this + off); }
};

void S08173f48::set(const T08173f48 &v)
{
    if (word(4600) != 2 || !obj(2368).eq(v)) {
        obj(2368).assign(v);
        notify(0xc0000005);
    }
}

struct T081740d4 {
    bool eq(const T081740d4 &v) __asm__("FUN_080ff37c");
    int assign(const T081740d4 &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S081740d4 {
    void set(const T081740d4 &v) __asm__("FUN_081740d4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081740d4 &obj(int off) { return *(T081740d4 *)((char *)this + off); }
};

void S081740d4::set(const T081740d4 &v)
{
    if (word(4576) != 2 || !obj(1968).eq(v)) {
        obj(1968).assign(v);
        notify(0xc000005d);
    }
}

struct T08174134 {
    bool eq(const T08174134 &v) __asm__("FUN_0816fd70");
    int assign(const T08174134 &v) __asm__("FUN_08170308");
    char m_raw[16];
};

struct S08174134 {
    void set(const T08174134 &v) __asm__("FUN_08174134");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174134 &obj(int off) { return *(T08174134 *)((char *)this + off); }
};

void S08174134::set(const T08174134 &v)
{
    if (word(4572) != 2 || !obj(1884).eq(v)) {
        obj(1884).assign(v);
        notify(0xc0000048);
    }
}

struct T08174194 {
    bool eq(const T08174194 &v) __asm__("FUN_080ff37c");
    int assign(const T08174194 &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S08174194 {
    void set(const T08174194 &v) __asm__("FUN_08174194");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174194 &obj(int off) { return *(T08174194 *)((char *)this + off); }
};

void S08174194::set(const T08174194 &v)
{
    if (word(4568) != 2 || !obj(1504).eq(v)) {
        obj(1504).assign(v);
        notify(0xc000005b);
    }
}

struct T081741f4 {
    bool eq(const T081741f4 &v) __asm__("FUN_081016f0");
    int assign(const T081741f4 &v) __asm__("FUN_08101824");
    char m_raw[16];
};

struct S081741f4 {
    void set(const T081741f4 &v) __asm__("FUN_081741f4");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081741f4 &obj(int off) { return *(T081741f4 *)((char *)this + off); }
};

void S081741f4::set(const T081741f4 &v)
{
    if (word(4564) != 2 || !obj(1440).eq(v)) {
        obj(1440).assign(v);
        notify(0xc000000c);
    }
}

struct T08174254 {
    bool eq(const T08174254 &v) __asm__("FUN_08335714");
    int assign(const T08174254 &v) __asm__("FUN_0833574c");
    char m_raw[16];
};

struct S08174254 {
    void set(const T08174254 &v) __asm__("FUN_08174254");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174254 &obj(int off) { return *(T08174254 *)((char *)this + off); }
};

void S08174254::set(const T08174254 &v)
{
    if (word(4560) != 2 || !obj(1424).eq(v)) {
        obj(1424).assign(v);
        notify(0xc0000056);
    }
}

struct T0817432c {
    bool eq(const T0817432c &v) __asm__("FUN_080ff37c");
    int assign(const T0817432c &v) __asm__("FUN_08100aec");
    char m_raw[16];
};

struct S0817432c {
    void set(const T0817432c &v) __asm__("FUN_0817432c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817432c &obj(int off) { return *(T0817432c *)((char *)this + off); }
};

void S0817432c::set(const T0817432c &v)
{
    if (word(4548) != 2 || !obj(1036).eq(v)) {
        obj(1036).assign(v);
        notify(0xc000005c);
    }
}

struct T0817438c {
    bool eq(const T0817438c &v) __asm__("FUN_08341394");
    int assign(const T0817438c &v) __asm__("FUN_08341458");
    char m_raw[16];
};

struct S0817438c {
    void set(const T0817438c &v) __asm__("FUN_0817438c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817438c &obj(int off) { return *(T0817438c *)((char *)this + off); }
};

void S0817438c::set(const T0817438c &v)
{
    if (word(4544) != 2 || !obj(1012).eq(v)) {
        obj(1012).assign(v);
        notify(0xc0000049);
    }
}

struct T081743ec {
    bool eq(const T081743ec &v) __asm__("FUN_0806d7e8");
    int assign(const T081743ec &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S081743ec {
    void set(const T081743ec &v) __asm__("FUN_081743ec");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081743ec &obj(int off) { return *(T081743ec *)((char *)this + off); }
};

void S081743ec::set(const T081743ec &v)
{
    if (word(4540) != 2 || !obj(1008).eq(v)) {
        obj(1008).assign(v);
        notify(0xc0000004);
    }
}

struct T0817444c {
    bool eq(const T0817444c &v) __asm__("FUN_0833f060");
    int assign(const T0817444c &v) __asm__("FUN_0833f170");
    char m_raw[16];
};

struct S0817444c {
    void set(const T0817444c &v) __asm__("FUN_0817444c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817444c &obj(int off) { return *(T0817444c *)((char *)this + off); }
};

void S0817444c::set(const T0817444c &v)
{
    if (word(4536) != 2 || !obj(872).eq(v)) {
        obj(872).assign(v);
        notify(0xc0000009);
    }
}

struct T081744e8 {
    bool eq(const T081744e8 &v) __asm__("FUN_08141c04");
    int assign(const T081744e8 &v) __asm__("FUN_08140ab4");
    char m_raw[16];
};

struct S081744e8 {
    void set(const T081744e8 &v) __asm__("FUN_081744e8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081744e8 &obj(int off) { return *(T081744e8 *)((char *)this + off); }
};

void S081744e8::set(const T081744e8 &v)
{
    if (word(4528) != 2 || !obj(780).eq(v)) {
        obj(780).assign(v);
        notify(0xc0000038);
    }
}

struct T08174548 {
    bool eq(const T08174548 &v) __asm__("FUN_0806d7e8");
    int assign(const T08174548 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08174548 {
    void set(const T08174548 &v) __asm__("FUN_08174548");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174548 &obj(int off) { return *(T08174548 *)((char *)this + off); }
};

void S08174548::set(const T08174548 &v)
{
    if (word(4524) != 2 || !obj(776).eq(v)) {
        obj(776).assign(v);
        notify(0xc0000036);
    }
}

struct T08174624 {
    bool eq(const T08174624 &v) __asm__("FUN_08344e74");
    int assign(const T08174624 &v) __asm__("FUN_08344ee0");
    char m_raw[16];
};

struct S08174624 {
    void set(const T08174624 &v) __asm__("FUN_08174624");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174624 &obj(int off) { return *(T08174624 *)((char *)this + off); }
};

void S08174624::set(const T08174624 &v)
{
    if (word(4512) != 2 || !obj(668).eq(v)) {
        obj(668).assign(v);
        notify(0xc0000045);
    }
}

struct T081747ec {
    bool eq(const T081747ec &v) __asm__("FUN_0834483c");
    int assign(const T081747ec &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S081747ec {
    void set(const T081747ec &v) __asm__("FUN_081747ec");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081747ec &obj(int off) { return *(T081747ec *)((char *)this + off); }
};

void S081747ec::set(const T081747ec &v)
{
    if (word(4484) != 2 || !obj(612).eq(v)) {
        obj(612).assign(v);
        notify(0xc000003d);
    }
}

struct T0817488c {
    bool eq(const T0817488c &v) __asm__("FUN_0834483c");
    int assign(const T0817488c &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S0817488c {
    void set(const T0817488c &v) __asm__("FUN_0817488c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817488c &obj(int off) { return *(T0817488c *)((char *)this + off); }
};

void S0817488c::set(const T0817488c &v)
{
    if (word(4476) != 2 || !obj(576).eq(v)) {
        obj(576).assign(v);
        notify(0xc0000033);
    }
}

struct T081748ec {
    bool eq(const T081748ec &v) __asm__("FUN_0806d7e8");
    int assign(const T081748ec &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S081748ec {
    void set(const T081748ec &v) __asm__("FUN_081748ec");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081748ec &obj(int off) { return *(T081748ec *)((char *)this + off); }
};

void S081748ec::set(const T081748ec &v)
{
    if (word(4472) != 2 || !obj(572).eq(v)) {
        obj(572).assign(v);
        notify(0xc0000031);
    }
}

struct T0817494c {
    bool eq(const T0817494c &v) __asm__("FUN_0833f060");
    int assign(const T0817494c &v) __asm__("FUN_0833f170");
    char m_raw[16];
};

struct S0817494c {
    void set(const T0817494c &v) __asm__("FUN_0817494c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817494c &obj(int off) { return *(T0817494c *)((char *)this + off); }
};

void S0817494c::set(const T0817494c &v)
{
    if (word(4468) != 2 || !obj(436).eq(v)) {
        obj(436).assign(v);
        notify(0xc0000047);
    }
}

struct T08174a9c {
    bool eq(const T08174a9c &v) __asm__("FUN_08141c04");
    int assign(const T08174a9c &v) __asm__("FUN_08140ab4");
    char m_raw[16];
};

struct S08174a9c {
    void set(const T08174a9c &v) __asm__("FUN_08174a9c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174a9c &obj(int off) { return *(T08174a9c *)((char *)this + off); }
};

void S08174a9c::set(const T08174a9c &v)
{
    if (word(4448) != 2 || !obj(332).eq(v)) {
        obj(332).assign(v);
        notify(0xc0000015);
    }
}

struct T08174afc {
    bool eq(const T08174afc &v) __asm__("FUN_0806d7e8");
    int assign(const T08174afc &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08174afc {
    void set(const T08174afc &v) __asm__("FUN_08174afc");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174afc &obj(int off) { return *(T08174afc *)((char *)this + off); }
};

void S08174afc::set(const T08174afc &v)
{
    if (word(4444) != 2 || !obj(328).eq(v)) {
        obj(328).assign(v);
        notify(0xc0000011);
    }
}

struct T08174d08 {
    bool eq(const T08174d08 &v) __asm__("FUN_08146f04");
    int assign(const T08174d08 &v) __asm__("FUN_08147918");
    char m_raw[16];
};

struct S08174d08 {
    void set(const T08174d08 &v) __asm__("FUN_08174d08");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174d08 &obj(int off) { return *(T08174d08 *)((char *)this + off); }
};

void S08174d08::set(const T08174d08 &v)
{
    if (word(4412) != 2 || !obj(292).eq(v)) {
        obj(292).assign(v);
        notify(0xc0000052);
    }
}

struct T08174da8 {
    bool eq(const T08174da8 &v) __asm__("FUN_0806d7e8");
    int assign(const T08174da8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08174da8 {
    void set(const T08174da8 &v) __asm__("FUN_08174da8");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174da8 &obj(int off) { return *(T08174da8 *)((char *)this + off); }
};

void S08174da8::set(const T08174da8 &v)
{
    if (word(4404) != 2 || !obj(284).eq(v)) {
        obj(284).assign(v);
        notify(0xc0000017);
    }
}

struct T08174fac {
    bool eq(const T08174fac &v) __asm__("FUN_0834483c");
    int assign(const T08174fac &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S08174fac {
    void set(const T08174fac &v) __asm__("FUN_08174fac");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08174fac &obj(int off) { return *(T08174fac *)((char *)this + off); }
};

void S08174fac::set(const T08174fac &v)
{
    if (word(4372) != 2 || !obj(224).eq(v)) {
        obj(224).assign(v);
        notify(0xc0000010);
    }
}

struct T0817500c {
    bool eq(const T0817500c &v) __asm__("FUN_081481a8");
    int assign(const T0817500c &v) __asm__("FUN_080d6bd4");
    char m_raw[16];
};

struct S0817500c {
    void set(const T0817500c &v) __asm__("FUN_0817500c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817500c &obj(int off) { return *(T0817500c *)((char *)this + off); }
};

void S0817500c::set(const T0817500c &v)
{
    if (word(4368) != 2 || !obj(208).eq(v)) {
        obj(208).assign(v);
        notify(0xc0000013);
    }
}

struct T0817521c {
    bool eq(const T0817521c &v) __asm__("FUN_0833e9b4");
    int assign(const T0817521c &v) __asm__("FUN_0833e998");
    char m_raw[16];
};

struct S0817521c {
    void set(const T0817521c &v) __asm__("FUN_0817521c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817521c &obj(int off) { return *(T0817521c *)((char *)this + off); }
};

void S0817521c::set(const T0817521c &v)
{
    if (word(4336) != 2 || !obj(168).eq(v)) {
        obj(168).assign(v);
        notify(0xc0000008);
    }
}

struct T0817527c {
    bool eq(const T0817527c &v) __asm__("FUN_0816fccc");
    int assign(const T0817527c &v) __asm__("FUN_08170154");
    char m_raw[16];
};

struct S0817527c {
    void set(const T0817527c &v) __asm__("FUN_0817527c");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0817527c &obj(int off) { return *(T0817527c *)((char *)this + off); }
};

void S0817527c::set(const T0817527c &v)
{
    if (word(4332) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000007);
    }
}

struct T081753f0 {
    bool eq(const T081753f0 &v) __asm__("FUN_0816fe10");
    int assign(const T081753f0 &v) __asm__("FUN_08170348");
    char m_raw[16];
};

struct S081753f0 {
    void set(const T081753f0 &v) __asm__("FUN_081753f0");
    void notify(unsigned id) __asm__("FUN_08171a1c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T081753f0 &obj(int off) { return *(T081753f0 *)((char *)this + off); }
};

void S081753f0::set(const T081753f0 &v)
{
    if (word(4672) != 2 || !obj(3516).eq(v)) {
        obj(3516).assign(v);
        notify(0xc000004e);
    }
}

struct T0844c590 {
    bool eq(const T0844c590 &v) __asm__("FUN_08f6f948");
    int assign(const T0844c590 &v) __asm__("FUN_08f6f92c");
    char m_raw[16];
};

struct S0844c590 {
    void set(const T0844c590 &v) __asm__("FUN_0844c590");
    void notify(unsigned id) __asm__("FUN_0844c26c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0844c590 &obj(int off) { return *(T0844c590 *)((char *)this + off); }
};

void S0844c590::set(const T0844c590 &v)
{
    if (word(236) != 2 || !obj(180).eq(v)) {
        obj(180).assign(v);
        notify(0xc0000001);
    }
}

struct T0853bc40 {
    bool eq(const T0853bc40 &v) __asm__("FUN_08539a86");
    int assign(const T0853bc40 &v) __asm__("FUN_08539a3a");
    char m_raw[16];
};

struct S0853bc40 {
    void set(const T0853bc40 &v) __asm__("FUN_0853bc40");
    void notify(unsigned id) __asm__("FUN_0853b98c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0853bc40 &obj(int off) { return *(T0853bc40 *)((char *)this + off); }
};

void S0853bc40::set(const T0853bc40 &v)
{
    if (word(480) != 2 || !obj(432).eq(v)) {
        obj(432).assign(v);
        notify(0xc0000007);
    }
}

struct T086bf038 {
    bool eq(const T086bf038 &v) __asm__("FUN_08607cc4");
    int assign(const T086bf038 &v) __asm__("FUN_08607d54");
    char m_raw[16];
};

struct S086bf038 {
    void set(const T086bf038 &v) __asm__("FUN_086bf038");
    void notify(unsigned id) __asm__("FUN_086beef8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T086bf038 &obj(int off) { return *(T086bf038 *)((char *)this + off); }
};

void S086bf038::set(const T086bf038 &v)
{
    if (word(192) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000002);
    }
}

struct T086bf098 {
    bool eq(const T086bf098 &v) __asm__("FUN_0806d7e8");
    int assign(const T086bf098 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S086bf098 {
    void set(const T086bf098 &v) __asm__("FUN_086bf098");
    void notify(unsigned id) __asm__("FUN_086beef8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T086bf098 &obj(int off) { return *(T086bf098 *)((char *)this + off); }
};

void S086bf098::set(const T086bf098 &v)
{
    if (word(188) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000001);
    }
}

struct T086c2580 {
    bool eq(const T086c2580 &v) __asm__("FUN_081d7d04");
    int assign(const T086c2580 &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S086c2580 {
    void set(const T086c2580 &v) __asm__("FUN_086c2580");
    void notify(unsigned id) __asm__("FUN_086c20ec");
    int &word(int off) { return *(int *)((char *)this + off); }
    T086c2580 &obj(int off) { return *(T086c2580 *)((char *)this + off); }
};

void S086c2580::set(const T086c2580 &v)
{
    if (word(196) != 2 || !obj(140).eq(v)) {
        obj(140).assign(v);
        notify(0xc0000005);
    }
}

struct T08d2a310 {
    bool eq(const T08d2a310 &v) __asm__("FUN_08d29b98");
    int assign(const T08d2a310 &v) __asm__("FUN_08d29a3c");
    char m_raw[16];
};

struct S08d2a310 {
    void set(const T08d2a310 &v) __asm__("FUN_08d2a310");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d2a310 &obj(int off) { return *(T08d2a310 *)((char *)this + off); }
};

void S08d2a310::set(const T08d2a310 &v)
{
    if (word(612) != 2 || !obj(528).eq(v)) {
        obj(528).assign(v);
        notify(0xc000000d);
    }
}

struct T08d2a370 {
    bool eq(const T08d2a370 &v) __asm__("FUN_08d31f4c");
    int assign(const T08d2a370 &v) __asm__("FUN_08d32858");
    char m_raw[16];
};

struct S08d2a370 {
    void set(const T08d2a370 &v) __asm__("FUN_08d2a370");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d2a370 &obj(int off) { return *(T08d2a370 *)((char *)this + off); }
};

void S08d2a370::set(const T08d2a370 &v)
{
    if (word(608) != 2 || !obj(400).eq(v)) {
        obj(400).assign(v);
        notify(0xc000000c);
    }
}

struct T08d2a46c {
    bool eq(const T08d2a46c &v) __asm__("FUN_08d31f4c");
    int assign(const T08d2a46c &v) __asm__("FUN_08d32858");
    char m_raw[16];
};

struct S08d2a46c {
    void set(const T08d2a46c &v) __asm__("FUN_08d2a46c");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d2a46c &obj(int off) { return *(T08d2a46c *)((char *)this + off); }
};

void S08d2a46c::set(const T08d2a46c &v)
{
    if (word(592) != 2 || !obj(184).eq(v)) {
        obj(184).assign(v);
        notify(0xc0000008);
    }
}

struct T08d2a4cc {
    bool eq(const T08d2a4cc &v) __asm__("FUN_08d29af4");
    int assign(const T08d2a4cc &v) __asm__("FUN_08d29cd4");
    char m_raw[16];
};

struct S08d2a4cc {
    void set(const T08d2a4cc &v) __asm__("FUN_08d2a4cc");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d2a4cc &obj(int off) { return *(T08d2a4cc *)((char *)this + off); }
};

void S08d2a4cc::set(const T08d2a4cc &v)
{
    if (word(588) != 2 || !obj(148).eq(v)) {
        obj(148).assign(v);
        notify(0xc0000007);
    }
}

struct T08d2a71c {
    bool eq(const T08d2a71c &v) __asm__("FUN_08166b58");
    int assign(const T08d2a71c &v) __asm__("FUN_08123e94");
    char m_raw[16];
};

struct S08d2a71c {
    void set(const T08d2a71c &v) __asm__("FUN_08d2a71c");
    void notify(unsigned id) __asm__("FUN_08d29e64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d2a71c &obj(int off) { return *(T08d2a71c *)((char *)this + off); }
};

void S08d2a71c::set(const T08d2a71c &v)
{
    if (word(604) != 2 || !obj(348).eq(v)) {
        obj(348).assign(v);
        notify(0xc000000b);
    }
}

struct T08dec140 {
    bool eq(const T08dec140 &v) __asm__("FUN_08deb758");
    int assign(const T08dec140 &v) __asm__("FUN_08deb700");
    char m_raw[16];
};

struct S08dec140 {
    void set(const T08dec140 &v) __asm__("FUN_08dec140");
    void notify(unsigned id) __asm__("FUN_08debe18");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08dec140 &obj(int off) { return *(T08dec140 *)((char *)this + off); }
};

void S08dec140::set(const T08dec140 &v)
{
    if (word(208) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000009);
    }
}

struct T08dec254 {
    bool eq(const T08dec254 &v) __asm__("FUN_08deb672");
    int assign(const T08dec254 &v) __asm__("FUN_08deb624");
    char m_raw[16];
};

struct S08dec254 {
    void set(const T08dec254 &v) __asm__("FUN_08dec254");
    void notify(unsigned id) __asm__("FUN_08debe18");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08dec254 &obj(int off) { return *(T08dec254 *)((char *)this + off); }
};

void S08dec254::set(const T08dec254 &v)
{
    if (word(192) != 2 || !obj(128).eq(v)) {
        obj(128).assign(v);
        notify(0xc0000005);
    }
}

struct T08e547c8 {
    bool eq(const T08e547c8 &v) __asm__("FUN_081d5b3e");
    int assign(const T08e547c8 &v) __asm__("FUN_081d5acc");
    char m_raw[16];
};

struct S08e547c8 {
    void set(const T08e547c8 &v) __asm__("FUN_08e547c8");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08e547c8 &obj(int off) { return *(T08e547c8 *)((char *)this + off); }
};

void S08e547c8::set(const T08e547c8 &v)
{
    if (word(364) != 2 || !obj(200).eq(v)) {
        obj(200).assign(v);
        notify(0xc0000004);
    }
}

struct T08e54864 {
    bool eq(const T08e54864 &v) __asm__("FUN_081d5a4e");
    int assign(const T08e54864 &v) __asm__("FUN_081d59f6");
    char m_raw[16];
};

struct S08e54864 {
    void set(const T08e54864 &v) __asm__("FUN_08e54864");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08e54864 &obj(int off) { return *(T08e54864 *)((char *)this + off); }
};

void S08e54864::set(const T08e54864 &v)
{
    if (word(356) != 2 || !obj(192).eq(v)) {
        obj(192).assign(v);
        notify(0xc0000002);
    }
}

struct T08e548c4 {
    bool eq(const T08e548c4 &v) __asm__("FUN_08df09a4");
    int assign(const T08e548c4 &v) __asm__("FUN_08df096c");
    char m_raw[16];
};

struct S08e548c4 {
    void set(const T08e548c4 &v) __asm__("FUN_08e548c4");
    void notify(unsigned id) __asm__("FUN_08e543cc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08e548c4 &obj(int off) { return *(T08e548c4 *)((char *)this + off); }
};

void S08e548c4::set(const T08e548c4 &v)
{
    if (word(352) != 2 || !obj(156).eq(v)) {
        obj(156).assign(v);
        notify(0xc0000001);
    }
}

struct T09217cb8 {
    bool eq(const T09217cb8 &v) __asm__("FUN_088cb49c");
    int assign(const T09217cb8 &v) __asm__("FUN_08444368");
    char m_raw[16];
};

struct S09217cb8 {
    void set(const T09217cb8 &v) __asm__("FUN_09217cb8");
    void notify(unsigned id) __asm__("FUN_092179e0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09217cb8 &obj(int off) { return *(T09217cb8 *)((char *)this + off); }
};

void S09217cb8::set(const T09217cb8 &v)
{
    if (word(200) != 2 || !obj(160).eq(v)) {
        obj(160).assign(v);
        notify(0xc0000004);
    }
}

struct T09217d18 {
    bool eq(const T09217d18 &v) __asm__("FUN_088cb49c");
    int assign(const T09217d18 &v) __asm__("FUN_08444368");
    char m_raw[16];
};

struct S09217d18 {
    void set(const T09217d18 &v) __asm__("FUN_09217d18");
    void notify(unsigned id) __asm__("FUN_092179e0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09217d18 &obj(int off) { return *(T09217d18 *)((char *)this + off); }
};

void S09217d18::set(const T09217d18 &v)
{
    if (word(196) != 2 || !obj(144).eq(v)) {
        obj(144).assign(v);
        notify(0xc0000003);
    }
}

struct T08458564 {
    bool eq(const T08458564 &v) __asm__("FUN_08f74084");
    char m_raw[6];
};

struct S08458564 {
    void set(const T08458564 &v) __asm__("FUN_08458564");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08458564 &obj(int off) { return *(T08458564 *)((char *)this + off); }
};

void S08458564::set(const T08458564 &v)
{
    if (word(308) != 2 || !obj(248).eq(v)) {
        cpy(&obj(248), &v, 6);
        notify(0xc0000008);
    }
}

struct T08458810 {
    bool eq(const T08458810 &v) __asm__("FUN_08f7401c");
    char m_raw[24];
};

struct S08458810 {
    void set(const T08458810 &v) __asm__("FUN_08458810");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08458810 &obj(int off) { return *(T08458810 *)((char *)this + off); }
};

void S08458810::set(const T08458810 &v)
{
    if (word(276) != 2 || !obj(136).eq(v)) {
        cpy(&obj(136), &v, 24);
        notify(0xc0000002);
    }
}

struct T08461360 {
    bool eq(const T08461360 &v) __asm__("FUN_08f7606c");
    char m_raw[20];
};

struct S08461360 {
    void set(const T08461360 &v) __asm__("FUN_08461360");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08461360 &obj(int off) { return *(T08461360 *)((char *)this + off); }
};

void S08461360::set(const T08461360 &v)
{
    if (word(340) != 2 || !obj(268).eq(v)) {
        cpy(&obj(268), &v, 20);
        notify(0xc000000c);
    }
}

struct T0846e50c {
    bool eq(const T0846e50c &v) __asm__("FUN_08f7dc78");
    char m_raw[16];
};

struct S0846e50c {
    void set(const T0846e50c &v) __asm__("FUN_0846e50c");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e50c &obj(int off) { return *(T0846e50c *)((char *)this + off); }
};

void S0846e50c::set(const T0846e50c &v)
{
    if (word(696) != 2 || !obj(548).eq(v)) {
        cpy(&obj(548), &v, 16);
        notify(0xc000001c);
    }
}

struct T08458750 {
    bool eq(const T08458750 &v) __asm__("FUN_08f73fd4");
    void assign(const T08458750 &v) __asm__("FUN_0804d180");
    char m_raw[16];
};

void asg08458750(T08458750 *, const T08458750 &) __asm__("FUN_0804d180");

struct S08458750 {
    void set(const T08458750 &v) __asm__("FUN_08458750");
    void notify(unsigned id) __asm__("FUN_0845800c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08458750 &obj(int off) { return *(T08458750 *)((char *)this + off); }
};

void S08458750::set(const T08458750 &v)
{
    if (word(284) != 2 || !obj(196).eq(v)) {
        register void (*f)(T08458750 *, const T08458750 &) __asm__("r3") = asg08458750;
        f(&obj(196), v);
        notify(0xc0000000);
    }
}

struct T0846e66c {
    bool eq(const T0846e66c &v) __asm__("FUN_08f7dc4c");
    long long v;
};

struct S0846e66c {
    void set(const T0846e66c &v) __asm__("FUN_0846e66c");
    void notify(unsigned id) __asm__("FUN_0846d8a0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846e66c &obj(int off) { return *(T0846e66c *)((char *)this + off); }
};

void S0846e66c::set(const T0846e66c &v)
{
    if (word(0x2a8) != 2 || !obj(0x1fc).eq(v)) {
        ((long long *)((char *)this + 0x1fc))[0] = *(const long long *)&v;
        notify(0xc0000018);
    }
}

struct T084773d8 {
    bool eq(const T084773d8 &v) __asm__("FUN_08473fc0");
    long long v;
};

struct S084773d8 {
    void set(const T084773d8 &v) __asm__("FUN_084773d8");
    void notify(unsigned id) __asm__("FUN_084769a8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084773d8 &obj(int off) { return *(T084773d8 *)((char *)this + off); }
};

void S084773d8::set(const T084773d8 &v)
{
    if (word(0x238) != 2 || !obj(0x124).eq(v)) {
        ((long long *)((char *)this + 0x124))[0] = *(const long long *)&v;
        notify(0xc000000b);
    }
}

struct T0870fdd0 {
    bool eq(const T0870fdd0 &v) __asm__("FUN_09077c9c");
    char m_raw[16];
};

struct S0870fdd0 {
    void set(const T0870fdd0 &v) __asm__("FUN_0870fdd0");
    void notify(unsigned id) __asm__("FUN_0870ea00");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0870fdd0 &obj(int off) { return *(T0870fdd0 *)((char *)this + off); }
};

void S0870fdd0::set(const T0870fdd0 &v)
{
    if (word(1868) != 2 || !obj(1596).eq(v)) {
        cpy(&obj(1596), &v, 16);
        notify(0xc0000038);
    }
}

struct T087106bc {
    bool eq(const T087106bc &v) __asm__("FUN_090784bc");
    char m_raw[20];
};

struct S087106bc {
    void set(const T087106bc &v) __asm__("FUN_087106bc");
    void notify(unsigned id) __asm__("FUN_0870ea00");
    int &word(int off) { return *(int *)((char *)this + off); }
    T087106bc &obj(int off) { return *(T087106bc *)((char *)this + off); }
};

void S087106bc::set(const T087106bc &v)
{
    if (word(1752) != 2 || !obj(664).eq(v)) {
        cpy(&obj(664), &v, 20);
        notify(0xc0000017);
    }
}

struct T087108dc {
    bool eq(const T087108dc &v) __asm__("FUN_085ceec8");
    long long v;
};

struct S087108dc {
    void set(const T087108dc &v) __asm__("FUN_087108dc");
    void notify(unsigned id) __asm__("FUN_0870ea00");
    int &word(int off) { return *(int *)((char *)this + off); }
    T087108dc &obj(int off) { return *(T087108dc *)((char *)this + off); }
};

void S087108dc::set(const T087108dc &v)
{
    if (word(0x6c0) != 2 || !obj(0x1b0).eq(v)) {
        ((long long *)((char *)this + 0x1b0))[0] = *(const long long *)&v;
        notify(0xc0000009);
    }
}

struct T08710b4c {
    bool eq(const T08710b4c &v) __asm__("FUN_085ceec8");
    long long v;
};

struct S08710b4c {
    void set(const T08710b4c &v) __asm__("FUN_08710b4c");
    void notify(unsigned id) __asm__("FUN_0870ea00");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08710b4c &obj(int off) { return *(T08710b4c *)((char *)this + off); }
};

void S08710b4c::set(const T08710b4c &v)
{
    if (word(0x6a0) != 2 || !obj(0x150).eq(v)) {
        ((long long *)((char *)this + 0x150))[0] = *(const long long *)&v;
        notify(0xc0000015);
    }
}


struct T080f2518 {
    bool eq(const T080f2518 &v) __asm__("FUN_080f16bc");
    int assign(const T080f2518 &v) __asm__("FUN_080f1678");
    char m_raw[16];
};

struct S080f2518 {
    void set(const T080f2518 &v) __asm__("FUN_080f2518");
    void notify(unsigned id) __asm__("FUN_080f2070");
    int &word(int off) { return *(int *)((char *)this + off); }
    T080f2518 &obj(int off) { return *(T080f2518 *)((char *)this + off); }
};

void S080f2518::set(const T080f2518 &v)
{
    if (((int *)((char *)this + 124))[11] != 2 || !obj(112).eq(v)) {
        obj(112).assign(v);
        notify(0xc0000001);
    }
}

struct T084424a8 {
    bool eq(const T084424a8 &v) __asm__("FUN_08f6c436");
    int assign(const T084424a8 &v) __asm__("FUN_08f6c4fe");
    char m_raw[16];
};

struct S084424a8 {
    void set(const T084424a8 &v) __asm__("FUN_084424a8");
    void notify(unsigned id) __asm__("FUN_08442424");
    int &word(int off) { return *(int *)((char *)this + off); }
    T084424a8 &obj(int off) { return *(T084424a8 *)((char *)this + off); }
};

void S084424a8::set(const T084424a8 &v)
{
    if (((int *)((char *)this + 124))[4] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T08443210 {
    bool eq(const T08443210 &v) __asm__("FUN_08f6c5a8");
    int assign(const T08443210 &v) __asm__("FUN_08f6c77c");
    char m_raw[16];
};

struct S08443210 {
    void set(const T08443210 &v) __asm__("FUN_08443210");
    void notify(unsigned id) __asm__("FUN_08443140");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08443210 &obj(int off) { return *(T08443210 *)((char *)this + off); }
};

void S08443210::set(const T08443210 &v)
{
    if (((int *)((char *)this + 124))[5] != 2 || !obj(112).eq(v)) {
        obj(112).assign(v);
        notify(0xc0000001);
    }
}

struct T08444c20 {
    bool eq(const T08444c20 &v) __asm__("FUN_08f6c8b8");
    int assign(const T08444c20 &v) __asm__("FUN_08f6c884");
    char m_raw[16];
};

struct S08444c20 {
    void set(const T08444c20 &v) __asm__("FUN_08444c20");
    void notify(unsigned id) __asm__("FUN_08444b14");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08444c20 &obj(int off) { return *(T08444c20 *)((char *)this + off); }
};

void S08444c20::set(const T08444c20 &v)
{
    if (((int *)((char *)this + 124))[5] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T0846557c {
    bool eq(const T0846557c &v) __asm__("FUN_0806d7e8");
    int assign(const T0846557c &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S0846557c {
    void set(const T0846557c &v) __asm__("FUN_0846557c");
    void notify(unsigned id) __asm__("FUN_08465398");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846557c &obj(int off) { return *(T0846557c *)((char *)this + off); }
};

void S0846557c::set(const T0846557c &v)
{
    if (((int *)((char *)this + 124))[12] != 2 || !obj(152).eq(v)) {
        obj(152).assign(v);
        notify(0xc0000002);
    }
}

struct T08465614 {
    bool eq(const T08465614 &v) __asm__("FUN_08464dc4");
    int assign(const T08465614 &v) __asm__("FUN_08464d0c");
    char m_raw[16];
};

struct S08465614 {
    void set(const T08465614 &v) __asm__("FUN_08465614");
    void notify(unsigned id) __asm__("FUN_08465398");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08465614 &obj(int off) { return *(T08465614 *)((char *)this + off); }
};

void S08465614::set(const T08465614 &v)
{
    if (((int *)((char *)this + 124))[10] != 2 || !obj(112).eq(v)) {
        obj(112).assign(v);
        notify(0xc0000000);
    }
}

struct T08469fe8 {
    bool eq(const T08469fe8 &v) __asm__("FUN_08469e90");
    int assign(const T08469fe8 &v) __asm__("FUN_08469dd8");
    char m_raw[16];
};

struct S08469fe8 {
    void set(const T08469fe8 &v) __asm__("FUN_08469fe8");
    void notify(unsigned id) __asm__("FUN_08469f64");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08469fe8 &obj(int off) { return *(T08469fe8 *)((char *)this + off); }
};

void S08469fe8::set(const T08469fe8 &v)
{
    if (((int *)((char *)this + 124))[2] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T0846adf8 {
    bool eq(const T0846adf8 &v) __asm__("FUN_081d7d04");
    int assign(const T0846adf8 &v) __asm__("FUN_080b1208");
    char m_raw[16];
};

struct S0846adf8 {
    void set(const T0846adf8 &v) __asm__("FUN_0846adf8");
    void notify(unsigned id) __asm__("FUN_0846aca4");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0846adf8 &obj(int off) { return *(T0846adf8 *)((char *)this + off); }
};

void S0846adf8::set(const T0846adf8 &v)
{
    if (((int *)((char *)this + 124))[6] != 2 || !obj(120).eq(v)) {
        obj(120).assign(v);
        notify(0xc0000002);
    }
}

struct T0847d80c {
    bool eq(const T0847d80c &v) __asm__("FUN_0847d354");
    int assign(const T0847d80c &v) __asm__("FUN_0847d2a0");
    char m_raw[16];
};

struct S0847d80c {
    void set(const T0847d80c &v) __asm__("FUN_0847d80c");
    void notify(unsigned id) __asm__("FUN_0847d73c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T0847d80c &obj(int off) { return *(T0847d80c *)((char *)this + off); }
};

void S0847d80c::set(const T0847d80c &v)
{
    if (((int *)((char *)this + 124))[2] != 2 || !obj(112).eq(v)) {
        obj(112).assign(v);
        notify(0xc0000001);
    }
}

struct T086bf0f8 {
    bool eq(const T086bf0f8 &v) __asm__("FUN_08607cc4");
    int assign(const T086bf0f8 &v) __asm__("FUN_08607d54");
    char m_raw[16];
};

struct S086bf0f8 {
    void set(const T086bf0f8 &v) __asm__("FUN_086bf0f8");
    void notify(unsigned id) __asm__("FUN_086beef8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T086bf0f8 &obj(int off) { return *(T086bf0f8 *)((char *)this + off); }
};

void S086bf0f8::set(const T086bf0f8 &v)
{
    if (((int *)((char *)this + 124))[15] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T08720864 {
    bool eq(const T08720864 &v) __asm__("FUN_0806d7e8");
    int assign(const T08720864 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S08720864 {
    void set(const T08720864 &v) __asm__("FUN_08720864");
    void notify(unsigned id) __asm__("FUN_087207e0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08720864 &obj(int off) { return *(T08720864 *)((char *)this + off); }
};

void S08720864::set(const T08720864 &v)
{
    if (((int *)((char *)this + 64))[12] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T089cb3a4 {
    bool eq(const T089cb3a4 &v) __asm__("FUN_0806d7e8");
    int assign(const T089cb3a4 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct S089cb3a4 {
    void set(const T089cb3a4 &v) __asm__("FUN_089cb3a4");
    void notify(unsigned id) __asm__("FUN_089cb320");
    int &word(int off) { return *(int *)((char *)this + off); }
    T089cb3a4 &obj(int off) { return *(T089cb3a4 *)((char *)this + off); }
};

void S089cb3a4::set(const T089cb3a4 &v)
{
    if (((int *)((char *)this + 64))[12] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T08d24208 {
    bool eq(const T08d24208 &v) __asm__("FUN_08d23fb8");
    int assign(const T08d24208 &v) __asm__("FUN_08125720");
    char m_raw[16];
};

struct S08d24208 {
    void set(const T08d24208 &v) __asm__("FUN_08d24208");
    void notify(unsigned id) __asm__("FUN_08d24068");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08d24208 &obj(int off) { return *(T08d24208 *)((char *)this + off); }
};

void S08d24208::set(const T08d24208 &v)
{
    if (((int *)((char *)this + 124))[15] != 2 || !obj(116).eq(v)) {
        obj(116).assign(v);
        notify(0xc0000002);
    }
}

struct T08dcf5a4 {
    bool eq(const T08dcf5a4 &v) __asm__("FUN_0834483c");
    int assign(const T08dcf5a4 &v) __asm__("FUN_0834498c");
    char m_raw[16];
};

struct S08dcf5a4 {
    void set(const T08dcf5a4 &v) __asm__("FUN_08dcf5a4");
    void notify(unsigned id) __asm__("FUN_08dcf3bc");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08dcf5a4 &obj(int off) { return *(T08dcf5a4 *)((char *)this + off); }
};

void S08dcf5a4::set(const T08dcf5a4 &v)
{
    if (((int *)((char *)this + 124))[15] != 2 || !obj(132).eq(v)) {
        obj(132).assign(v);
        notify(0xc0000005);
    }
}

struct T08e53990 {
    bool eq(const T08e53990 &v) __asm__("FUN_081d2ada");
    int assign(const T08e53990 &v) __asm__("FUN_081d2a8a");
    char m_raw[16];
};

struct S08e53990 {
    void set(const T08e53990 &v) __asm__("FUN_08e53990");
    void notify(unsigned id) __asm__("FUN_08e537f8");
    int &word(int off) { return *(int *)((char *)this + off); }
    T08e53990 &obj(int off) { return *(T08e53990 *)((char *)this + off); }
};

void S08e53990::set(const T08e53990 &v)
{
    if (((int *)((char *)this + 124))[9] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000000);
    }
}

struct T09217e14 {
    bool eq(const T09217e14 &v) __asm__("FUN_0876d098");
    int assign(const T09217e14 &v) __asm__("FUN_0876d064");
    char m_raw[16];
};

struct S09217e14 {
    void set(const T09217e14 &v) __asm__("FUN_09217e14");
    void notify(unsigned id) __asm__("FUN_092179e0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T09217e14 &obj(int off) { return *(T09217e14 *)((char *)this + off); }
};

void S09217e14::set(const T09217e14 &v)
{
    if (((int *)((char *)this + 124))[15] != 2 || !obj(108).eq(v)) {
        obj(108).assign(v);
        notify(0xc0000001);
    }
}

struct S084614e4 {
    void set(const long long &v) __asm__("FUN_084614e4");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    struct Sub { int p[3]; long long v; };
    long long &ll(int off) { return ((Sub *)((char *)this + off))->v; }
};

void S084614e4::set(const long long &v)
{
    if (word(0x144) != 2 || ll(188) != v) {
        ll(188) = v;
        notify(0xc0000008);
    }
}

struct S08461538 {
    void set(const long long &v) __asm__("FUN_08461538");
    void notify(unsigned id) __asm__("FUN_08460ebc");
    int &word(int off) { return *(int *)((char *)this + off); }
    struct Sub { int p[1]; long long v; };
    long long &ll(int off) { return ((Sub *)((char *)this + off))->v; }
};

void S08461538::set(const long long &v)
{
    if (word(0x140) != 2 || ll(188) != v) {
        ll(188) = v;
        notify(0xc0000005);
    }
}

struct S0845b868 {
    void set(const long long &v) __asm__("FUN_0845b868");
    void notify(unsigned id) __asm__("FUN_0845b56c");
    int &word(int off) { return *(int *)((char *)this + off); }
    struct Sub { long long v; };
    long long &ll(int off) { return ((Sub *)((char *)this + off))->v; }
};

void S0845b868::set(const long long &v)
{
    if (word(0xd8) != 2 || ll(184) != v) {
        ll(184) = v;
        notify(0xc0000002);
    }
}

struct S0845e700 {
    char m_pad[116];
    long long m_f;
    void set(const long long &v) __asm__("FUN_0845e700");
    void notify(unsigned id) __asm__("FUN_0845e59c");
};

void S0845e700::set(const long long &v)
{
    if (((int *)((char *)this + 124))[2] != 2 || m_f != v) {
        m_f = v;
        notify(0xc0000001);
    }
}

struct S0845e750 {
    char m_pad[108];
    long long m_f;
    void set(const long long &v) __asm__("FUN_0845e750");
    void notify(unsigned id) __asm__("FUN_0845e59c");
};

void S0845e750::set(const long long &v)
{
    if (((int *)((char *)this + 124))[1] != 2 || m_f != v) {
        m_f = v;
        notify(0xc0000000);
    }
}

struct P08167eb8 {
    int x, y;
};

struct S08167eb8 {
    P08167eb8 &obj(int off) { return *(P08167eb8 *)((char *)this + off); }
    void set(const P08167eb8 &v) __asm__("FUN_08167eb8");
    void notify(unsigned id) __asm__("FUN_08166e70");
    int &word(int off) { return *(int *)((char *)this + off); }
};

void S08167eb8::set(const P08167eb8 &v)
{
    if (word(0x32c) != 2 || obj(0x104).x != v.x || obj(0x104).y != v.y) {
        obj(0x104).x = v.x;
        obj(0x104).y = v.y;
        notify(0xc000000c);
    }
}

struct B08447270 {
    char c;
    bool operator==(const B08447270 &o) const {
        char a = c;
        char b = o.c;
        return b == a;
    }
};

struct P08447270 {
    int x;
    B08447270 y;
};

struct S08447270 {
    P08447270 &obj(int off) { return *(P08447270 *)((char *)this + off); }
    void set(const P08447270 &v) __asm__("FUN_08447270");
    void notify(unsigned id) __asm__("FUN_08446a6c");
    int &word(int off) { return *(int *)((char *)this + off); }
};

void S08447270::set(const P08447270 &v)
{
    if (word(0x268) != 2 || obj(0x1e4).x != v.x || !(obj(0x1e4).y == v.y)) {
        cpy(&obj(0x1e4), &v, 5);
        notify(0xc000000f);
    }
}

struct T080edd94 {
    bool eq(const T080edd94 &v) __asm__("FUN_080ed388");
    int m_v;
};

struct S080edd94 {
    void set(const T080edd94 &v) __asm__("FUN_080edd94");
    void notify(unsigned id) __asm__("FUN_080edacc");
};

void S080edd94::set(const T080edd94 &v)
{
    char *b = (char *)this + 124;
    if (((int *)b)[14] != 2 || !((T080edd94 *)((char *)this + 0x94))->eq(v)) {
        ((int *)b)[6] = v.m_v;
        notify(0xc0000006);
    }
}
