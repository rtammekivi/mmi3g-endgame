/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__("_ZTV5nc_nb = 0x082bb724");
__asm__("_ZTV6nc_ctx = 0x082bb870");

struct nc_nb {
    virtual void c0();
    virtual void c1();
    virtual ~nc_nb() {}
    const int c4;
    nc_nb(int a) : c4(a) {}
};

struct nc_amgi {
    nc_nb b0;
    nc_nb b8;
    char p10[72 - 16];
    nc_nb b48;
    char p50[0x4f8 - 80];
    nc_nb b4f8;
    char p500[0x50c - 0x500];
    nc_nb b50c;
    char p514[0xb5c - 0x514];
    nc_nb bb5c;
    nc_nb bb64;
    nc_amgi(int a);
};
__asm__(".set _ZN7nc_amgiC1Ei, FUN_08268d60");

struct sr_title;

struct CVtsi {
    nc_nb b0;
    nc_nb b8;
    char p10[0x200 - 16];
    nc_nb b200;
    char p208[0x14c0 - 0x208];
    nc_nb b14c0;
    char p14c8[0x14d4 - 0x14c8];
    nc_nb b14d4;
    char p14dc[0x14e8 - 0x14dc];
    nc_nb b14e8;
    CVtsi(sr_title *t);
};

struct nc_m606c {
    nc_nb b0;
    nc_m606c(int a);
};
__asm__(".set _ZN8nc_m606cC1Ei, FUN_0826a6c0");

struct nc_m81c8 {
    nc_nb b0;
    char p8[72 - 8];
    nc_nb b48;
    nc_m81c8(int a);
};
__asm__(".set _ZN8nc_m81c8C1Ei, FUN_0826c3a0");

struct nc_m8520 {
    nc_nb b0;
    nc_m8520(int a);
};
__asm__(".set _ZN8nc_m8520C1Ei, FUN_0826d5c0");

struct nc_m89a0 {
    nc_nb b0;
    nc_m89a0(int a);
};
__asm__(".set _ZN8nc_m89a0C1Ei, FUN_0826c7a0");

struct nc_vmgi {
    nc_nb b0;
    nc_nb b8;
    char p10[0x40 - 16];
    nc_nb b40;
    char p48[0x67c - 0x48];
    nc_nb b67c;
    char p684[0xcb8 - 0x684];
    nc_nb bcb8;
    nc_vmgi(int a);
};
__asm__(".set _ZN7nc_vmgiC1Ei, FUN_08270500");

struct nc_vtsi {
    nc_nb b0;
    nc_nb b8;
    char p10[0x1c0 - 16];
    nc_nb b1c0;
    nc_vtsi(int a);
};
__asm__(".set _ZN7nc_vtsiC1Ei, FUN_0826eac0");

struct nc_vmg {
    nc_vmg(int a);
    ~nc_vmg();
    char d[0xab54 - 0x9b50];
};
__asm__(".set _ZN6nc_vmgC1Ei, FUN_081fddc0");
__asm__(".set _ZN6nc_vmgD1Ev, FUN_081fde20");

struct nc_mab54 {
    nc_nb b0;
    nc_mab54(int a);
};
__asm__(".set _ZN8nc_mab54C1Ei, FUN_0826f1e0");

struct nc_sappt {
    nc_nb b0;
    nc_nb b8;
    nc_sappt(int a);
};
__asm__(".set _ZN8nc_sapptC1Ei, FUN_0826de80");

struct nc_m15328 {
    nc_m15328();
};
__asm__(".set _ZN9nc_m15328C1Ev, FUN_0824b680");

struct nc_ctx : nc_nb {
    nc_ctx(int a);
    virtual void key();
    nc_amgi amgi;
    char pb6c[0xb74 - 8 - sizeof(nc_amgi)];
    CVtsi atsi;
    char p1[0x606c - 0xb74 - sizeof(CVtsi)];
    nc_m606c m606c;
    char p2[0x81c8 - 0x606c - sizeof(nc_m606c)];
    nc_m81c8 m81c8;
    char p3[0x8520 - 0x81c8 - sizeof(nc_m81c8)];
    nc_m8520 m8520;
    char p4[0x8760 - 0x8520 - sizeof(nc_m8520)];
    nc_m8520 m8760;
    char p5[0x89a0 - 0x8760 - sizeof(nc_m8520)];
    nc_m89a0 m89a0;
    char p6[0x8cb0 - 0x89a0 - sizeof(nc_m89a0)];
    nc_vmgi vmgi;
    char p7[0x997c - 0x8cb0 - sizeof(nc_vmgi)];
    nc_vtsi vtsi;
    char p8[0x9b50 - 0x997c - sizeof(nc_vtsi)];
    nc_vmg vmg;
    nc_mab54 mab54;
    char p9[0x10e2c - 0xab54 - sizeof(nc_mab54)];
    nc_sappt sappt;
    char p10[0x15300 - 0x10e2c - sizeof(nc_sappt)];
    int cur_atsi;
    int cur_vtsi;
    int cur_x;
    char p15[0x15328 - 0x1530c];
    nc_m15328 m15328;
};

__asm__(".global FUN_081fe760\n.set FUN_081fe760, _ZN6nc_ctxC2Ei");
__asm__(".global FUN_081feaa0\n.set FUN_081feaa0, _ZN6nc_ctxC1Ei");

nc_ctx::nc_ctx(int a) : nc_nb(a), amgi(a), atsi((sr_title *)a), m606c(a), m81c8(a), m8520(a), m8760(a), m89a0(a), vmgi(a), vtsi(a),
    vmg(a), mab54(a), sappt(a), cur_atsi(0), cur_vtsi(0), cur_x(0)
{
}
