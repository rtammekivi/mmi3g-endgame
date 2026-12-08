/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memcmp=0x08045828 */
extern "C" int memcmp(const void *a, const void *b, unsigned int n);

static inline bool NV_FAILED(int r) { return r < 0; }
static inline bool NV_SUCCEEDED(int r) { return r >= 0; }

struct NvGuid {
    unsigned char b[16];
};

extern const NvGuid asf_guid_0 __asm__("asf_guid_0");
__asm__(".set asf_guid_0, 0x082b1ea4");
extern const NvGuid asf_guid_1 __asm__("asf_guid_1");
__asm__(".set asf_guid_1, 0x082b1eb4");
extern const NvGuid asf_guid_2 __asm__("asf_guid_2");
__asm__(".set asf_guid_2, 0x082b1ec4");
extern const NvGuid asf_guid_3 __asm__("asf_guid_3");
__asm__(".set asf_guid_3, 0x082b1ed4");
extern const NvGuid asf_guid_4 __asm__("asf_guid_4");
__asm__(".set asf_guid_4, 0x082b1ee4");
extern const NvGuid asf_guid_5 __asm__("asf_guid_5");
__asm__(".set asf_guid_5, 0x082b1ef4");
extern const NvGuid asf_guid_6 __asm__("asf_guid_6");
__asm__(".set asf_guid_6, 0x082b1f04");
extern const NvGuid asf_guid_7 __asm__("asf_guid_7");
__asm__(".set asf_guid_7, 0x082b1f14");
extern const NvGuid asf_guid_8 __asm__("asf_guid_8");
__asm__(".set asf_guid_8, 0x082b1f24");
extern const NvGuid asf_guid_9 __asm__("asf_guid_9");
__asm__(".set asf_guid_9, 0x082b1f34");
extern const NvGuid asf_guid_10 __asm__("asf_guid_10");
__asm__(".set asf_guid_10, 0x082b1f44");
extern const NvGuid asf_guid_11 __asm__("asf_guid_11");
__asm__(".set asf_guid_11, 0x082b1f54");
extern const NvGuid asf_guid_12 __asm__("asf_guid_12");
__asm__(".set asf_guid_12, 0x082b1f64");
extern const NvGuid asf_guid_13 __asm__("asf_guid_13");
__asm__(".set asf_guid_13, 0x082b1f74");
extern const NvGuid asf_guid_14 __asm__("asf_guid_14");
__asm__(".set asf_guid_14, 0x082b1f84");
extern const NvGuid asf_guid_15 __asm__("asf_guid_15");
__asm__(".set asf_guid_15, 0x082b1f94");
extern const NvGuid asf_guid_16 __asm__("asf_guid_16");
__asm__(".set asf_guid_16, 0x082b1fa4");
extern const NvGuid asf_guid_17 __asm__("asf_guid_17");
__asm__(".set asf_guid_17, 0x082b1fb4");
extern const NvGuid asf_guid_18 __asm__("asf_guid_18");
__asm__(".set asf_guid_18, 0x082b1fc4");
extern const NvGuid asf_guid_19 __asm__("asf_guid_19");
__asm__(".set asf_guid_19, 0x082b1fd4");
extern const NvGuid asf_guid_20 __asm__("asf_guid_20");
__asm__(".set asf_guid_20, 0x082b1fe4");
extern const NvGuid asf_guid_21 __asm__("asf_guid_21");
__asm__(".set asf_guid_21, 0x082b1ff4");
extern const NvGuid asf_guid_22 __asm__("asf_guid_22");
__asm__(".set asf_guid_22, 0x082b2004");
extern const NvGuid asf_guid_23 __asm__("asf_guid_23");
__asm__(".set asf_guid_23, 0x082b2014");
extern const NvGuid asf_guid_24 __asm__("asf_guid_24");
__asm__(".set asf_guid_24, 0x082b2024");
extern const NvGuid asf_guid_25 __asm__("asf_guid_25");
__asm__(".set asf_guid_25, 0x082b2034");
extern const NvGuid asf_guid_26 __asm__("asf_guid_26");
__asm__(".set asf_guid_26, 0x082b2044");
extern const NvGuid asf_guid_27 __asm__("asf_guid_27");
__asm__(".set asf_guid_27, 0x082b2054");
extern const NvGuid asf_guid_28 __asm__("asf_guid_28");
__asm__(".set asf_guid_28, 0x082b2064");
extern const NvGuid asf_guid_29 __asm__("asf_guid_29");
__asm__(".set asf_guid_29, 0x082b2074");
extern const NvGuid asf_guid_30 __asm__("asf_guid_30");
__asm__(".set asf_guid_30, 0x082b2084");
extern const NvGuid asf_guid_31 __asm__("asf_guid_31");
__asm__(".set asf_guid_31, 0x082b2094");
extern const NvGuid asf_guid_32 __asm__("asf_guid_32");
__asm__(".set asf_guid_32, 0x082b20a4");
extern const NvGuid asf_guid_33 __asm__("asf_guid_33");
__asm__(".set asf_guid_33, 0x082b20b4");
extern const NvGuid asf_guid_34 __asm__("asf_guid_34");
__asm__(".set asf_guid_34, 0x082b20c4");
extern const NvGuid asf_guid_35 __asm__("asf_guid_35");
__asm__(".set asf_guid_35, 0x082b20d4");

static inline bool NvIsGuid(const NvGuid &g, const NvGuid &ref)
{
    return memcmp(&g, &ref, 16) == 0;
}

struct NvAsfObjHdr {
    NvGuid guid;
    unsigned long long size;
    unsigned char *data;
    unsigned long long pos;
};

template <int N> struct NvAsfObjN {
    NvAsfObjHdr h;
    char rest[N - 36];
};

struct NvAsfHdrExt {
    NvAsfObjHdr h;
    char pad24[16];
    unsigned long long pos;
};

struct NvAsfStream;
struct NvAsfStreamVt {
    int (*f[44])(NvAsfStream *s, void *o);
};
struct NvAsfStream {
    NvAsfStreamVt *vt;
};

struct CNvAsfParser {
    NvAsfStream *io;
    int state;
    char pad8[8];
    unsigned long long x10;
    char pad18[68];
    NvAsfObjN<72> data;
    NvAsfHdrExt ext;
    char pad_e0[0x3c];
    int x11c;
    int x120;
    char pad124[0x94];
    int x1b8;

    int ReadObject(NvAsfObjHdr *o) __asm__("FUN_08119060");
    int DataObj(void *o) __asm__("FUN_0811e200");
    int Obj2(void *o) __asm__("FUN_0811e9c0");
    int Obj3(void *o) __asm__("FUN_0811ebe0");
    int Obj4(void *o) __asm__("FUN_0811f0a0");
    int Obj5(void *o) __asm__("FUN_0811f560");
    int Obj6(void *o) __asm__("FUN_08119200");
    int Obj7(void *o) __asm__("FUN_08119640");
    int Obj8(void *o) __asm__("FUN_0811a400");
    int Obj9(void *o) __asm__("FUN_0811a500");
    int Obj10(void *o) __asm__("FUN_0811a7c0");
    int Obj11(void *o) __asm__("FUN_0811aaa0");
    int Obj12(void *o) __asm__("FUN_0811aec0");
    int Obj13(void *o) __asm__("FUN_0811af80");
    int Obj14(void *o) __asm__("FUN_0811b040");
    int Obj15(void *o) __asm__("FUN_0811b2a0");
    int Obj16(void *o) __asm__("FUN_0811b860");
    int Obj17(void *o) __asm__("FUN_0811b6c0");
    int Obj18(void *o) __asm__("FUN_0811ba40");
    int Obj19(void *o) __asm__("FUN_0811bc20");
    int Obj20(void *o) __asm__("FUN_0811bce0");
    int Obj21(void *o) __asm__("FUN_0811bde0");
    int Obj22(void *o) __asm__("FUN_0811be40");
    int Obj23(void *o) __asm__("FUN_0811c6a0");
    int Obj24(void *o) __asm__("FUN_0811c760");
    int Obj25(void *o) __asm__("FUN_0811c8a0");
    int Obj26(void *o) __asm__("FUN_0811ca20");
    int Obj27(void *o) __asm__("FUN_0811cb80");
    int Obj28(void *o) __asm__("FUN_0811cca0");
    int Obj29(void *o) __asm__("FUN_0811d180");
    int Obj30(void *o) __asm__("FUN_0811d6a0");
    int Obj31(void *o) __asm__("FUN_0811d840");
    int Obj32(void *o) __asm__("FUN_0811d9e0");
    int Obj33(void *o) __asm__("FUN_0811db80");
    int Obj35(void *o) __asm__("FUN_0811dc40");
    int Objd(void *o) __asm__("FUN_0811fa20");
    int Object(long *st) __asm__("FUN_08117980");
};

int CNvAsfParser::Object(long *st)
{
    NvAsfObjHdr h;
    NvAsfObjN<72> o2;
    NvAsfObjN<56> o3;
    NvAsfObjN<56> o4;
    NvAsfObjN<56> o5;
    NvAsfObjN<100> o7;
    NvAsfObjN<64> o8;
    NvAsfObjN<60> o9;
    NvAsfObjN<64> o10;
    NvAsfObjN<72> o11;
    NvAsfObjN<60> o12;
    NvAsfObjN<60> o13;
    NvAsfObjN<88> o14;
    NvAsfObjN<44> o15;
    NvAsfObjN<72> o16;
    NvAsfObjN<44> o17;
    NvAsfObjN<80> o18;
    NvAsfObjN<44> o19;
    NvAsfObjN<48> o20;
    NvAsfObjN<40> o21;
    NvAsfObjN<212> o22;
    NvAsfObjN<60> o23;
    NvAsfObjN<60> o24;
    NvAsfObjN<44> o25;
    NvAsfObjN<68> o26;
    NvAsfObjN<44> o27;
    NvAsfObjN<44> o28;
    NvAsfObjN<44> o29;
    NvAsfObjN<48> o30;
    NvAsfObjN<48> o31;
    NvAsfObjN<48> o32;
    NvAsfObjN<40> o33;
    NvAsfObjN<44> o35;
    NvAsfObjN<40> od;
    int r = ReadObject(&h);
    if (NV_FAILED(r) || r == 1)
        return r;
    if (__builtin_expect(NvIsGuid(h.guid, asf_guid_0), 0))
        r = 0x80000018;
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_1), 0)) {
        data.h = h;
        r = DataObj(&data);
        if (NV_SUCCEEDED(r) && r != 1) {
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            __asm__ volatile ("");
            r = io->vt->f[34](io, &data);
            x1b8 = 0;
            x120 = 1;
            *st = 3;
        }
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_2), 0)) {
        o2.h = h;
        r = Obj2(&o2);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[39](io, &o2);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_3), 0)) {
        o3.h = h;
        r = Obj3(&o3);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[40](io, &o3);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_4), 0)) {
        o4.h = h;
        r = Obj4(&o4);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[41](io, &o4);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_5), 0)) {
        o5.h = h;
        r = Obj5(&o5);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[42](io, &o5);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_6), 0)) {
        ext.h = h;
        r = Obj6(&ext);
        if (NV_SUCCEEDED(r) && r != 1) {
            if (x10 != ext.pos)
                return 0x8000001d;
            r = io->vt->f[5](io, &ext);
            x11c = 1;
        }
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_7), 0)) {
        o7.h = h;
        r = Obj7(&o7);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[6](io, &o7);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_8), 0)) {
        o8.h = h;
        r = Obj8(&o8);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[7](io, &o8);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_9), 0)) {
        o9.h = h;
        r = Obj9(&o9);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[8](io, &o9);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_10), 0)) {
        o10.h = h;
        r = Obj10(&o10);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[9](io, &o10);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_11), 0)) {
        o11.h = h;
        r = Obj11(&o11);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[10](io, &o11);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_12), 0)) {
        o12.h = h;
        r = Obj12(&o12);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[11](io, &o12);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_13), 0)) {
        o13.h = h;
        r = Obj13(&o13);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[12](io, &o13);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_14), 0)) {
        o14.h = h;
        r = Obj14(&o14);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[13](io, &o14);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_15), 0)) {
        o15.h = h;
        r = Obj15(&o15);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[14](io, &o15);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_16), 0)) {
        o16.h = h;
        r = Obj16(&o16);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[16](io, &o16);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_17), 0)) {
        o17.h = h;
        r = Obj17(&o17);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[15](io, &o17);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_18), 0)) {
        o18.h = h;
        r = Obj18(&o18);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[17](io, &o18);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_19), 0)) {
        o19.h = h;
        r = Obj19(&o19);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[18](io, &o19);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_20), 0)) {
        o20.h = h;
        r = Obj20(&o20);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[19](io, &o20);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_21), 0)) {
        o21.h = h;
        r = Obj21(&o21);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[20](io, &o21);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_22), 0)) {
        o22.h = h;
        r = Obj22(&o22);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[21](io, &o22);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_23), 0)) {
        o23.h = h;
        r = Obj23(&o23);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[22](io, &o23);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_24), 0)) {
        o24.h = h;
        r = Obj24(&o24);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[23](io, &o24);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_25), 0)) {
        o25.h = h;
        r = Obj25(&o25);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[24](io, &o25);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_26), 0)) {
        o26.h = h;
        r = Obj26(&o26);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[25](io, &o26);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_27), 0)) {
        o27.h = h;
        r = Obj27(&o27);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[26](io, &o27);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_28), 0)) {
        o28.h = h;
        r = Obj28(&o28);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[27](io, &o28);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_29), 0)) {
        o29.h = h;
        r = Obj29(&o29);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[28](io, &o29);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_30), 0)) {
        o30.h = h;
        r = Obj30(&o30);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[29](io, &o30);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_31), 0)) {
        o31.h = h;
        r = Obj31(&o31);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[30](io, &o31);
    }
    else if (__builtin_expect(NvIsGuid(h.guid, asf_guid_32), 0)) {
        o32.h = h;
        r = Obj32(&o32);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[31](io, &o32);
    }
    else if (NvIsGuid(h.guid, asf_guid_33) || NvIsGuid(h.guid, asf_guid_34)) {
        o33.h = h;
        r = Obj33(&o33);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[32](io, &o33);
    }
    else if (NvIsGuid(h.guid, asf_guid_35)) {
        o35.h = h;
        r = Obj35(&o35);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[33](io, &o35);
    }
    else {
        od.h = h;
        r = Objd(&od);
        if (NV_SUCCEEDED(r) && r != 1)
            r = io->vt->f[43](io, &od);
    }
    return r;
}
