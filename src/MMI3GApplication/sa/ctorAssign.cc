/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9S0913a4f0C1ERKS_=0x0913a4f0 _ZTV10CValueBase=0x09a31388 _ZN9S09153700C1ERKS_=0x09153700 _ZN11T09153700_0C1Ev=0x091542d8 _ZN11T09153700_1C1Ev=0x09154254 _ZN11T09153700_2C1Ev=0x0915437c _ZN11T09153700_3C1Ev=0x09154400 _ZN11T09153700_4C1Ev=0x09154464 _ZN9S0915bf60C1ERKS_=0x0915bf60 _ZN11T0915bf60_0C1Ev=0x09159ddc _ZN11T0915bf60_1C1Ev=0x09159d24 _ZN9S0915f188C1ERKS_=0x0915f188 _ZN11T0915f188_0C1Ev=0x0915c828 _ZN11T0915f188_1C1Ev=0x0915c8f4 _ZN11T0915f188_2C1Ev=0x0915c978 _ZN11T0915f188_3C1Ev=0x0915c9fc _ZN9S09165e2cC1ERKS_=0x09165e2c _ZN11T09165e2c_0C1Ev=0x091667e4 _ZN11T09165e2c_1C1Ev=0x091668e8 _ZN9S09176048C1ERKS_=0x09176048 _ZN11T09176048_0C1Ev=0x09176930 _ZN9S0917f17cC1ERKS_=0x0917f17c _ZN11T0917f17c_0C1Ev=0x0810f770 _ZN11T0917f17c_1C1Ev=0x0806244c _ZN9S09181ec0C1ERKS_=0x09181ec0 _ZN11T09181ec0_0C1Ev=0x0835cd10 _ZN9S0918e5fcC1ERKS_=0x0918e5fc _ZN11T0918e5fc_0C1Ev=0x0876da4c _ZN11T0918e5fc_1C1Ev=0x0918c9fc _ZN11T0918e5fc_2C1Ev=0x0876e58c _ZN9S09195d34C1ERKS_=0x09195d34 _ZN11T09195d34_0C1Ev=0x09194564 _ZN11T09195d34_1C1Ev=0x08085636 _ZN11T09195d34_2C1Ev=0x0806244c _ZN9S091a14ccC1ERKS_=0x091a14cc _ZTV10CValueBase=0x09a31388 _ZN11T091a14cc_0C1Ev=0x0919edf4 _ZN9S091a42c8C1ERKS_=0x091a42c8 _ZN11T091a42c8_0C1Ev=0x0907addc _ZN11T091a42c8_1C1Ev=0x0907adf2 _ZN11T091a42c8_2C1Ev=0x091a2cd8 memcpy=0x08049910 _ZN9S091b0dc0C1ERKS_=0x091b0dc0 _ZTV10CValueBase=0x09a31388 _ZN11T091b0dc0_0C1Ev=0x080642b0 _ZN9S091c59e4C1ERKS_=0x091c59e4 _ZTV10CValueBase=0x09a31388 _ZN11T091c59e4_0C1Ev=0x0887ae9c */

struct M12 { int a, b, c; };
struct CValueBase {
    CValueBase() {}
    virtual ~CValueBase();
};

struct W0913a4f0_4 {
    CValueBase v;
    W0913a4f0_4 &operator=(const W0913a4f0_4 &) __asm__("FUN_080641d0");
};
struct W0913a4f0_20 {
    CValueBase v;
    W0913a4f0_20 &operator=(const W0913a4f0_20 &) __asm__("FUN_080641d0");
};
struct W0913a4f0_24 {
    CValueBase v;
    W0913a4f0_24 &operator=(const W0913a4f0_24 &) __asm__("FUN_080641d0");
};
struct S0913a4f0 {
    S0913a4f0(const S0913a4f0 &o);
    int m_0;
    W0913a4f0_4 m_4;
    int m_8;
    char m_12;
    char m_pad13[3];
    int m_16;
    W0913a4f0_20 m_20;
    W0913a4f0_24 m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

S0913a4f0::S0913a4f0(const S0913a4f0 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_20 = o.m_20;
    m_24 = o.m_24;
    m_28 = o.m_28;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_40 = o.m_40;
    m_44 = o.m_44;
}

struct T09153700_0 {
    T09153700_0();
    T09153700_0 &operator=(const T09153700_0 &) __asm__("FUN_091542f4");
    char m_[24];
};
struct T09153700_1 {
    T09153700_1();
    T09153700_1 &operator=(const T09153700_1 &) __asm__("FUN_0915426c");
    char m_[16];
};
struct T09153700_2 {
    T09153700_2();
    T09153700_2 &operator=(const T09153700_2 &) __asm__("FUN_09154394");
    char m_[16];
};
struct T09153700_3 {
    T09153700_3();
    T09153700_3 &operator=(const T09153700_3 &) __asm__("FUN_09154414");
    char m_[8];
};
struct T09153700_4 {
    T09153700_4();
    T09153700_4 &operator=(const T09153700_4 &) __asm__("FUN_09154476");
    char m_[4];
};
struct S09153700 {
    S09153700(const S09153700 &o);
    T09153700_0 m_0;
    int m_24;
    int m_28;
    int m_32;
    T09153700_1 m_36;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    T09153700_2 m_68;
    int m_84;
    int m_88;
    int m_92;
    T09153700_3 m_96;
    int m_104;
    int m_108;
    int m_112;
    int m_116;
    T09153700_4 m_120;
    int m_124;
};

S09153700::S09153700(const S09153700 &o)
{
    m_0 = o.m_0;
    m_24 = o.m_24;
    m_28 = o.m_28;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_52 = o.m_52;
    m_56 = o.m_56;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_68 = o.m_68;
    m_84 = o.m_84;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_96 = o.m_96;
    m_104 = o.m_104;
    m_108 = o.m_108;
    m_112 = o.m_112;
    m_116 = o.m_116;
    m_120 = o.m_120;
    m_124 = o.m_124;
}

struct T0915bf60_0 {
    T0915bf60_0();
    T0915bf60_0 &operator=(const T0915bf60_0 &) __asm__("FUN_09159dfc");
    char m_[32];
};
struct T0915bf60_1 {
    T0915bf60_1();
    T0915bf60_1 &operator=(const T0915bf60_1 &) __asm__("FUN_09159d40");
    char m_[24];
};
struct S0915bf60 {
    S0915bf60(const S0915bf60 &o);
    T0915bf60_0 m_0;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    T0915bf60_1 m_64;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
};

S0915bf60::S0915bf60(const S0915bf60 &o)
{
    m_0 = o.m_0;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_40 = o.m_40;
    m_44 = o.m_44;
    m_48 = o.m_48;
    m_52 = o.m_52;
    m_56 = o.m_56;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_96 = o.m_96;
    m_100 = o.m_100;
    m_104 = o.m_104;
    m_108 = o.m_108;
}

struct T0915f188_0 {
    T0915f188_0();
    T0915f188_0 &operator=(const T0915f188_0 &) __asm__("FUN_0915c846");
    char m_[28];
};
struct T0915f188_1 {
    T0915f188_1();
    T0915f188_1 &operator=(const T0915f188_1 &) __asm__("FUN_0915c90c");
    char m_[16];
};
struct T0915f188_2 {
    T0915f188_2();
    T0915f188_2 &operator=(const T0915f188_2 &) __asm__("FUN_0915c990");
    char m_[16];
};
struct T0915f188_3 {
    T0915f188_3();
    T0915f188_3 &operator=(const T0915f188_3 &) __asm__("FUN_0915ca12");
    char m_[12];
};
struct S0915f188 {
    S0915f188(const S0915f188 &o);
    T0915f188_0 m_0;
    int m_28;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    T0915f188_1 m_52;
    T0915f188_2 m_68;
    int m_84;
    int m_88;
    int m_92;
    T0915f188_3 m_96;
    int m_108;
    int m_112;
    int m_116;
    int m_120;
    int m_124;
};

S0915f188::S0915f188(const S0915f188 &o)
{
    m_0 = o.m_0;
    m_28 = o.m_28;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_40 = o.m_40;
    m_44 = o.m_44;
    m_48 = o.m_48;
    m_52 = o.m_52;
    m_68 = o.m_68;
    m_84 = o.m_84;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_96 = o.m_96;
    m_108 = o.m_108;
    m_112 = o.m_112;
    m_116 = o.m_116;
    m_120 = o.m_120;
    m_124 = o.m_124;
}

struct T09165e2c_0 {
    T09165e2c_0();
    T09165e2c_0 &operator=(const T09165e2c_0 &) __asm__("FUN_0916680c");
    char m_[48];
};
struct T09165e2c_1 {
    T09165e2c_1();
    T09165e2c_1 &operator=(const T09165e2c_1 &) __asm__("FUN_09166916");
    char m_[60];
};
struct S09165e2c {
    S09165e2c(const S09165e2c &o);
    T09165e2c_0 m_0;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    int m_76;
    int m_80;
    int m_84;
    int m_88;
    T09165e2c_1 m_92;
    int m_152;
    int m_156;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_176;
    int m_180;
};

S09165e2c::S09165e2c(const S09165e2c &o)
{
    m_0 = o.m_0;
    m_48 = o.m_48;
    m_52 = o.m_52;
    m_56 = o.m_56;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_68 = o.m_68;
    m_72 = o.m_72;
    m_76 = o.m_76;
    m_80 = o.m_80;
    m_84 = o.m_84;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_152 = o.m_152;
    m_156 = o.m_156;
    m_160 = o.m_160;
    m_164 = o.m_164;
    m_168 = o.m_168;
    m_172 = o.m_172;
    m_176 = o.m_176;
    m_180 = o.m_180;
}

struct T09176048_0 {
    T09176048_0();
    T09176048_0 &operator=(const T09176048_0 &) __asm__("FUN_0917694e");
    char m_[28];
};
struct S09176048 {
    S09176048(const S09176048 &o);
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    T09176048_0 m_32;
    char m_60;
    char m_pad61[3];
    int m_64;
    int m_68;
    int m_72;
};

S09176048::S09176048(const S09176048 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_20 = o.m_20;
    m_24 = o.m_24;
    m_28 = o.m_28;
    m_32 = o.m_32;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_68 = o.m_68;
    m_72 = o.m_72;
}

struct T0917f17c_0 {
    T0917f17c_0();
    T0917f17c_0 &operator=(const T0917f17c_0 &) __asm__("FUN_081153c4");
    char m_[16];
};
struct T0917f17c_1 {
    T0917f17c_1();
    T0917f17c_1 &operator=(const T0917f17c_1 &) __asm__("FUN_0808ab5c");
    char m_[4];
};
struct S0917f17c {
    S0917f17c(const S0917f17c &o);
    T0917f17c_0 m_0;
    T0917f17c_1 m_16;
};

S0917f17c::S0917f17c(const S0917f17c &o)
{
    m_0 = o.m_0;
    m_16 = o.m_16;
}

struct T09181ec0_0 {
    T09181ec0_0();
    T09181ec0_0 &operator=(const T09181ec0_0 &) __asm__("FUN_08444368");
    char m_[16];
};
struct S09181ec0 {
    S09181ec0(const S09181ec0 &o);
    T09181ec0_0 m_0;
    char m_16;
    char m_17;
    char m_18;
    char m_pad19[1];
    int m_20;
    T09181ec0_0 m_24;
};

S09181ec0::S09181ec0(const S09181ec0 &o)
{
    m_0 = o.m_0;
    m_16 = o.m_16;
    m_17 = o.m_17;
    m_18 = o.m_18;
    m_20 = o.m_20;
    m_24 = o.m_24;
}

struct T0918e5fc_0 {
    T0918e5fc_0();
    T0918e5fc_0 &operator=(const T0918e5fc_0 &) __asm__("FUN_0918cd5c");
    char m_[68];
};
struct T0918e5fc_1 {
    T0918e5fc_1();
    T0918e5fc_1 &operator=(const T0918e5fc_1 &) __asm__("FUN_0918ce30");
    char m_[40];
};
struct T0918e5fc_2 {
    T0918e5fc_2();
    T0918e5fc_2 &operator=(const T0918e5fc_2 &) __asm__("FUN_0918cf04");
    char m_[4];
};
struct S0918e5fc {
    S0918e5fc(const S0918e5fc &o);
    T0918e5fc_0 m_0;
    T0918e5fc_1 m_68;
    int m_108;
    int m_112;
    T0918e5fc_2 m_116;
};

S0918e5fc::S0918e5fc(const S0918e5fc &o)
{
    m_0 = o.m_0;
    m_68 = o.m_68;
    m_108 = o.m_108;
    m_112 = o.m_112;
    m_116 = o.m_116;
}

struct T09195d34_0 {
    T09195d34_0();
    T09195d34_0 &operator=(const T09195d34_0 &) __asm__("FUN_09194580");
    char m_[4];
};
struct T09195d34_1 {
    T09195d34_1();
    T09195d34_1 &operator=(const T09195d34_1 &) __asm__("FUN_08086194");
    char m_[16];
};
struct T09195d34_2 {
    T09195d34_2();
    T09195d34_2 &operator=(const T09195d34_2 &) __asm__("FUN_0808ab5c");
    char m_[16];
};
struct S09195d34 {
    S09195d34(const S09195d34 &o);
    char m_0;
    char m_pad1[3];
    int m_4;
    T09195d34_0 m_8;
    int m_12;
    short m_16;
    char m_18;
    char m_pad19[1];
    int m_20;
    T09195d34_1 m_24;
    T09195d34_2 m_40;
    short m_56;
};

S09195d34::S09195d34(const S09195d34 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_18 = o.m_18;
    m_20 = o.m_20;
    m_24 = o.m_24;
    m_40 = o.m_40;
    m_56 = o.m_56;
}

struct T091a14cc_0 {
    T091a14cc_0();
    T091a14cc_0 &operator=(const T091a14cc_0 &) __asm__("FUN_0919f6d0");
    char m_[40];
};
struct W091a14cc_76 {
    CValueBase v;
    W091a14cc_76 &operator=(const W091a14cc_76 &) __asm__("FUN_080641d0");
};
struct S091a14cc {
    S091a14cc(const S091a14cc &o);
    int m_0;
    int m_4;
    T091a14cc_0 m_8;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
    int m_68;
    int m_72;
    W091a14cc_76 m_76;
    int m_80;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

S091a14cc::S091a14cc(const S091a14cc &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_48 = o.m_48;
    m_52 = o.m_52;
    m_56 = o.m_56;
    m_60 = o.m_60;
    m_64 = o.m_64;
    m_68 = o.m_68;
    m_72 = o.m_72;
    m_76 = o.m_76;
    m_80 = o.m_80;
    m_84 = o.m_84;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_96 = o.m_96;
    m_100 = o.m_100;
    m_104 = o.m_104;
    m_108 = o.m_108;
    m_112 = o.m_112;
}

struct T091a42c8_0 {
    T091a42c8_0();
    char m_[4];
};
struct T091a42c8_1 {
    T091a42c8_1();
    char m_[8];
};
struct T091a42c8_2 {
    T091a42c8_2();
    T091a42c8_2 &operator=(const T091a42c8_2 &) __asm__("FUN_091a2f08");
    char m_[4];
};
struct S091a42c8 {
    S091a42c8(const S091a42c8 &o);
    int m_0;
    T091a42c8_0 m_4;
    T091a42c8_1 m_8;
    T091a42c8_2 m_16;
};

S091a42c8::S091a42c8(const S091a42c8 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_16 = o.m_16;
}

struct T091b0dc0_0 {
    T091b0dc0_0();
    T091b0dc0_0 &operator=(const T091b0dc0_0 &) __asm__("FUN_080b1208");
    char m_[16];
};
struct W091b0dc0_20 {
    CValueBase v;
    W091b0dc0_20 &operator=(const W091b0dc0_20 &) __asm__("FUN_080641d0");
};
struct S091b0dc0 {
    S091b0dc0(const S091b0dc0 &o);
    int m_0;
    T091b0dc0_0 m_4;
    W091b0dc0_20 m_20;
    int m_24;
};

S091b0dc0::S091b0dc0(const S091b0dc0 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_20 = o.m_20;
    m_24 = o.m_24;
}

struct T091c59e4_0 {
    T091c59e4_0();
    T091c59e4_0 &operator=(const T091c59e4_0 &) __asm__("FUN_09124e08");
    char m_[48];
};
struct W091c59e4_92 {
    CValueBase v;
    W091c59e4_92 &operator=(const W091c59e4_92 &) __asm__("FUN_080641d0");
};
struct W091c59e4_96 {
    CValueBase v;
    W091c59e4_96 &operator=(const W091c59e4_96 &) __asm__("FUN_080641d0");
};
struct S091c59e4 {
    S091c59e4(const S091c59e4 &o);
    int m_0;
    int m_4;
    int m_8;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_32;
    T091c59e4_0 m_36;
    int m_84;
    int m_88;
    W091c59e4_92 m_92;
    W091c59e4_96 m_96;
    int m_100;
    int m_104;
    int m_108;
    int m_112;
};

S091c59e4::S091c59e4(const S091c59e4 &o)
{
    m_0 = o.m_0;
    m_4 = o.m_4;
    m_8 = o.m_8;
    m_12 = o.m_12;
    m_16 = o.m_16;
    m_20 = o.m_20;
    m_24 = o.m_24;
    m_28 = o.m_28;
    m_32 = o.m_32;
    m_36 = o.m_36;
    m_84 = o.m_84;
    m_88 = o.m_88;
    m_92 = o.m_92;
    m_96 = o.m_96;
    m_100 = o.m_100;
    m_104 = o.m_104;
    m_108 = o.m_108;
    m_112 = o.m_112;
}

