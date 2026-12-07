/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const CHBTraceInfo trace09090194 __asm__("d_09d7e6e0");
extern const char file09090194[] __asm__("s_09991830");
extern const char msgA09090194[] __asm__("s_09991858");
extern const char msgB09090194[] __asm__("s_09991864");

struct Y09090194 {
    void put(unsigned p, void *q) __asm__("FUN_0912bcc8");
    char m_pad0[324];
    int m_d324;
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
    int m_d364;
    int m_d368;
    int m_d372;
};

struct S09090194 {
    void f(unsigned p) __asm__("FUN_09090194");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09090194 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09090194::f(unsigned p)
{
    CHBTrace trace(&trace09090194);
    if (!sub().m_y)
        hbAssertFailed(145, file09090194);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d324 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d332 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d360 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d348 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d352 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d328 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d336 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d340 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d344 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d364 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d368 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d372 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09090194, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09090194, n, value(p));
    }
}

extern const CHBTraceInfo trace09094f64 __asm__("d_09d7e820");
extern const char file09094f64[] __asm__("s_09993ca8");
extern const char msgA09094f64[] __asm__("s_09993cd0");
extern const char msgB09094f64[] __asm__("s_09993cdc");

struct Y09094f64 {
    void put(unsigned p, void *q) __asm__("FUN_09135e34");
    char m_pad0[272];
    int m_d272;
    int m_d276;
    int m_d280;
    int m_d284;
    int m_d288;
    int m_d292;
    int m_d296;
    int m_d300;
    int m_d304;
    int m_d308;
    int m_d312;
    int m_d316;
    int m_d320;
};

struct S09094f64 {
    void f(unsigned p) __asm__("FUN_09094f64");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09094f64 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09094f64::f(unsigned p)
{
    CHBTrace trace(&trace09094f64);
    if (!sub().m_y)
        hbAssertFailed(160, file09094f64);
    switch (p) {
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d276 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d284 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d272 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d288 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d292 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d296 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d300 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d280 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d304 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d308 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d312 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d316 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d320 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09094f64, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09094f64, n, value(p));
    }
}

extern const CHBTraceInfo trace09099204 __asm__("d_09d7e8c0");
extern const char file09099204[] __asm__("s_09995930");
extern const char msgA09099204[] __asm__("s_09995944");
extern const char msgB09099204[] __asm__("s_09995950");

struct Y09099204 {
    void put(unsigned p, void *q) __asm__("FUN_0913dfd8");
    char m_pad0[124];
    struct N124 {
        char m_pad0[28];
        int m_28;
        int m_32;
        int m_36;
        int m_40;
        int m_44;
        int m_48;
    } m_n124;
};

struct S09099204 {
    void f(unsigned p) __asm__("FUN_09099204");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09099204 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09099204::f(unsigned p)
{
    CHBTrace trace(&trace09099204);
    if (!sub().m_y)
        hbAssertFailed(148, file09099204);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_28 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_32 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_36 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_40 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_44 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_n124.m_48 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09099204, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09099204, n, value(p));
    }
}

extern const CHBTraceInfo trace0909bd30 __asm__("d_09d7e960");
extern const char file0909bd30[] __asm__("s_09996ca4");
extern const char msgA0909bd30[] __asm__("s_09996cb8");
extern const char msgB0909bd30[] __asm__("s_09996cc4");

struct Y0909bd30 {
    void put(unsigned p, void *q) __asm__("FUN_09142c28");
    char m_pad0[328];
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
};

struct S0909bd30 {
    void f(unsigned p) __asm__("FUN_0909bd30");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0909bd30 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909bd30::f(unsigned p)
{
    CHBTrace trace(&trace0909bd30);
    if (!sub().m_y)
        hbAssertFailed(126, file0909bd30);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d328 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d332 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d336 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d340 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d344 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d352 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d348 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d360 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0909bd30, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0909bd30, n, value(p));
    }
}

extern const CHBTraceInfo trace0909dd38 __asm__("d_09d7ea00");
extern const char file0909dd38[] __asm__("s_09997aa4");
extern const char msgA0909dd38[] __asm__("s_09997abc");
extern const char msgB0909dd38[] __asm__("s_09997ac8");

struct Y0909dd38 {
    void put(unsigned p, void *q) __asm__("FUN_091481ac");
    char m_pad0[552];
    int m_d552;
    int m_d556;
    int m_d560;
    int m_d564;
    int m_d568;
    int m_d572;
    int m_d576;
    int m_d580;
    int m_d584;
    int m_d588;
    int m_d592;
    int m_d596;
    int m_d600;
    int m_d604;
    int m_d608;
    int m_d612;
    int m_d616;
    int m_d620;
    int m_d624;
    int m_d628;
    int m_d632;
    int m_d636;
    int m_d640;
    int m_d644;
    int m_d648;
    int m_d652;
    int m_d656;
    int m_d660;
    int m_d664;
    int m_d668;
    int m_d672;
    int m_d676;
    int m_d680;
    int m_d684;
    int m_d688;
    int m_d692;
    int m_d696;
    int m_d700;
    int m_d704;
    int m_d708;
    int m_d712;
    int m_d716;
    int m_d720;
    int m_d724;
    int m_d728;
};

struct S0909dd38 {
    void f(unsigned p) __asm__("FUN_0909dd38");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0909dd38 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0909dd38::f(unsigned p)
{
    CHBTrace trace(&trace0909dd38);
    if (!sub().m_y)
        hbAssertFailed(206, file0909dd38);
    switch (p) {
    case 0xc0000021:
        req(0xc0000021, sub().m_y->m_d684 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d568 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d552 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d572 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d576 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d580 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d556 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d560 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d584 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d588 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d592 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d564 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d596 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d600 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d604 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d612 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d616 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d620 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d624 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d628 == 2);
        break;
    case 0xc0000023:
        req(0xc0000023, sub().m_y->m_d692 == 2);
        break;
    case 0xc0000022:
        req(0xc0000022, sub().m_y->m_d688 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d640 == 2);
        break;
    case 0xc0000024:
        req(0xc0000024, sub().m_y->m_d696 == 2);
        break;
    case 0xc0000025:
        req(0xc0000025, sub().m_y->m_d700 == 2);
        break;
    case 0xc0000026:
        req(0xc0000026, sub().m_y->m_d704 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d632 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d636 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d644 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d648 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d608 == 2);
        break;
    case 0xc0000019:
        req(0xc0000019, sub().m_y->m_d652 == 2);
        break;
    case 0xc000001a:
        req(0xc000001a, sub().m_y->m_d656 == 2);
        break;
    case 0xc000001b:
        req(0xc000001b, sub().m_y->m_d660 == 2);
        break;
    case 0xc000001c:
        req(0xc000001c, sub().m_y->m_d664 == 2);
        break;
    case 0xc000001d:
        req(0xc000001d, sub().m_y->m_d668 == 2);
        break;
    case 0xc000001e:
        req(0xc000001e, sub().m_y->m_d672 == 2);
        break;
    case 0xc000001f:
        req(0xc000001f, sub().m_y->m_d676 == 2);
        break;
    case 0xc0000020:
        req(0xc0000020, sub().m_y->m_d680 == 2);
        break;
    case 0xc0000027:
        req(0xc0000027, sub().m_y->m_d708 == 2);
        break;
    case 0xc0000028:
        req(0xc0000028, sub().m_y->m_d712 == 2);
        break;
    case 0xc0000029:
        req(0xc0000029, sub().m_y->m_d716 == 2);
        break;
    case 0xc000002a:
        req(0xc000002a, sub().m_y->m_d720 == 2);
        break;
    case 0xc000002b:
        req(0xc000002b, sub().m_y->m_d724 == 2);
        break;
    case 0xc000002c:
        req(0xc000002c, sub().m_y->m_d728 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0909dd38, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0909dd38, n, value(p));
    }
}

extern const CHBTraceInfo trace090a4c54 __asm__("d_09d7eaa0");
extern const char file090a4c54[] __asm__("s_0999af04");
extern const char msgA090a4c54[] __asm__("s_0999af1c");
extern const char msgB090a4c54[] __asm__("s_0999af28");

struct Y090a4c54 {
    void put(unsigned p, void *q) __asm__("FUN_0914eaa8");
    char m_pad0[520];
    int m_d520;
    int m_d524;
    int m_d528;
    int m_d532;
    int m_d536;
    int m_d540;
    int m_d544;
    int m_d548;
    int m_d552;
    int m_d556;
    int m_d560;
    int m_d564;
    int m_d568;
    int m_d572;
    int m_d576;
    int m_d580;
    int m_d584;
    int m_d588;
    int m_d592;
    int m_d596;
    int m_d600;
    int m_d604;
    int m_d608;
    int m_d612;
    int m_d616;
    int m_d620;
    int m_d624;
    int m_d628;
    int m_d632;
    int m_d636;
    int m_d640;
    int m_d644;
    int m_d648;
    int m_d652;
    int m_d656;
    int m_d660;
    int m_d664;
};

struct S090a4c54 {
    void f(unsigned p) __asm__("FUN_090a4c54");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090a4c54 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090a4c54::f(unsigned p)
{
    CHBTrace trace(&trace090a4c54);
    if (!sub().m_y)
        hbAssertFailed(180, file090a4c54);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d520 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d524 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d552 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d548 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d528 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d532 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d536 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d540 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d544 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d556 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d560 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d564 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d568 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d572 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d576 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d580 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d584 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d588 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d592 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d596 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d600 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d604 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d608 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d612 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d616 == 2);
        break;
    case 0xc0000019:
        req(0xc0000019, sub().m_y->m_d620 == 2);
        break;
    case 0xc000001a:
        req(0xc000001a, sub().m_y->m_d624 == 2);
        break;
    case 0xc000001b:
        req(0xc000001b, sub().m_y->m_d628 == 2);
        break;
    case 0xc000001c:
        req(0xc000001c, sub().m_y->m_d632 == 2);
        break;
    case 0xc000001d:
        req(0xc000001d, sub().m_y->m_d636 == 2);
        break;
    case 0xc000001e:
        req(0xc000001e, sub().m_y->m_d640 == 2);
        break;
    case 0xc000001f:
        req(0xc000001f, sub().m_y->m_d644 == 2);
        break;
    case 0xc0000022:
        req(0xc0000022, sub().m_y->m_d656 == 2);
        break;
    case 0xc0000020:
        req(0xc0000020, sub().m_y->m_d648 == 2);
        break;
    case 0xc0000021:
        req(0xc0000021, sub().m_y->m_d652 == 2);
        break;
    case 0xc0000023:
        req(0xc0000023, sub().m_y->m_d660 == 2);
        break;
    case 0xc0000024:
        req(0xc0000024, sub().m_y->m_d664 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090a4c54, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090a4c54, n, value(p));
    }
}

extern const CHBTraceInfo trace090a9fd4 __asm__("d_09d7eb40");
extern const char file090a9fd4[] __asm__("s_0999d9c8");
extern const char msgA090a9fd4[] __asm__("s_0999d9e8");
extern const char msgB090a9fd4[] __asm__("s_0999d9f4");

struct Y090a9fd4 {
    void put(unsigned p, void *q) __asm__("FUN_09152670");
    char m_pad0[228];
    int m_d228;
    int m_d232;
    int m_d236;
    int m_d240;
    int m_d244;
    int m_d248;
    int m_d252;
    int m_d256;
    int m_d260;
    int m_d264;
    int m_d268;
    int m_d272;
    int m_d276;
    int m_d280;
    int m_d284;
    int m_d288;
    int m_d292;
    int m_d296;
    int m_d300;
    int m_d304;
};

struct S090a9fd4 {
    void f(unsigned p) __asm__("FUN_090a9fd4");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090a9fd4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090a9fd4::f(unsigned p)
{
    CHBTrace trace(&trace090a9fd4);
    if (!sub().m_y)
        hbAssertFailed(148, file090a9fd4);
    switch (p) {
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d264 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d240 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d248 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d288 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d260 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d280 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d276 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d244 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d284 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d268 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d228 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d232 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d236 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d272 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d252 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d256 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d292 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d296 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d300 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d304 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090a9fd4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090a9fd4, n, value(p));
    }
}

extern const CHBTraceInfo trace090ad188 __asm__("d_09d7ebe0");
extern const char file090ad188[] __asm__("s_0999f574");
extern const char msgA090ad188[] __asm__("s_0999f588");
extern const char msgB090ad188[] __asm__("s_0999f594");

struct Y090ad188 {
    void put(unsigned p, void *q) __asm__("FUN_091579a4");
    char m_pad0[456];
    int m_d456;
    int m_d460;
    int m_d464;
    int m_d468;
    int m_d472;
    int m_d476;
    int m_d480;
    int m_d484;
    int m_d488;
    int m_d492;
    int m_d496;
    int m_d500;
    int m_d504;
    int m_d508;
    int m_d512;
    int m_d516;
    int m_d520;
    int m_d524;
    int m_d528;
    int m_d532;
    int m_d536;
    int m_d540;
    int m_d544;
};

struct S090ad188 {
    void f(unsigned p) __asm__("FUN_090ad188");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ad188 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ad188::f(unsigned p)
{
    CHBTrace trace(&trace090ad188);
    if (!sub().m_y)
        hbAssertFailed(154, file090ad188);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d456 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d460 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d464 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d468 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d472 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d476 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d488 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d492 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d480 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d484 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d496 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d500 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d504 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d508 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d512 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d516 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d520 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d524 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d528 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d532 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d536 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d540 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d544 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ad188, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ad188, n, value(p));
    }
}

extern const CHBTraceInfo trace090b17dc __asm__("d_09d7ec80");
extern const char file090b17dc[] __asm__("s_099a0f9c");
extern const char msgA090b17dc[] __asm__("s_099a0fb0");
extern const char msgB090b17dc[] __asm__("s_099a0fbc");

struct Y090b17dc {
    void put(unsigned p, void *q) __asm__("FUN_0915b2a8");
    char m_pad0[212];
    int m_d212;
    int m_d216;
    int m_d220;
    int m_d224;
    int m_d228;
    int m_d232;
    int m_d236;
    int m_d240;
    int m_d244;
    int m_d248;
    int m_d252;
    int m_d256;
    int m_d260;
    int m_d264;
    int m_d268;
    int m_d272;
};

struct S090b17dc {
    void f(unsigned p) __asm__("FUN_090b17dc");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b17dc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b17dc::f(unsigned p)
{
    CHBTrace trace(&trace090b17dc);
    if (!sub().m_y)
        hbAssertFailed(143, file090b17dc);
    switch (p) {
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d264 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d272 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d268 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d232 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d236 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d240 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d244 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d248 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d252 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d256 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d224 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d216 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d212 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d220 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d260 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d228 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b17dc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b17dc, n, value(p));
    }
}

extern const CHBTraceInfo trace090b43b0 __asm__("d_09d7ed20");
extern const char file090b43b0[] __asm__("s_099a2774");
extern const char msgA090b43b0[] __asm__("s_099a2790");
extern const char msgB090b43b0[] __asm__("s_099a279c");

struct Y090b43b0 {
    void put(unsigned p, void *q) __asm__("FUN_0915e2b0");
    char m_pad0[220];
    int m_d220;
    int m_d224;
    int m_d228;
    int m_d232;
    int m_d236;
    int m_d240;
    int m_d244;
    int m_d248;
    int m_d252;
    int m_d256;
    int m_d260;
    int m_d264;
    int m_d268;
    int m_d272;
    int m_d276;
    int m_d280;
};

struct S090b43b0 {
    void f(unsigned p) __asm__("FUN_090b43b0");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b43b0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b43b0::f(unsigned p)
{
    CHBTrace trace(&trace090b43b0);
    if (!sub().m_y)
        hbAssertFailed(150, file090b43b0);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d220 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d224 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d228 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d232 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d236 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d240 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d244 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d248 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d252 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d256 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d260 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d264 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d268 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d272 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d276 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d280 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b43b0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b43b0, n, value(p));
    }
}

extern const CHBTraceInfo trace090b73d4 __asm__("d_09d7edc0");
extern const char file090b73d4[] __asm__("s_099a407c");
extern const char msgA090b73d4[] __asm__("s_099a4094");
extern const char msgB090b73d4[] __asm__("s_099a40a0");

struct Y090b73d4 {
    void put(unsigned p, void *q) __asm__("FUN_09162360");
    char m_pad0[288];
    int m_d288;
    int m_d292;
    int m_d296;
    int m_d300;
    int m_d304;
    int m_d308;
    int m_d312;
    int m_d316;
    int m_d320;
    int m_d324;
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
    int m_d364;
    int m_d368;
    int m_d372;
    int m_d376;
    int m_d380;
    int m_d384;
};

struct S090b73d4 {
    void f(unsigned p) __asm__("FUN_090b73d4");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090b73d4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090b73d4::f(unsigned p)
{
    CHBTrace trace(&trace090b73d4);
    if (!sub().m_y)
        hbAssertFailed(139, file090b73d4);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d288 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d320 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d292 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d296 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d324 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d328 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d300 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d304 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d308 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d312 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d332 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d336 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d316 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d340 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d344 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d348 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d352 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d360 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d364 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d368 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d372 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d376 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d380 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d384 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090b73d4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090b73d4, n, value(p));
    }
}

extern const CHBTraceInfo trace090ba178 __asm__("d_09d7ee60");
extern const char file090ba178[] __asm__("s_099a5588");
extern const char msgA090ba178[] __asm__("s_099a55a8");
extern const char msgB090ba178[] __asm__("s_099a55b4");

struct Y090ba178 {
    void put(unsigned p, void *q) __asm__("FUN_0916505c");
    char m_pad0[284];
    int m_d284;
    int m_d288;
    int m_d292;
    int m_d296;
    int m_d300;
    int m_d304;
    int m_d308;
    int m_d312;
    int m_d316;
    int m_d320;
    int m_d324;
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
    int m_d364;
};

struct S090ba178 {
    void f(unsigned p) __asm__("FUN_090ba178");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ba178 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ba178::f(unsigned p)
{
    CHBTrace trace(&trace090ba178);
    if (!sub().m_y)
        hbAssertFailed(149, file090ba178);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d284 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d288 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d292 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d296 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d300 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d304 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d344 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d348 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d352 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d360 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d364 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d308 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d312 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d316 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d320 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d324 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d328 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d332 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d336 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d340 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ba178, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ba178, n, value(p));
    }
}

extern const CHBTraceInfo trace090bd3c4 __asm__("d_09d7ef00");
extern const char file090bd3c4[] __asm__("s_099a72dc");
extern const char msgA090bd3c4[] __asm__("s_099a7304");
extern const char msgB090bd3c4[] __asm__("s_099a7310");

struct Y090bd3c4 {
    void put(unsigned p, void *q) __asm__("FUN_0916a4e4");
    char m_pad0[484];
    int m_d484;
    int m_d488;
    int m_d492;
    int m_d496;
    int m_d500;
    int m_d504;
    int m_d508;
    int m_d512;
    int m_d516;
    int m_d520;
    int m_d524;
    int m_d528;
    int m_d532;
    int m_d536;
    int m_d540;
    int m_d544;
    int m_d548;
    int m_d552;
    int m_d556;
    int m_d560;
    int m_d564;
    int m_d568;
};

struct S090bd3c4 {
    void f(unsigned p) __asm__("FUN_090bd3c4");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090bd3c4 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090bd3c4::f(unsigned p)
{
    CHBTrace trace(&trace090bd3c4);
    if (!sub().m_y)
        hbAssertFailed(153, file090bd3c4);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d484 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d488 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d492 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d496 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d500 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d504 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d508 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d512 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d516 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d520 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d524 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d528 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d532 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d536 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d540 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d560 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d564 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d544 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d568 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d548 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d552 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d556 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090bd3c4, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090bd3c4, n, value(p));
    }
}

extern const CHBTraceInfo trace090c12f0 __asm__("d_09d7efa0");
extern const char file090c12f0[] __asm__("s_099a8bb0");
extern const char msgA090c12f0[] __asm__("s_099a8bdc");
extern const char msgB090c12f0[] __asm__("s_099a8be8");

struct Y090c12f0 {
    void put(unsigned p, void *q) __asm__("FUN_091720d0");
    char m_pad0[124];
    struct N124 {
        char m_pad0[40];
        int m_40;
        int m_44;
        int m_48;
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
};

struct S090c12f0 {
    void f(unsigned p) __asm__("FUN_090c12f0");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c12f0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c12f0::f(unsigned p)
{
    CHBTrace trace(&trace090c12f0);
    if (!sub().m_y)
        hbAssertFailed(138, file090c12f0);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_40 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_44 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_48 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d188 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_n124.m_60 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c12f0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c12f0, n, value(p));
    }
}

extern const CHBTraceInfo trace090c3e9c __asm__("d_09d7f040");
extern const char file090c3e9c[] __asm__("s_099a9d4c");
extern const char msgA090c3e9c[] __asm__("s_099a9d68");
extern const char msgB090c3e9c[] __asm__("s_099a9d74");

struct Y090c3e9c {
    void put(unsigned p, void *q) __asm__("FUN_09175630");
    char m_pad0[124];
    struct N124 {
        char m_pad0[52];
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
    int m_d192;
    int m_d196;
    int m_d200;
    int m_d204;
    int m_d208;
    int m_d212;
    int m_d216;
    int m_d220;
    int m_d224;
};

struct S090c3e9c {
    void f(unsigned p) __asm__("FUN_090c3e9c");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090c3e9c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090c3e9c::f(unsigned p)
{
    CHBTrace trace(&trace090c3e9c);
    if (!sub().m_y)
        hbAssertFailed(123, file090c3e9c);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d188 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d192 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d196 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d200 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d204 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d208 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d212 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d216 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d220 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d224 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090c3e9c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090c3e9c, n, value(p));
    }
}

extern const CHBTraceInfo trace090ccb08 __asm__("d_09d7f2c0");
extern const char file090ccb08[] __asm__("s_099adcf4");
extern const char msgA090ccb08[] __asm__("s_099add04");
extern const char msgB090ccb08[] __asm__("s_099add10");

struct Y090ccb08 {
    void put(unsigned p, void *q) __asm__("FUN_09185508");
    char m_pad0[496];
    int m_d496;
    int m_d500;
    int m_d504;
    int m_d508;
    int m_d512;
    int m_d516;
    int m_d520;
    int m_d524;
    int m_d528;
    int m_d532;
    int m_d536;
    int m_d540;
    int m_d544;
    int m_d548;
    int m_d552;
    int m_d556;
    int m_d560;
    int m_d564;
    int m_d568;
    int m_d572;
    int m_d576;
    int m_d580;
    int m_d584;
    int m_d588;
    int m_d592;
    int m_d596;
};

struct S090ccb08 {
    void f(unsigned p) __asm__("FUN_090ccb08");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ccb08 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ccb08::f(unsigned p)
{
    CHBTrace trace(&trace090ccb08);
    if (!sub().m_y)
        hbAssertFailed(182, file090ccb08);
    switch (p) {
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d524 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d536 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d512 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d496 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d504 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d520 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d532 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d508 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d528 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d560 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d500 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d564 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d568 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d516 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d540 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d572 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d544 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d548 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d576 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d552 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d556 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d580 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d584 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d588 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d592 == 2);
        break;
    case 0xc0000019:
        req(0xc0000019, sub().m_y->m_d596 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ccb08, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ccb08, n, value(p));
    }
}

extern const CHBTraceInfo trace090d2124 __asm__("d_09d7f360");
extern const char file090d2124[] __asm__("s_099afe88");
extern const char msgA090d2124[] __asm__("s_099afea0");
extern const char msgB090d2124[] __asm__("s_099afeac");

struct Y090d2124 {
    void put(unsigned p, void *q) __asm__("FUN_09191014");
    char m_pad0[388];
    int m_d388;
    int m_d392;
    int m_d396;
    int m_d400;
    int m_d404;
    int m_d408;
    int m_d412;
    int m_d416;
    int m_d420;
    int m_d424;
    int m_d428;
    int m_d432;
    int m_d436;
    int m_d440;
    int m_d444;
    int m_d448;
    int m_d452;
    int m_d456;
};

struct S090d2124 {
    void f(unsigned p) __asm__("FUN_090d2124");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090d2124 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d2124::f(unsigned p)
{
    CHBTrace trace(&trace090d2124);
    if (!sub().m_y)
        hbAssertFailed(155, file090d2124);
    switch (p) {
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d400 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d392 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d408 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d388 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d404 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d396 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d412 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d416 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d420 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d424 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d428 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d432 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d436 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d440 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d444 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d448 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d452 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d456 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090d2124, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090d2124, n, value(p));
    }
}

extern const CHBTraceInfo trace090d7890 __asm__("d_09d7f4a0");
extern const char file090d7890[] __asm__("s_099b22c8");
extern const char msgA090d7890[] __asm__("s_099b22f4");
extern const char msgB090d7890[] __asm__("s_099b2300");

struct Y090d7890 {
    void put(unsigned p, void *q) __asm__("FUN_087110f4");
    char m_pad0[1636];
    int m_d1636;
    int m_d1640;
    int m_d1644;
    int m_d1648;
    int m_d1652;
    int m_d1656;
    int m_d1660;
    int m_d1664;
    int m_d1668;
    int m_d1672;
    int m_d1676;
    int m_d1680;
    int m_d1684;
    int m_d1688;
    int m_d1692;
    int m_d1696;
    int m_d1700;
    int m_d1704;
    int m_d1708;
    int m_d1712;
    int m_d1716;
    int m_d1720;
    int m_d1724;
    int m_d1728;
    int m_d1732;
    int m_d1736;
    int m_d1740;
    int m_d1744;
    int m_d1748;
    int m_d1752;
    int m_d1756;
    int m_d1760;
    int m_d1764;
    int m_d1768;
    int m_d1772;
    int m_d1776;
    int m_d1780;
    int m_d1784;
    int m_d1788;
    int m_d1792;
    int m_d1796;
    int m_d1800;
    int m_d1804;
    int m_d1808;
    int m_d1812;
    int m_d1816;
    int m_d1820;
    int m_d1824;
    int m_d1828;
    int m_d1832;
    int m_d1836;
    int m_d1840;
    int m_d1844;
    int m_d1848;
    int m_d1852;
    int m_d1856;
    int m_d1860;
    int m_d1864;
    int m_d1868;
};

struct S090d7890 {
    void f(unsigned p) __asm__("FUN_090d7890");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090d7890 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090d7890::f(unsigned p)
{
    CHBTrace trace(&trace090d7890);
    if (!sub().m_y)
        hbAssertFailed(312, file090d7890);
    switch (p) {
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d1704 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d1700 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d1696 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d1692 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d1716 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d1712 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d1708 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d1724 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d1652 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d1684 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d1636 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d1664 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d1656 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d1720 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d1648 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d1660 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d1680 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d1668 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d1640 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d1676 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d1644 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d1672 == 2);
        break;
    case 0xc000001f:
        req(0xc000001f, sub().m_y->m_d1760 == 2);
        break;
    case 0xc0000020:
        req(0xc0000020, sub().m_y->m_d1764 == 2);
        break;
    case 0xc0000021:
        req(0xc0000021, sub().m_y->m_d1768 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d1732 == 2);
        break;
    case 0xc000001d:
        req(0xc000001d, sub().m_y->m_d1752 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d1728 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d1688 == 2);
        break;
    case 0xc0000019:
        req(0xc0000019, sub().m_y->m_d1736 == 2);
        break;
    case 0xc000001a:
        req(0xc000001a, sub().m_y->m_d1740 == 2);
        break;
    case 0xc000001b:
        req(0xc000001b, sub().m_y->m_d1744 == 2);
        break;
    case 0xc000001c:
        req(0xc000001c, sub().m_y->m_d1748 == 2);
        break;
    case 0xc000001e:
        req(0xc000001e, sub().m_y->m_d1756 == 2);
        break;
    case 0xc0000022:
        req(0xc0000022, sub().m_y->m_d1772 == 2);
        break;
    case 0xc0000023:
        req(0xc0000023, sub().m_y->m_d1776 == 2);
        break;
    case 0xc0000024:
        req(0xc0000024, sub().m_y->m_d1780 == 2);
        break;
    case 0xc0000025:
        req(0xc0000025, sub().m_y->m_d1784 == 2);
        break;
    case 0xc0000026:
        req(0xc0000026, sub().m_y->m_d1788 == 2);
        break;
    case 0xc0000027:
        req(0xc0000027, sub().m_y->m_d1792 == 2);
        break;
    case 0xc0000028:
        req(0xc0000028, sub().m_y->m_d1796 == 2);
        break;
    case 0xc0000029:
        req(0xc0000029, sub().m_y->m_d1800 == 2);
        break;
    case 0xc000002a:
        req(0xc000002a, sub().m_y->m_d1804 == 2);
        break;
    case 0xc000002b:
        req(0xc000002b, sub().m_y->m_d1808 == 2);
        break;
    case 0xc000002c:
        req(0xc000002c, sub().m_y->m_d1812 == 2);
        break;
    case 0xc000002d:
        req(0xc000002d, sub().m_y->m_d1816 == 2);
        break;
    case 0xc000002e:
        req(0xc000002e, sub().m_y->m_d1820 == 2);
        break;
    case 0xc000002f:
        req(0xc000002f, sub().m_y->m_d1824 == 2);
        break;
    case 0xc0000030:
        req(0xc0000030, sub().m_y->m_d1828 == 2);
        break;
    case 0xc0000031:
        req(0xc0000031, sub().m_y->m_d1832 == 2);
        break;
    case 0xc0000032:
        req(0xc0000032, sub().m_y->m_d1836 == 2);
        break;
    case 0xc0000033:
        req(0xc0000033, sub().m_y->m_d1840 == 2);
        break;
    case 0xc0000034:
        req(0xc0000034, sub().m_y->m_d1844 == 2);
        break;
    case 0xc0000035:
        req(0xc0000035, sub().m_y->m_d1848 == 2);
        break;
    case 0xc0000036:
        req(0xc0000036, sub().m_y->m_d1852 == 2);
        break;
    case 0xc0000037:
        req(0xc0000037, sub().m_y->m_d1856 == 2);
        break;
    case 0xc0000038:
        req(0xc0000038, sub().m_y->m_d1860 == 2);
        break;
    case 0xc0000039:
        req(0xc0000039, sub().m_y->m_d1864 == 2);
        break;
    case 0xc000003a:
        req(0xc000003a, sub().m_y->m_d1868 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090d7890, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090d7890, n, value(p));
    }
}

extern const CHBTraceInfo trace090ef278 __asm__("d_09d7f7c0");
extern const char file090ef278[] __asm__("s_099bbe34");
extern const char msgA090ef278[] __asm__("s_099bbe64");
extern const char msgB090ef278[] __asm__("s_099bbe70");

struct Y090ef278 {
    void put(unsigned p, void *q) __asm__("FUN_091a0238");
    char m_pad0[124];
    struct N124 {
        char m_pad0[52];
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
    int m_d192;
    int m_d196;
    int m_d200;
    int m_d204;
    int m_d208;
    int m_d212;
};

struct S090ef278 {
    void f(unsigned p) __asm__("FUN_090ef278");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ef278 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ef278::f(unsigned p)
{
    CHBTrace trace(&trace090ef278);
    if (!sub().m_y)
        hbAssertFailed(152, file090ef278);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d188 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d192 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d196 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d200 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d204 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d208 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d212 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ef278, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ef278, n, value(p));
    }
}

extern const CHBTraceInfo trace090f23dc __asm__("d_09d7f860");
extern const char file090f23dc[] __asm__("s_099bd760");
extern const char msgA090f23dc[] __asm__("s_099bd778");
extern const char msgB090f23dc[] __asm__("s_099bd784");

struct Y090f23dc {
    void put(unsigned p, void *q) __asm__("FUN_0871b868");
    char m_pad0[316];
    int m_d316;
    int m_d320;
    int m_d324;
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
};

struct S090f23dc {
    void f(unsigned p) __asm__("FUN_090f23dc");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f23dc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f23dc::f(unsigned p)
{
    CHBTrace trace(&trace090f23dc);
    if (!sub().m_y)
        hbAssertFailed(131, file090f23dc);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d316 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d320 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d360 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d324 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d352 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d348 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d328 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d332 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d336 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d340 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d344 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f23dc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f23dc, n, value(p));
    }
}

extern const CHBTraceInfo trace090f4a24 __asm__("d_09d7f900");
extern const char file090f4a24[] __asm__("s_099be644");
extern const char msgA090f4a24[] __asm__("s_099be654");
extern const char msgB090f4a24[] __asm__("s_099be660");

struct Y090f4a24 {
    void put(unsigned p, void *q) __asm__("FUN_091a8168");
    char m_pad0[196];
    int m_d196;
    int m_d200;
    int m_d204;
    int m_d208;
    int m_d212;
    int m_d216;
    int m_d220;
};

struct S090f4a24 {
    void f(unsigned p) __asm__("FUN_090f4a24");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f4a24 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f4a24::f(unsigned p)
{
    CHBTrace trace(&trace090f4a24);
    if (!sub().m_y)
        hbAssertFailed(145, file090f4a24);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d196 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d200 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d204 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d208 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d212 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d216 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d220 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f4a24, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f4a24, n, value(p));
    }
}

extern const CHBTraceInfo trace090f7c9c __asm__("d_09d7f9a0");
extern const char file090f7c9c[] __asm__("s_099bfa28");
extern const char msgA090f7c9c[] __asm__("s_099bfa38");
extern const char msgB090f7c9c[] __asm__("s_099bfa44");

struct Y090f7c9c {
    void put(unsigned p, void *q) __asm__("FUN_091acec4");
    char m_pad0[316];
    int m_d316;
    int m_d320;
    int m_d324;
    int m_d328;
    int m_d332;
    int m_d336;
    int m_d340;
    int m_d344;
    int m_d348;
    int m_d352;
    int m_d356;
    int m_d360;
    int m_d364;
    int m_d368;
    int m_d372;
    int m_d376;
    int m_d380;
    int m_d384;
    int m_d388;
    int m_d392;
    int m_d396;
    int m_d400;
    int m_d404;
    int m_d408;
};

struct S090f7c9c {
    void f(unsigned p) __asm__("FUN_090f7c9c");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090f7c9c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090f7c9c::f(unsigned p)
{
    CHBTrace trace(&trace090f7c9c);
    if (!sub().m_y)
        hbAssertFailed(187, file090f7c9c);
    switch (p) {
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d352 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d316 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d320 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d324 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d328 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d332 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d356 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d336 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d340 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d344 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d348 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d360 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d372 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d376 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d364 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d368 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d380 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d384 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d388 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d392 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d396 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d400 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d404 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d408 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090f7c9c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090f7c9c, n, value(p));
    }
}

extern const CHBTraceInfo trace090ff3fc __asm__("d_09d7fae0");
extern const char file090ff3fc[] __asm__("s_099c2944");
extern const char msgA090ff3fc[] __asm__("s_099c2958");
extern const char msgB090ff3fc[] __asm__("s_099c2964");

struct Y090ff3fc {
    void put(unsigned p, void *q) __asm__("FUN_0871de78");
    char m_pad0[124];
    struct N124 {
        char m_pad0[28];
        int m_28;
        int m_32;
        int m_36;
        int m_40;
        int m_44;
        int m_48;
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
    int m_d192;
    int m_d196;
    int m_d200;
};

struct S090ff3fc {
    void f(unsigned p) __asm__("FUN_090ff3fc");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y090ff3fc *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S090ff3fc::f(unsigned p)
{
    CHBTrace trace(&trace090ff3fc);
    if (!sub().m_y)
        hbAssertFailed(131, file090ff3fc);
    switch (p) {
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d196 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_28 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_32 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_36 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_40 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_44 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_n124.m_48 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d188 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d192 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d200 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA090ff3fc, n, value(p));
    } else {
        int n = name();
        trace.info(msgB090ff3fc, n, value(p));
    }
}

extern const CHBTraceInfo trace09105a4c __asm__("d_09d7fcc0");
extern const char file09105a4c[] __asm__("s_099c5adc");
extern const char msgA09105a4c[] __asm__("s_099c5af4");
extern const char msgB09105a4c[] __asm__("s_099c5b00");

struct Y09105a4c {
    void put(unsigned p, void *q) __asm__("FUN_08726a28");
    char m_pad0[124];
    struct N124 {
        char m_pad0[44];
        int m_44;
        int m_48;
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
};

struct S09105a4c {
    void f(unsigned p) __asm__("FUN_09105a4c");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09105a4c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09105a4c::f(unsigned p)
{
    CHBTrace trace(&trace09105a4c);
    if (!sub().m_y)
        hbAssertFailed(128, file09105a4c);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_44 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_48 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d188 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09105a4c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09105a4c, n, value(p));
    }
}

extern const CHBTraceInfo trace09107b50 __asm__("d_09d7fd60");
extern const char file09107b50[] __asm__("s_099c68f8");
extern const char msgA09107b50[] __asm__("s_099c6924");
extern const char msgB09107b50[] __asm__("s_099c6930");

struct Y09107b50 {
    void put(unsigned p, void *q) __asm__("FUN_0872bb5c");
    char m_pad0[256];
    int m_d256;
    int m_d260;
    int m_d264;
    int m_d268;
    int m_d272;
    int m_d276;
    int m_d280;
    int m_d284;
    int m_d288;
    int m_d292;
    int m_d296;
    int m_d300;
    int m_d304;
};

struct S09107b50 {
    void f(unsigned p) __asm__("FUN_09107b50");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09107b50 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09107b50::f(unsigned p)
{
    CHBTrace trace(&trace09107b50);
    if (!sub().m_y)
        hbAssertFailed(182, file09107b50);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d256 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d260 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d264 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d276 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d268 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d272 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d280 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d284 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d288 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d300 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d292 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d296 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d304 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09107b50, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09107b50, n, value(p));
    }
}

extern const CHBTraceInfo trace0910c960 __asm__("d_09d7fe00");
extern const char file0910c960[] __asm__("s_099c8f24");
extern const char msgA0910c960[] __asm__("s_099c8f38");
extern const char msgB0910c960[] __asm__("s_099c8f44");

struct Y0910c960 {
    void put(unsigned p, void *q) __asm__("FUN_08731964");
    char m_pad0[420];
    int m_d420;
    int m_d424;
    int m_d428;
    int m_d432;
    int m_d436;
    int m_d440;
    int m_d444;
    int m_d448;
    int m_d452;
    int m_d456;
    int m_d460;
    int m_d464;
    int m_d468;
    int m_d472;
    int m_d476;
    int m_d480;
    int m_d484;
    int m_d488;
    int m_d492;
    int m_d496;
    int m_d500;
};

struct S0910c960 {
    void f(unsigned p) __asm__("FUN_0910c960");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0910c960 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0910c960::f(unsigned p)
{
    CHBTrace trace(&trace0910c960);
    if (!sub().m_y)
        hbAssertFailed(185, file0910c960);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d420 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d456 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d480 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d424 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d460 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d428 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d436 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d464 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d468 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d448 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d452 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d432 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d440 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d444 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d476 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d472 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d484 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d488 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d492 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d496 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d500 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0910c960, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0910c960, n, value(p));
    }
}

extern const CHBTraceInfo trace09112638 __asm__("d_09d7fea0");
extern const char file09112638[] __asm__("s_099cb4cc");
extern const char msgA09112638[] __asm__("s_099cb4e0");
extern const char msgB09112638[] __asm__("s_099cb4ec");

struct Y09112638 {
    void put(unsigned p, void *q) __asm__("FUN_091b8e18");
    char m_pad0[124];
    struct N124 {
        char m_pad0[48];
        int m_48;
        int m_52;
        int m_56;
        int m_60;
    } m_n124;
    int m_d188;
    int m_d192;
};

struct S09112638 {
    void f(unsigned p) __asm__("FUN_09112638");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09112638 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09112638::f(unsigned p)
{
    CHBTrace trace(&trace09112638);
    if (!sub().m_y)
        hbAssertFailed(126, file09112638);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_48 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_56 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_52 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d188 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d192 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09112638, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09112638, n, value(p));
    }
}

extern const CHBTraceInfo trace091145b0 __asm__("d_09d7ff40");
extern const char file091145b0[] __asm__("s_099cc09c");
extern const char msgA091145b0[] __asm__("s_099cc0ac");
extern const char msgB091145b0[] __asm__("s_099cc0b8");

struct Y091145b0 {
    void put(unsigned p, void *q) __asm__("FUN_08737bf4");
    char m_pad0[124];
    struct N124 {
        char m_pad0[60];
        int m_60;
    } m_n124;
    int m_d188;
    int m_d192;
    int m_d196;
    int m_d200;
    int m_d204;
    int m_d208;
    int m_d212;
    int m_d216;
    int m_d220;
    int m_d224;
    int m_d228;
    int m_d232;
    int m_d236;
};

struct S091145b0 {
    void f(unsigned p) __asm__("FUN_091145b0");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y091145b0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091145b0::f(unsigned p)
{
    CHBTrace trace(&trace091145b0);
    if (!sub().m_y)
        hbAssertFailed(144, file091145b0);
    switch (p) {
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d236 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d188 == 2);
        break;
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_60 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d200 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d196 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d192 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d204 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d208 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d212 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d216 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d220 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d224 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d228 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d232 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA091145b0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB091145b0, n, value(p));
    }
}

extern const CHBTraceInfo trace091172d0 __asm__("d_09d7ffe0");
extern const char file091172d0[] __asm__("s_099cd268");
extern const char msgA091172d0[] __asm__("s_099cd284");
extern const char msgB091172d0[] __asm__("s_099cd290");

struct Y091172d0 {
    void put(unsigned p, void *q) __asm__("FUN_091bdbb8");
    char m_pad0[64];
    struct N64 {
        char m_pad0[48];
        int m_48;
        int m_52;
        int m_56;
        int m_60;
    } m_n64;
};

struct S091172d0 {
    void f(unsigned p) __asm__("FUN_091172d0");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y091172d0 *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S091172d0::f(unsigned p)
{
    CHBTrace trace(&trace091172d0);
    if (!sub().m_y)
        hbAssertFailed(119, file091172d0);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n64.m_48 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n64.m_52 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n64.m_56 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n64.m_60 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA091172d0, n, value(p));
    } else {
        int n = name();
        trace.info(msgB091172d0, n, value(p));
    }
}

extern const CHBTraceInfo trace09118a5c __asm__("d_09d80080");
extern const char file09118a5c[] __asm__("s_099cdd18");
extern const char msgA09118a5c[] __asm__("s_099cdd40");
extern const char msgB09118a5c[] __asm__("s_099cdd4c");

struct Y09118a5c {
    void put(unsigned p, void *q) __asm__("FUN_091c0f94");
    char m_pad0[480];
    int m_d480;
    int m_d484;
    int m_d488;
    int m_d492;
    int m_d496;
    int m_d500;
    int m_d504;
    int m_d508;
    int m_d512;
    int m_d516;
    int m_d520;
    int m_d524;
    int m_d528;
    int m_d532;
    int m_d536;
    int m_d540;
    int m_d544;
    int m_d548;
    int m_d552;
    int m_d556;
    int m_d560;
    int m_d564;
    int m_d568;
    int m_d572;
    int m_d576;
    int m_d580;
};

struct S09118a5c {
    void f(unsigned p) __asm__("FUN_09118a5c");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y09118a5c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S09118a5c::f(unsigned p)
{
    CHBTrace trace(&trace09118a5c);
    if (!sub().m_y)
        hbAssertFailed(166, file09118a5c);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_d480 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_d484 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_d488 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_d492 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_d496 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_d500 == 2);
        break;
    case 0xc0000013:
        req(0xc0000013, sub().m_y->m_d556 == 2);
        break;
    case 0xc0000011:
        req(0xc0000011, sub().m_y->m_d548 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_d504 == 2);
        break;
    case 0xc0000012:
        req(0xc0000012, sub().m_y->m_d552 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_d508 == 2);
        break;
    case 0xc0000008:
        req(0xc0000008, sub().m_y->m_d512 == 2);
        break;
    case 0xc000000c:
        req(0xc000000c, sub().m_y->m_d528 == 2);
        break;
    case 0xc0000009:
        req(0xc0000009, sub().m_y->m_d516 == 2);
        break;
    case 0xc000000a:
        req(0xc000000a, sub().m_y->m_d520 == 2);
        break;
    case 0xc000000b:
        req(0xc000000b, sub().m_y->m_d524 == 2);
        break;
    case 0xc000000d:
        req(0xc000000d, sub().m_y->m_d532 == 2);
        break;
    case 0xc000000f:
        req(0xc000000f, sub().m_y->m_d540 == 2);
        break;
    case 0xc0000010:
        req(0xc0000010, sub().m_y->m_d544 == 2);
        break;
    case 0xc000000e:
        req(0xc000000e, sub().m_y->m_d536 == 2);
        break;
    case 0xc0000014:
        req(0xc0000014, sub().m_y->m_d560 == 2);
        break;
    case 0xc0000015:
        req(0xc0000015, sub().m_y->m_d564 == 2);
        break;
    case 0xc0000016:
        req(0xc0000016, sub().m_y->m_d568 == 2);
        break;
    case 0xc0000017:
        req(0xc0000017, sub().m_y->m_d572 == 2);
        break;
    case 0xc0000018:
        req(0xc0000018, sub().m_y->m_d576 == 2);
        break;
    case 0xc0000019:
        req(0xc0000019, sub().m_y->m_d580 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA09118a5c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB09118a5c, n, value(p));
    }
}

extern const CHBTraceInfo trace0911d43c __asm__("d_09d80120");
extern const char file0911d43c[] __asm__("s_099cfa14");
extern const char msgA0911d43c[] __asm__("s_099cfa2c");
extern const char msgB0911d43c[] __asm__("s_099cfa38");

struct Y0911d43c {
    void put(unsigned p, void *q) __asm__("FUN_091c47e4");
    char m_pad0[124];
    struct N124 {
        char m_pad0[8];
        int m_8;
        int m_12;
        int m_16;
        int m_20;
        int m_24;
        int m_28;
        int m_32;
        int m_36;
    } m_n124;
};

struct S0911d43c {
    void f(unsigned p) __asm__("FUN_0911d43c");
    int test(unsigned p, int z) __asm__("FUN_086fd088");
    void req(unsigned p, int z) __asm__("FUN_086fd020");
    int name() __asm__("FUN_086fcfd8");
    int value(unsigned p) __asm__("FUN_086fd0ec");
    struct Sub { char m_pad[56]; Y0911d43c *m_y; };
    Sub &sub() { return *(Sub *)((char *)this + 124); }
};

void S0911d43c::f(unsigned p)
{
    CHBTrace trace(&trace0911d43c);
    if (!sub().m_y)
        hbAssertFailed(144, file0911d43c);
    switch (p) {
    case 0xc0000000:
        req(0xc0000000, sub().m_y->m_n124.m_8 == 2);
        break;
    case 0xc0000001:
        req(0xc0000001, sub().m_y->m_n124.m_12 == 2);
        break;
    case 0xc0000002:
        req(0xc0000002, sub().m_y->m_n124.m_16 == 2);
        break;
    case 0xc0000003:
        req(0xc0000003, sub().m_y->m_n124.m_20 == 2);
        break;
    case 0xc0000004:
        req(0xc0000004, sub().m_y->m_n124.m_24 == 2);
        break;
    case 0xc0000005:
        req(0xc0000005, sub().m_y->m_n124.m_28 == 2);
        break;
    case 0xc0000006:
        req(0xc0000006, sub().m_y->m_n124.m_32 == 2);
        break;
    case 0xc0000007:
        req(0xc0000007, sub().m_y->m_n124.m_36 == 2);
        break;
    }
    if (!test(p, 1)) {
        sub().m_y->put(p, (char *)this + 148);
        int n = name();
        trace.info(msgA0911d43c, n, value(p));
    } else {
        int n = name();
        trace.info(msgB0911d43c, n, value(p));
    }
}

