/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"
#include "CHBString.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbErrorMsg(int line, const char *file, const char *msg) __asm__("FUN_0807eebc");
int lockStatus(char *lock) __asm__("FUN_086fb6d4");
void unlockStatus(char *lock) __asm__("FUN_086fb854");
extern char saLock __asm__("d_09cf5e04");

struct SaObj {
    char m_pad[0x118];
    int m_118;
};

struct SaHdr {
    int m_a;
    int m_type;
};

struct SaMsg {
    char m_pad[20];
    SaHdr m_hdr;
    int m_arg;
};

struct SaBase {
    int name() __asm__("FUN_086fcfd8");
    int value(int a) __asm__("FUN_086fd0ec");
    int other(int a) __asm__("FUN_086fd0d4");
    SaObj *obj() __asm__("FUN_086fd076");
    int post(int code, CHBString *s, int v) __asm__("FUN_086fe5dc");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11(int a);
};

extern const CHBTraceInfo t090519ec __asm__("d_09d7dd64");
extern const char file090519ec[] __asm__("s_09985e18");
extern const char m090519ec_1[] __asm__("s_099860fc");
extern const char m090519ec_2[] __asm__("s_09986134");
extern const char m090519ec_3[] __asm__("s_09986168");
extern const char m090519ec_4[] __asm__("s_09986194");
extern const char m090519ec_5[] __asm__("s_099861b4");
extern const char m090519ec_6[] __asm__("s_099861d8");
extern const char m090519ec_7[] __asm__("s_09986208");
extern const char m090519ec_8[] __asm__("s_09986230");
extern const char m090519ec_9[] __asm__("s_09986254");
extern const char m090519ec_10[] __asm__("s_0998627c");
extern const char m090519ec_11[] __asm__("s_099862a8");
extern const char m090519ec_12[] __asm__("s_099862d8");
extern const char m090519ec_13[] __asm__("s_099862f8");
extern const char m090519ec_14[] __asm__("s_09986320");
extern const char m090519ec_15[] __asm__("s_0998634c");
extern const char m090519ec_16[] __asm__("s_09986374");

struct S090519ec : SaBase {
    void f(SaMsg *p) __asm__("FUN_090519ec");
};

void S090519ec::f(SaMsg *p)
{
    CHBTrace trace(&t090519ec);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090519ec_1, name());
        if (obj()->m_118)
            hbErrorMsg(433, file090519ec, m090519ec_2);
        else {
            trace.info(m090519ec_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090519ec_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090519ec_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090519ec_6, n, value(arg));
        int ok;
        {
            CHBString s(m090519ec_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(453, file090519ec);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090519ec_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090519ec_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090519ec_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090519ec_11, n, value(arg));
        int ok;
        {
            CHBString s(m090519ec_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(470, file090519ec);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090519ec_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090519ec_14, n, value(arg));
        int ok;
        {
            CHBString s(m090519ec_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(479, file090519ec);
    } else {
        int n = name();
        trace.error(m090519ec_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09055730 __asm__("d_09d7de04");
extern const char file09055730[] __asm__("s_099869b8");
extern const char m09055730_1[] __asm__("s_09988118");
extern const char m09055730_2[] __asm__("s_09988150");
extern const char m09055730_3[] __asm__("s_09988184");
extern const char m09055730_4[] __asm__("s_099881b0");
extern const char m09055730_5[] __asm__("s_099881d0");
extern const char m09055730_6[] __asm__("s_099881f4");
extern const char m09055730_7[] __asm__("s_09988224");
extern const char m09055730_8[] __asm__("s_0998824c");
extern const char m09055730_9[] __asm__("s_09988270");
extern const char m09055730_10[] __asm__("s_09988298");
extern const char m09055730_11[] __asm__("s_099882c4");
extern const char m09055730_12[] __asm__("s_099882f4");
extern const char m09055730_13[] __asm__("s_09988314");
extern const char m09055730_14[] __asm__("s_0998833c");
extern const char m09055730_15[] __asm__("s_09988368");
extern const char m09055730_16[] __asm__("s_09988390");

struct S09055730 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09055730");
};

void S09055730::f(SaMsg *p)
{
    CHBTrace trace(&t09055730);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09055730_1, name());
        if (obj()->m_118)
            hbErrorMsg(1655, file09055730, m09055730_2);
        else {
            trace.info(m09055730_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09055730_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09055730_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09055730_6, n, value(arg));
        int ok;
        {
            CHBString s(m09055730_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1675, file09055730);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09055730_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09055730_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09055730_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09055730_11, n, value(arg));
        int ok;
        {
            CHBString s(m09055730_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1692, file09055730);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09055730_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09055730_14, n, value(arg));
        int ok;
        {
            CHBString s(m09055730_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1701, file09055730);
    } else {
        int n = name();
        trace.error(m09055730_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0905aa14 __asm__("d_09d7dea4");
extern const char file0905aa14[] __asm__("s_09989954");
extern const char m0905aa14_1[] __asm__("s_09989df8");
extern const char m0905aa14_2[] __asm__("s_09989e30");
extern const char m0905aa14_3[] __asm__("s_09989e64");
extern const char m0905aa14_4[] __asm__("s_09989e90");
extern const char m0905aa14_5[] __asm__("s_09989eb0");
extern const char m0905aa14_6[] __asm__("s_09989ed4");
extern const char m0905aa14_7[] __asm__("s_09989f04");
extern const char m0905aa14_8[] __asm__("s_09989f2c");
extern const char m0905aa14_9[] __asm__("s_09989f50");
extern const char m0905aa14_10[] __asm__("s_09989f78");
extern const char m0905aa14_11[] __asm__("s_09989fa4");
extern const char m0905aa14_12[] __asm__("s_09989fd4");
extern const char m0905aa14_13[] __asm__("s_09989ff4");
extern const char m0905aa14_14[] __asm__("s_0998a01c");
extern const char m0905aa14_15[] __asm__("s_0998a048");
extern const char m0905aa14_16[] __asm__("s_0998a070");

struct S0905aa14 : SaBase {
    void f(SaMsg *p) __asm__("FUN_0905aa14");
};

void S0905aa14::f(SaMsg *p)
{
    CHBTrace trace(&t0905aa14);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0905aa14_1, name());
        if (obj()->m_118)
            hbErrorMsg(1089, file0905aa14, m0905aa14_2);
        else {
            trace.info(m0905aa14_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0905aa14_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0905aa14_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905aa14_6, n, value(arg));
        int ok;
        {
            CHBString s(m0905aa14_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1109, file0905aa14);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0905aa14_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0905aa14_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0905aa14_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905aa14_11, n, value(arg));
        int ok;
        {
            CHBString s(m0905aa14_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1126, file0905aa14);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0905aa14_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905aa14_14, n, value(arg));
        int ok;
        {
            CHBString s(m0905aa14_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1135, file0905aa14);
    } else {
        int n = name();
        trace.error(m0905aa14_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0905d0b0 __asm__("d_09d7df44");
extern const char file0905d0b0[] __asm__("s_0998a850");
extern const char m0905d0b0_1[] __asm__("s_0998aa08");
extern const char m0905d0b0_2[] __asm__("s_0998aa40");
extern const char m0905d0b0_3[] __asm__("s_0998aa74");
extern const char m0905d0b0_4[] __asm__("s_0998aaa0");
extern const char m0905d0b0_5[] __asm__("s_0998aac0");
extern const char m0905d0b0_6[] __asm__("s_0998aae4");
extern const char m0905d0b0_7[] __asm__("s_0998ab14");
extern const char m0905d0b0_8[] __asm__("s_0998ab3c");
extern const char m0905d0b0_9[] __asm__("s_0998ab60");
extern const char m0905d0b0_10[] __asm__("s_0998ab88");
extern const char m0905d0b0_11[] __asm__("s_0998abb4");
extern const char m0905d0b0_12[] __asm__("s_0998abe4");
extern const char m0905d0b0_13[] __asm__("s_0998ac04");
extern const char m0905d0b0_14[] __asm__("s_0998ac2c");
extern const char m0905d0b0_15[] __asm__("s_0998ac58");
extern const char m0905d0b0_16[] __asm__("s_0998ac80");

struct S0905d0b0 : SaBase {
    void f(SaMsg *p) __asm__("FUN_0905d0b0");
};

void S0905d0b0::f(SaMsg *p)
{
    CHBTrace trace(&t0905d0b0);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0905d0b0_1, name());
        if (obj()->m_118)
            hbErrorMsg(335, file0905d0b0, m0905d0b0_2);
        else {
            trace.info(m0905d0b0_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0905d0b0_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0905d0b0_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905d0b0_6, n, value(arg));
        int ok;
        {
            CHBString s(m0905d0b0_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(355, file0905d0b0);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0905d0b0_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0905d0b0_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0905d0b0_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905d0b0_11, n, value(arg));
        int ok;
        {
            CHBString s(m0905d0b0_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(372, file0905d0b0);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0905d0b0_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0905d0b0_14, n, value(arg));
        int ok;
        {
            CHBString s(m0905d0b0_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(381, file0905d0b0);
    } else {
        int n = name();
        trace.error(m0905d0b0_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0908c544 __asm__("d_09d7e604");
extern const char file0908c544[] __asm__("s_0998f4a8");
extern const char m0908c544_1[] __asm__("s_09990584");
extern const char m0908c544_2[] __asm__("s_099905bc");
extern const char m0908c544_3[] __asm__("s_099905f0");
extern const char m0908c544_4[] __asm__("s_0999061c");
extern const char m0908c544_5[] __asm__("s_0999063c");
extern const char m0908c544_6[] __asm__("s_09990660");
extern const char m0908c544_7[] __asm__("s_09990690");
extern const char m0908c544_8[] __asm__("s_099906b8");
extern const char m0908c544_9[] __asm__("s_099906dc");
extern const char m0908c544_10[] __asm__("s_09990704");
extern const char m0908c544_11[] __asm__("s_09990730");
extern const char m0908c544_12[] __asm__("s_09990760");
extern const char m0908c544_13[] __asm__("s_09990780");
extern const char m0908c544_14[] __asm__("s_099907a8");
extern const char m0908c544_15[] __asm__("s_099907d4");
extern const char m0908c544_16[] __asm__("s_099907fc");

struct S0908c544 : SaBase {
    void f(SaMsg *p) __asm__("FUN_0908c544");
};

void S0908c544::f(SaMsg *p)
{
    CHBTrace trace(&t0908c544);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0908c544_1, name());
        if (obj()->m_118)
            hbErrorMsg(1822, file0908c544, m0908c544_2);
        else {
            trace.info(m0908c544_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0908c544_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0908c544_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0908c544_6, n, value(arg));
        int ok;
        {
            CHBString s(m0908c544_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1842, file0908c544);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0908c544_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0908c544_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0908c544_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0908c544_11, n, value(arg));
        int ok;
        {
            CHBString s(m0908c544_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1859, file0908c544);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0908c544_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0908c544_14, n, value(arg));
        int ok;
        {
            CHBString s(m0908c544_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1868, file0908c544);
    } else {
        int n = name();
        trace.error(m0908c544_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09091394 __asm__("d_09d7e6a4");
extern const char file09091394[] __asm__("s_09991830");
extern const char m09091394_1[] __asm__("s_09992020");
extern const char m09091394_2[] __asm__("s_09992058");
extern const char m09091394_3[] __asm__("s_0999208c");
extern const char m09091394_4[] __asm__("s_099920b8");
extern const char m09091394_5[] __asm__("s_099920d8");
extern const char m09091394_6[] __asm__("s_099920fc");
extern const char m09091394_7[] __asm__("s_0999212c");
extern const char m09091394_8[] __asm__("s_09992154");
extern const char m09091394_9[] __asm__("s_09992178");
extern const char m09091394_10[] __asm__("s_099921a0");
extern const char m09091394_11[] __asm__("s_099921cc");
extern const char m09091394_12[] __asm__("s_099921fc");
extern const char m09091394_13[] __asm__("s_0999221c");
extern const char m09091394_14[] __asm__("s_09992244");
extern const char m09091394_15[] __asm__("s_09992270");
extern const char m09091394_16[] __asm__("s_09992298");

struct S09091394 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09091394");
};

void S09091394::f(SaMsg *p)
{
    CHBTrace trace(&t09091394);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09091394_1, name());
        if (obj()->m_118)
            hbErrorMsg(1258, file09091394, m09091394_2);
        else {
            trace.info(m09091394_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09091394_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09091394_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09091394_6, n, value(arg));
        int ok;
        {
            CHBString s(m09091394_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1278, file09091394);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09091394_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09091394_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09091394_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09091394_11, n, value(arg));
        int ok;
        {
            CHBString s(m09091394_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1295, file09091394);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09091394_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09091394_14, n, value(arg));
        int ok;
        {
            CHBString s(m09091394_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1304, file09091394);
    } else {
        int n = name();
        trace.error(m09091394_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09093ae0 __asm__("d_09d7e744");
extern const char file09093ae0[] __asm__("s_09992d0c");
extern const char m09093ae0_1[] __asm__("s_09993240");
extern const char m09093ae0_2[] __asm__("s_09993278");
extern const char m09093ae0_3[] __asm__("s_099932ac");
extern const char m09093ae0_4[] __asm__("s_099932d8");
extern const char m09093ae0_5[] __asm__("s_099932f8");
extern const char m09093ae0_6[] __asm__("s_0999331c");
extern const char m09093ae0_7[] __asm__("s_0999334c");
extern const char m09093ae0_8[] __asm__("s_09993374");
extern const char m09093ae0_9[] __asm__("s_09993398");
extern const char m09093ae0_10[] __asm__("s_099933c0");
extern const char m09093ae0_11[] __asm__("s_099933ec");
extern const char m09093ae0_12[] __asm__("s_0999341c");
extern const char m09093ae0_13[] __asm__("s_0999343c");
extern const char m09093ae0_14[] __asm__("s_09993464");
extern const char m09093ae0_15[] __asm__("s_09993490");
extern const char m09093ae0_16[] __asm__("s_099934b8");

struct S09093ae0 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09093ae0");
};

void S09093ae0::f(SaMsg *p)
{
    CHBTrace trace(&t09093ae0);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09093ae0_1, name());
        if (obj()->m_118)
            hbErrorMsg(406, file09093ae0, m09093ae0_2);
        else {
            trace.info(m09093ae0_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09093ae0_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09093ae0_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09093ae0_6, n, value(arg));
        int ok;
        {
            CHBString s(m09093ae0_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(426, file09093ae0);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09093ae0_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09093ae0_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09093ae0_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09093ae0_11, n, value(arg));
        int ok;
        {
            CHBString s(m09093ae0_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(443, file09093ae0);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09093ae0_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09093ae0_14, n, value(arg));
        int ok;
        {
            CHBString s(m09093ae0_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(452, file09093ae0);
    } else {
        int n = name();
        trace.error(m09093ae0_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0909699c __asm__("d_09d7e7e4");
extern const char file0909699c[] __asm__("s_09993ca8");
extern const char m0909699c_1[] __asm__("s_099948fc");
extern const char m0909699c_2[] __asm__("s_09994934");
extern const char m0909699c_3[] __asm__("s_09994968");
extern const char m0909699c_4[] __asm__("s_09994994");
extern const char m0909699c_5[] __asm__("s_099949b4");
extern const char m0909699c_6[] __asm__("s_099949d8");
extern const char m0909699c_7[] __asm__("s_09994a08");
extern const char m0909699c_8[] __asm__("s_09994a30");
extern const char m0909699c_9[] __asm__("s_09994a54");
extern const char m0909699c_10[] __asm__("s_09994a7c");
extern const char m0909699c_11[] __asm__("s_09994aa8");
extern const char m0909699c_12[] __asm__("s_09994ad8");
extern const char m0909699c_13[] __asm__("s_09994af8");
extern const char m0909699c_14[] __asm__("s_09994b20");
extern const char m0909699c_15[] __asm__("s_09994b4c");
extern const char m0909699c_16[] __asm__("s_09994b74");

struct S0909699c : SaBase {
    void f(SaMsg *p) __asm__("FUN_0909699c");
};

void S0909699c::f(SaMsg *p)
{
    CHBTrace trace(&t0909699c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0909699c_1, name());
        if (obj()->m_118)
            hbErrorMsg(1197, file0909699c, m0909699c_2);
        else {
            trace.info(m0909699c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0909699c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0909699c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909699c_6, n, value(arg));
        int ok;
        {
            CHBString s(m0909699c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1217, file0909699c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0909699c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0909699c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0909699c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909699c_11, n, value(arg));
        int ok;
        {
            CHBString s(m0909699c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1234, file0909699c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0909699c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909699c_14, n, value(arg));
        int ok;
        {
            CHBString s(m0909699c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1243, file0909699c);
    } else {
        int n = name();
        trace.error(m0909699c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0909a024 __asm__("d_09d7e884");
extern const char file0909a024[] __asm__("s_09995930");
extern const char m0909a024_1[] __asm__("s_09996080");
extern const char m0909a024_2[] __asm__("s_099960b8");
extern const char m0909a024_3[] __asm__("s_099960ec");
extern const char m0909a024_4[] __asm__("s_09996118");
extern const char m0909a024_5[] __asm__("s_09996138");
extern const char m0909a024_6[] __asm__("s_0999615c");
extern const char m0909a024_7[] __asm__("s_0999618c");
extern const char m0909a024_8[] __asm__("s_099961b4");
extern const char m0909a024_9[] __asm__("s_099961d8");
extern const char m0909a024_10[] __asm__("s_09996200");
extern const char m0909a024_11[] __asm__("s_0999622c");
extern const char m0909a024_12[] __asm__("s_0999625c");
extern const char m0909a024_13[] __asm__("s_0999627c");
extern const char m0909a024_14[] __asm__("s_099962a4");
extern const char m0909a024_15[] __asm__("s_099962d0");
extern const char m0909a024_16[] __asm__("s_099962f8");

struct S0909a024 : SaBase {
    void f(SaMsg *p) __asm__("FUN_0909a024");
};

void S0909a024::f(SaMsg *p)
{
    CHBTrace trace(&t0909a024);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0909a024_1, name());
        if (obj()->m_118)
            hbErrorMsg(615, file0909a024, m0909a024_2);
        else {
            trace.info(m0909a024_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0909a024_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0909a024_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909a024_6, n, value(arg));
        int ok;
        {
            CHBString s(m0909a024_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(635, file0909a024);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0909a024_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0909a024_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0909a024_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909a024_11, n, value(arg));
        int ok;
        {
            CHBString s(m0909a024_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(652, file0909a024);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0909a024_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909a024_14, n, value(arg));
        int ok;
        {
            CHBString s(m0909a024_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(661, file0909a024);
    } else {
        int n = name();
        trace.error(m0909a024_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0909c6c4 __asm__("d_09d7e924");
extern const char file0909c6c4[] __asm__("s_09996ca4");
extern const char m0909c6c4_1[] __asm__("s_099970b8");
extern const char m0909c6c4_2[] __asm__("s_099970f0");
extern const char m0909c6c4_3[] __asm__("s_09997124");
extern const char m0909c6c4_4[] __asm__("s_09997150");
extern const char m0909c6c4_5[] __asm__("s_09997170");
extern const char m0909c6c4_6[] __asm__("s_09997194");
extern const char m0909c6c4_7[] __asm__("s_099971c4");
extern const char m0909c6c4_8[] __asm__("s_099971ec");
extern const char m0909c6c4_9[] __asm__("s_09997210");
extern const char m0909c6c4_10[] __asm__("s_09997238");
extern const char m0909c6c4_11[] __asm__("s_09997264");
extern const char m0909c6c4_12[] __asm__("s_09997294");
extern const char m0909c6c4_13[] __asm__("s_099972b4");
extern const char m0909c6c4_14[] __asm__("s_099972dc");
extern const char m0909c6c4_15[] __asm__("s_09997308");
extern const char m0909c6c4_16[] __asm__("s_09997330");

struct S0909c6c4 : SaBase {
    void f(SaMsg *p) __asm__("FUN_0909c6c4");
};

void S0909c6c4::f(SaMsg *p)
{
    CHBTrace trace(&t0909c6c4);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0909c6c4_1, name());
        if (obj()->m_118)
            hbErrorMsg(576, file0909c6c4, m0909c6c4_2);
        else {
            trace.info(m0909c6c4_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0909c6c4_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0909c6c4_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909c6c4_6, n, value(arg));
        int ok;
        {
            CHBString s(m0909c6c4_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(596, file0909c6c4);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0909c6c4_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0909c6c4_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0909c6c4_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909c6c4_11, n, value(arg));
        int ok;
        {
            CHBString s(m0909c6c4_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(613, file0909c6c4);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0909c6c4_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0909c6c4_14, n, value(arg));
        int ok;
        {
            CHBString s(m0909c6c4_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(622, file0909c6c4);
    } else {
        int n = name();
        trace.error(m0909c6c4_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090a09e4 __asm__("d_09d7e9c4");
extern const char file090a09e4[] __asm__("s_09997aa4");
extern const char m090a09e4_1[] __asm__("s_09999498");
extern const char m090a09e4_2[] __asm__("s_099994d0");
extern const char m090a09e4_3[] __asm__("s_09999504");
extern const char m090a09e4_4[] __asm__("s_09999530");
extern const char m090a09e4_5[] __asm__("s_09999550");
extern const char m090a09e4_6[] __asm__("s_09999574");
extern const char m090a09e4_7[] __asm__("s_099995a4");
extern const char m090a09e4_8[] __asm__("s_099995cc");
extern const char m090a09e4_9[] __asm__("s_099995f0");
extern const char m090a09e4_10[] __asm__("s_09999618");
extern const char m090a09e4_11[] __asm__("s_09999644");
extern const char m090a09e4_12[] __asm__("s_09999674");
extern const char m090a09e4_13[] __asm__("s_09999694");
extern const char m090a09e4_14[] __asm__("s_099996bc");
extern const char m090a09e4_15[] __asm__("s_099996e8");
extern const char m090a09e4_16[] __asm__("s_09999710");

struct S090a09e4 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090a09e4");
};

void S090a09e4::f(SaMsg *p)
{
    CHBTrace trace(&t090a09e4);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090a09e4_1, name());
        if (obj()->m_118)
            hbErrorMsg(1858, file090a09e4, m090a09e4_2);
        else {
            trace.info(m090a09e4_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090a09e4_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090a09e4_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a09e4_6, n, value(arg));
        int ok;
        {
            CHBString s(m090a09e4_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1878, file090a09e4);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090a09e4_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090a09e4_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090a09e4_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a09e4_11, n, value(arg));
        int ok;
        {
            CHBString s(m090a09e4_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1895, file090a09e4);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090a09e4_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a09e4_14, n, value(arg));
        int ok;
        {
            CHBString s(m090a09e4_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1904, file090a09e4);
    } else {
        int n = name();
        trace.error(m090a09e4_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090a70fc __asm__("d_09d7ea64");
extern const char file090a70fc[] __asm__("s_0999af04");
extern const char m090a70fc_1[] __asm__("s_0999c394");
extern const char m090a70fc_2[] __asm__("s_0999c3cc");
extern const char m090a70fc_3[] __asm__("s_0999c400");
extern const char m090a70fc_4[] __asm__("s_0999c42c");
extern const char m090a70fc_5[] __asm__("s_0999c44c");
extern const char m090a70fc_6[] __asm__("s_0999c470");
extern const char m090a70fc_7[] __asm__("s_0999c4a0");
extern const char m090a70fc_8[] __asm__("s_0999c4c8");
extern const char m090a70fc_9[] __asm__("s_0999c4ec");
extern const char m090a70fc_10[] __asm__("s_0999c514");
extern const char m090a70fc_11[] __asm__("s_0999c540");
extern const char m090a70fc_12[] __asm__("s_0999c570");
extern const char m090a70fc_13[] __asm__("s_0999c590");
extern const char m090a70fc_14[] __asm__("s_0999c5b8");
extern const char m090a70fc_15[] __asm__("s_0999c5e4");
extern const char m090a70fc_16[] __asm__("s_0999c60c");

struct S090a70fc : SaBase {
    void f(SaMsg *p) __asm__("FUN_090a70fc");
};

void S090a70fc::f(SaMsg *p)
{
    CHBTrace trace(&t090a70fc);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090a70fc_1, name());
        if (obj()->m_118)
            hbErrorMsg(2049, file090a70fc, m090a70fc_2);
        else {
            trace.info(m090a70fc_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090a70fc_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090a70fc_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a70fc_6, n, value(arg));
        int ok;
        {
            CHBString s(m090a70fc_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(2069, file090a70fc);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090a70fc_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090a70fc_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090a70fc_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a70fc_11, n, value(arg));
        int ok;
        {
            CHBString s(m090a70fc_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(2086, file090a70fc);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090a70fc_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090a70fc_14, n, value(arg));
        int ok;
        {
            CHBString s(m090a70fc_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(2095, file090a70fc);
    } else {
        int n = name();
        trace.error(m090a70fc_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090ab1c4 __asm__("d_09d7eb04");
extern const char file090ab1c4[] __asm__("s_0999d9c8");
extern const char m090ab1c4_1[] __asm__("s_0999e608");
extern const char m090ab1c4_2[] __asm__("s_0999e640");
extern const char m090ab1c4_3[] __asm__("s_0999e674");
extern const char m090ab1c4_4[] __asm__("s_0999e6a0");
extern const char m090ab1c4_5[] __asm__("s_0999e6c0");
extern const char m090ab1c4_6[] __asm__("s_0999e6e4");
extern const char m090ab1c4_7[] __asm__("s_0999e714");
extern const char m090ab1c4_8[] __asm__("s_0999e73c");
extern const char m090ab1c4_9[] __asm__("s_0999e760");
extern const char m090ab1c4_10[] __asm__("s_0999e788");
extern const char m090ab1c4_11[] __asm__("s_0999e7b4");
extern const char m090ab1c4_12[] __asm__("s_0999e7e4");
extern const char m090ab1c4_13[] __asm__("s_0999e804");
extern const char m090ab1c4_14[] __asm__("s_0999e82c");
extern const char m090ab1c4_15[] __asm__("s_0999e858");
extern const char m090ab1c4_16[] __asm__("s_0999e880");

struct S090ab1c4 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090ab1c4");
};

void S090ab1c4::f(SaMsg *p)
{
    CHBTrace trace(&t090ab1c4);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090ab1c4_1, name());
        if (obj()->m_118)
            hbErrorMsg(833, file090ab1c4, m090ab1c4_2);
        else {
            trace.info(m090ab1c4_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090ab1c4_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090ab1c4_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ab1c4_6, n, value(arg));
        int ok;
        {
            CHBString s(m090ab1c4_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(853, file090ab1c4);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090ab1c4_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090ab1c4_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090ab1c4_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ab1c4_11, n, value(arg));
        int ok;
        {
            CHBString s(m090ab1c4_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(870, file090ab1c4);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090ab1c4_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ab1c4_14, n, value(arg));
        int ok;
        {
            CHBString s(m090ab1c4_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(879, file090ab1c4);
    } else {
        int n = name();
        trace.error(m090ab1c4_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090af280 __asm__("d_09d7eba4");
extern const char file090af280[] __asm__("s_0999f574");
extern const char m090af280_1[] __asm__("s_099a0040");
extern const char m090af280_2[] __asm__("s_099a0078");
extern const char m090af280_3[] __asm__("s_099a00ac");
extern const char m090af280_4[] __asm__("s_099a00d8");
extern const char m090af280_5[] __asm__("s_099a00f8");
extern const char m090af280_6[] __asm__("s_099a011c");
extern const char m090af280_7[] __asm__("s_099a014c");
extern const char m090af280_8[] __asm__("s_099a0174");
extern const char m090af280_9[] __asm__("s_099a0198");
extern const char m090af280_10[] __asm__("s_099a01c0");
extern const char m090af280_11[] __asm__("s_099a01ec");
extern const char m090af280_12[] __asm__("s_099a021c");
extern const char m090af280_13[] __asm__("s_099a023c");
extern const char m090af280_14[] __asm__("s_099a0264");
extern const char m090af280_15[] __asm__("s_099a0290");
extern const char m090af280_16[] __asm__("s_099a02b8");

struct S090af280 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090af280");
};

void S090af280::f(SaMsg *p)
{
    CHBTrace trace(&t090af280);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090af280_1, name());
        if (obj()->m_118)
            hbErrorMsg(2069, file090af280, m090af280_2);
        else {
            trace.info(m090af280_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090af280_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090af280_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090af280_6, n, value(arg));
        int ok;
        {
            CHBString s(m090af280_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(2089, file090af280);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090af280_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090af280_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090af280_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090af280_11, n, value(arg));
        int ok;
        {
            CHBString s(m090af280_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(2106, file090af280);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090af280_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090af280_14, n, value(arg));
        int ok;
        {
            CHBString s(m090af280_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(2115, file090af280);
    } else {
        int n = name();
        trace.error(m090af280_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090b26e8 __asm__("d_09d7ec44");
extern const char file090b26e8[] __asm__("s_099a0f9c");
extern const char m090b26e8_1[] __asm__("s_099a1984");
extern const char m090b26e8_2[] __asm__("s_099a19bc");
extern const char m090b26e8_3[] __asm__("s_099a19f0");
extern const char m090b26e8_4[] __asm__("s_099a1a1c");
extern const char m090b26e8_5[] __asm__("s_099a1a3c");
extern const char m090b26e8_6[] __asm__("s_099a1a60");
extern const char m090b26e8_7[] __asm__("s_099a1a90");
extern const char m090b26e8_8[] __asm__("s_099a1ab8");
extern const char m090b26e8_9[] __asm__("s_099a1adc");
extern const char m090b26e8_10[] __asm__("s_099a1b04");
extern const char m090b26e8_11[] __asm__("s_099a1b30");
extern const char m090b26e8_12[] __asm__("s_099a1b60");
extern const char m090b26e8_13[] __asm__("s_099a1b80");
extern const char m090b26e8_14[] __asm__("s_099a1ba8");
extern const char m090b26e8_15[] __asm__("s_099a1bd4");
extern const char m090b26e8_16[] __asm__("s_099a1bfc");

struct S090b26e8 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090b26e8");
};

void S090b26e8::f(SaMsg *p)
{
    CHBTrace trace(&t090b26e8);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090b26e8_1, name());
        if (obj()->m_118)
            hbErrorMsg(693, file090b26e8, m090b26e8_2);
        else {
            trace.info(m090b26e8_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090b26e8_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090b26e8_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b26e8_6, n, value(arg));
        int ok;
        {
            CHBString s(m090b26e8_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(713, file090b26e8);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090b26e8_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090b26e8_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090b26e8_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b26e8_11, n, value(arg));
        int ok;
        {
            CHBString s(m090b26e8_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(730, file090b26e8);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090b26e8_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b26e8_14, n, value(arg));
        int ok;
        {
            CHBString s(m090b26e8_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(739, file090b26e8);
    } else {
        int n = name();
        trace.error(m090b26e8_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090b5534 __asm__("d_09d7ece4");
extern const char file090b5534[] __asm__("s_099a2774");
extern const char m090b5534_1[] __asm__("s_099a31f0");
extern const char m090b5534_2[] __asm__("s_099a3228");
extern const char m090b5534_3[] __asm__("s_099a325c");
extern const char m090b5534_4[] __asm__("s_099a3288");
extern const char m090b5534_5[] __asm__("s_099a32a8");
extern const char m090b5534_6[] __asm__("s_099a32cc");
extern const char m090b5534_7[] __asm__("s_099a32fc");
extern const char m090b5534_8[] __asm__("s_099a3324");
extern const char m090b5534_9[] __asm__("s_099a3348");
extern const char m090b5534_10[] __asm__("s_099a3370");
extern const char m090b5534_11[] __asm__("s_099a339c");
extern const char m090b5534_12[] __asm__("s_099a33cc");
extern const char m090b5534_13[] __asm__("s_099a33ec");
extern const char m090b5534_14[] __asm__("s_099a3414");
extern const char m090b5534_15[] __asm__("s_099a3440");
extern const char m090b5534_16[] __asm__("s_099a3468");

struct S090b5534 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090b5534");
};

void S090b5534::f(SaMsg *p)
{
    CHBTrace trace(&t090b5534);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090b5534_1, name());
        if (obj()->m_118)
            hbErrorMsg(883, file090b5534, m090b5534_2);
        else {
            trace.info(m090b5534_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090b5534_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090b5534_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b5534_6, n, value(arg));
        int ok;
        {
            CHBString s(m090b5534_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(903, file090b5534);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090b5534_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090b5534_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090b5534_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b5534_11, n, value(arg));
        int ok;
        {
            CHBString s(m090b5534_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(920, file090b5534);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090b5534_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b5534_14, n, value(arg));
        int ok;
        {
            CHBString s(m090b5534_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(929, file090b5534);
    } else {
        int n = name();
        trace.error(m090b5534_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090b8550 __asm__("d_09d7ed84");
extern const char file090b8550[] __asm__("s_099a407c");
extern const char m090b8550_1[] __asm__("s_099a4828");
extern const char m090b8550_2[] __asm__("s_099a4860");
extern const char m090b8550_3[] __asm__("s_099a4894");
extern const char m090b8550_4[] __asm__("s_099a48c0");
extern const char m090b8550_5[] __asm__("s_099a48e0");
extern const char m090b8550_6[] __asm__("s_099a4904");
extern const char m090b8550_7[] __asm__("s_099a4934");
extern const char m090b8550_8[] __asm__("s_099a495c");
extern const char m090b8550_9[] __asm__("s_099a4980");
extern const char m090b8550_10[] __asm__("s_099a49a8");
extern const char m090b8550_11[] __asm__("s_099a49d4");
extern const char m090b8550_12[] __asm__("s_099a4a04");
extern const char m090b8550_13[] __asm__("s_099a4a24");
extern const char m090b8550_14[] __asm__("s_099a4a4c");
extern const char m090b8550_15[] __asm__("s_099a4a78");
extern const char m090b8550_16[] __asm__("s_099a4aa0");

struct S090b8550 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090b8550");
};

void S090b8550::f(SaMsg *p)
{
    CHBTrace trace(&t090b8550);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090b8550_1, name());
        if (obj()->m_118)
            hbErrorMsg(1120, file090b8550, m090b8550_2);
        else {
            trace.info(m090b8550_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090b8550_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090b8550_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b8550_6, n, value(arg));
        int ok;
        {
            CHBString s(m090b8550_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1140, file090b8550);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090b8550_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090b8550_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090b8550_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b8550_11, n, value(arg));
        int ok;
        {
            CHBString s(m090b8550_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1157, file090b8550);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090b8550_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090b8550_14, n, value(arg));
        int ok;
        {
            CHBString s(m090b8550_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1166, file090b8550);
    } else {
        int n = name();
        trace.error(m090b8550_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090bb394 __asm__("d_09d7ee24");
extern const char file090bb394[] __asm__("s_099a5588");
extern const char m090bb394_1[] __asm__("s_099a62d0");
extern const char m090bb394_2[] __asm__("s_099a6308");
extern const char m090bb394_3[] __asm__("s_099a633c");
extern const char m090bb394_4[] __asm__("s_099a6368");
extern const char m090bb394_5[] __asm__("s_099a6388");
extern const char m090bb394_6[] __asm__("s_099a63ac");
extern const char m090bb394_7[] __asm__("s_099a63dc");
extern const char m090bb394_8[] __asm__("s_099a6404");
extern const char m090bb394_9[] __asm__("s_099a6428");
extern const char m090bb394_10[] __asm__("s_099a6450");
extern const char m090bb394_11[] __asm__("s_099a647c");
extern const char m090bb394_12[] __asm__("s_099a64ac");
extern const char m090bb394_13[] __asm__("s_099a64cc");
extern const char m090bb394_14[] __asm__("s_099a64f4");
extern const char m090bb394_15[] __asm__("s_099a6520");
extern const char m090bb394_16[] __asm__("s_099a6548");

struct S090bb394 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090bb394");
};

void S090bb394::f(SaMsg *p)
{
    CHBTrace trace(&t090bb394);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090bb394_1, name());
        if (obj()->m_118)
            hbErrorMsg(849, file090bb394, m090bb394_2);
        else {
            trace.info(m090bb394_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090bb394_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090bb394_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090bb394_6, n, value(arg));
        int ok;
        {
            CHBString s(m090bb394_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(869, file090bb394);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090bb394_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090bb394_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090bb394_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090bb394_11, n, value(arg));
        int ok;
        {
            CHBString s(m090bb394_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(886, file090bb394);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090bb394_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090bb394_14, n, value(arg));
        int ok;
        {
            CHBString s(m090bb394_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(895, file090bb394);
    } else {
        int n = name();
        trace.error(m090bb394_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090beb74 __asm__("d_09d7eec4");
extern const char file090beb74[] __asm__("s_099a72dc");
extern const char m090beb74_1[] __asm__("s_099a7cdc");
extern const char m090beb74_2[] __asm__("s_099a7d14");
extern const char m090beb74_3[] __asm__("s_099a7d48");
extern const char m090beb74_4[] __asm__("s_099a7d74");
extern const char m090beb74_5[] __asm__("s_099a7d94");
extern const char m090beb74_6[] __asm__("s_099a7db8");
extern const char m090beb74_7[] __asm__("s_099a7de8");
extern const char m090beb74_8[] __asm__("s_099a7e10");
extern const char m090beb74_9[] __asm__("s_099a7e34");
extern const char m090beb74_10[] __asm__("s_099a7e5c");
extern const char m090beb74_11[] __asm__("s_099a7e88");
extern const char m090beb74_12[] __asm__("s_099a7eb8");
extern const char m090beb74_13[] __asm__("s_099a7ed8");
extern const char m090beb74_14[] __asm__("s_099a7f00");
extern const char m090beb74_15[] __asm__("s_099a7f2c");
extern const char m090beb74_16[] __asm__("s_099a7f54");

struct S090beb74 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090beb74");
};

void S090beb74::f(SaMsg *p)
{
    CHBTrace trace(&t090beb74);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090beb74_1, name());
        if (obj()->m_118)
            hbErrorMsg(1468, file090beb74, m090beb74_2);
        else {
            trace.info(m090beb74_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090beb74_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090beb74_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090beb74_6, n, value(arg));
        int ok;
        {
            CHBString s(m090beb74_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1488, file090beb74);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090beb74_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090beb74_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090beb74_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090beb74_11, n, value(arg));
        int ok;
        {
            CHBString s(m090beb74_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1505, file090beb74);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090beb74_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090beb74_14, n, value(arg));
        int ok;
        {
            CHBString s(m090beb74_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1514, file090beb74);
    } else {
        int n = name();
        trace.error(m090beb74_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090c207c __asm__("d_09d7ef64");
extern const char file090c207c[] __asm__("s_099a8bb0");
extern const char m090c207c_1[] __asm__("s_099a9210");
extern const char m090c207c_2[] __asm__("s_099a9248");
extern const char m090c207c_3[] __asm__("s_099a927c");
extern const char m090c207c_4[] __asm__("s_099a92a8");
extern const char m090c207c_5[] __asm__("s_099a92c8");
extern const char m090c207c_6[] __asm__("s_099a92ec");
extern const char m090c207c_7[] __asm__("s_099a931c");
extern const char m090c207c_8[] __asm__("s_099a9344");
extern const char m090c207c_9[] __asm__("s_099a9368");
extern const char m090c207c_10[] __asm__("s_099a9390");
extern const char m090c207c_11[] __asm__("s_099a93bc");
extern const char m090c207c_12[] __asm__("s_099a93ec");
extern const char m090c207c_13[] __asm__("s_099a940c");
extern const char m090c207c_14[] __asm__("s_099a9434");
extern const char m090c207c_15[] __asm__("s_099a9460");
extern const char m090c207c_16[] __asm__("s_099a9488");

struct S090c207c : SaBase {
    void f(SaMsg *p) __asm__("FUN_090c207c");
};

void S090c207c::f(SaMsg *p)
{
    CHBTrace trace(&t090c207c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090c207c_1, name());
        if (obj()->m_118)
            hbErrorMsg(674, file090c207c, m090c207c_2);
        else {
            trace.info(m090c207c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090c207c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090c207c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c207c_6, n, value(arg));
        int ok;
        {
            CHBString s(m090c207c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(694, file090c207c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090c207c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090c207c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090c207c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c207c_11, n, value(arg));
        int ok;
        {
            CHBString s(m090c207c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(711, file090c207c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090c207c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c207c_14, n, value(arg));
        int ok;
        {
            CHBString s(m090c207c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(720, file090c207c);
    } else {
        int n = name();
        trace.error(m090c207c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090c47e8 __asm__("d_09d7f004");
extern const char file090c47e8[] __asm__("s_099a9d4c");
extern const char m090c47e8_1[] __asm__("s_099aa128");
extern const char m090c47e8_2[] __asm__("s_099aa160");
extern const char m090c47e8_3[] __asm__("s_099aa194");
extern const char m090c47e8_4[] __asm__("s_099aa1c0");
extern const char m090c47e8_5[] __asm__("s_099aa1e0");
extern const char m090c47e8_6[] __asm__("s_099aa204");
extern const char m090c47e8_7[] __asm__("s_099aa234");
extern const char m090c47e8_8[] __asm__("s_099aa25c");
extern const char m090c47e8_9[] __asm__("s_099aa280");
extern const char m090c47e8_10[] __asm__("s_099aa2a8");
extern const char m090c47e8_11[] __asm__("s_099aa2d4");
extern const char m090c47e8_12[] __asm__("s_099aa304");
extern const char m090c47e8_13[] __asm__("s_099aa324");
extern const char m090c47e8_14[] __asm__("s_099aa34c");
extern const char m090c47e8_15[] __asm__("s_099aa378");
extern const char m090c47e8_16[] __asm__("s_099aa3a0");

struct S090c47e8 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090c47e8");
};

void S090c47e8::f(SaMsg *p)
{
    CHBTrace trace(&t090c47e8);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090c47e8_1, name());
        if (obj()->m_118)
            hbErrorMsg(485, file090c47e8, m090c47e8_2);
        else {
            trace.info(m090c47e8_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090c47e8_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090c47e8_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c47e8_6, n, value(arg));
        int ok;
        {
            CHBString s(m090c47e8_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(505, file090c47e8);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090c47e8_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090c47e8_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090c47e8_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c47e8_11, n, value(arg));
        int ok;
        {
            CHBString s(m090c47e8_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(522, file090c47e8);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090c47e8_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c47e8_14, n, value(arg));
        int ok;
        {
            CHBString s(m090c47e8_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(531, file090c47e8);
    } else {
        int n = name();
        trace.error(m090c47e8_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090c6890 __asm__("d_09d7f0a4");
extern const char file090c6890[] __asm__("s_099aab64");
extern const char m090c6890_1[] __asm__("s_099ab424");
extern const char m090c6890_2[] __asm__("s_099ab45c");
extern const char m090c6890_3[] __asm__("s_099ab490");
extern const char m090c6890_4[] __asm__("s_099ab4bc");
extern const char m090c6890_5[] __asm__("s_099ab4dc");
extern const char m090c6890_6[] __asm__("s_099ab500");
extern const char m090c6890_7[] __asm__("s_099ab530");
extern const char m090c6890_8[] __asm__("s_099ab558");
extern const char m090c6890_9[] __asm__("s_099ab57c");
extern const char m090c6890_10[] __asm__("s_099ab5a4");
extern const char m090c6890_11[] __asm__("s_099ab5d0");
extern const char m090c6890_12[] __asm__("s_099ab600");
extern const char m090c6890_13[] __asm__("s_099ab620");
extern const char m090c6890_14[] __asm__("s_099ab648");
extern const char m090c6890_15[] __asm__("s_099ab674");
extern const char m090c6890_16[] __asm__("s_099ab69c");

struct S090c6890 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090c6890");
};

void S090c6890::f(SaMsg *p)
{
    CHBTrace trace(&t090c6890);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090c6890_1, name());
        if (obj()->m_118)
            hbErrorMsg(589, file090c6890, m090c6890_2);
        else {
            trace.info(m090c6890_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090c6890_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090c6890_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c6890_6, n, value(arg));
        int ok;
        {
            CHBString s(m090c6890_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(609, file090c6890);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090c6890_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090c6890_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090c6890_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c6890_11, n, value(arg));
        int ok;
        {
            CHBString s(m090c6890_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(626, file090c6890);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090c6890_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c6890_14, n, value(arg));
        int ok;
        {
            CHBString s(m090c6890_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(635, file090c6890);
    } else {
        int n = name();
        trace.error(m090c6890_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090c96e4 __asm__("d_09d7f144");
extern const char file090c96e4[] __asm__("s_099ac0d4");
extern const char m090c96e4_1[] __asm__("s_099ac868");
extern const char m090c96e4_2[] __asm__("s_099ac8a0");
extern const char m090c96e4_3[] __asm__("s_099ac8d4");
extern const char m090c96e4_4[] __asm__("s_099ac900");
extern const char m090c96e4_5[] __asm__("s_099ac920");
extern const char m090c96e4_6[] __asm__("s_099ac944");
extern const char m090c96e4_7[] __asm__("s_099ac974");
extern const char m090c96e4_8[] __asm__("s_099ac99c");
extern const char m090c96e4_9[] __asm__("s_099ac9c0");
extern const char m090c96e4_10[] __asm__("s_099ac9e8");
extern const char m090c96e4_11[] __asm__("s_099aca14");
extern const char m090c96e4_12[] __asm__("s_099aca44");
extern const char m090c96e4_13[] __asm__("s_099aca64");
extern const char m090c96e4_14[] __asm__("s_099aca8c");
extern const char m090c96e4_15[] __asm__("s_099acab8");
extern const char m090c96e4_16[] __asm__("s_099acae0");

struct S090c96e4 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090c96e4");
};

void S090c96e4::f(SaMsg *p)
{
    CHBTrace trace(&t090c96e4);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090c96e4_1, name());
        if (obj()->m_118)
            hbErrorMsg(432, file090c96e4, m090c96e4_2);
        else {
            trace.info(m090c96e4_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090c96e4_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090c96e4_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c96e4_6, n, value(arg));
        int ok;
        {
            CHBString s(m090c96e4_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(452, file090c96e4);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090c96e4_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090c96e4_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090c96e4_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c96e4_11, n, value(arg));
        int ok;
        {
            CHBString s(m090c96e4_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(469, file090c96e4);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090c96e4_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090c96e4_14, n, value(arg));
        int ok;
        {
            CHBString s(m090c96e4_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(478, file090c96e4);
    } else {
        int n = name();
        trace.error(m090c96e4_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090cba58 __asm__("d_09d7f1e4");
extern const char file090cba58[] __asm__("s_099ad404");
extern const char m090cba58_1[] __asm__("s_099ad554");
extern const char m090cba58_2[] __asm__("s_099ad58c");
extern const char m090cba58_3[] __asm__("s_099ad5c0");
extern const char m090cba58_4[] __asm__("s_099ad5ec");
extern const char m090cba58_5[] __asm__("s_099ad60c");
extern const char m090cba58_6[] __asm__("s_099ad630");
extern const char m090cba58_7[] __asm__("s_099ad660");
extern const char m090cba58_8[] __asm__("s_099ad688");
extern const char m090cba58_9[] __asm__("s_099ad6ac");
extern const char m090cba58_10[] __asm__("s_099ad6d4");
extern const char m090cba58_11[] __asm__("s_099ad700");
extern const char m090cba58_12[] __asm__("s_099ad730");
extern const char m090cba58_13[] __asm__("s_099ad750");
extern const char m090cba58_14[] __asm__("s_099ad778");
extern const char m090cba58_15[] __asm__("s_099ad7a4");
extern const char m090cba58_16[] __asm__("s_099ad7cc");

struct S090cba58 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090cba58");
};

void S090cba58::f(SaMsg *p)
{
    CHBTrace trace(&t090cba58);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090cba58_1, name());
        if (obj()->m_118)
            hbErrorMsg(433, file090cba58, m090cba58_2);
        else {
            trace.info(m090cba58_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090cba58_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090cba58_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090cba58_6, n, value(arg));
        int ok;
        {
            CHBString s(m090cba58_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(453, file090cba58);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090cba58_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090cba58_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090cba58_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090cba58_11, n, value(arg));
        int ok;
        {
            CHBString s(m090cba58_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(470, file090cba58);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090cba58_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090cba58_14, n, value(arg));
        int ok;
        {
            CHBString s(m090cba58_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(479, file090cba58);
    } else {
        int n = name();
        trace.error(m090cba58_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090ced08 __asm__("d_09d7f284");
extern const char file090ced08[] __asm__("s_099adcf4");
extern const char m090ced08_1[] __asm__("s_099aeb88");
extern const char m090ced08_2[] __asm__("s_099aebc0");
extern const char m090ced08_3[] __asm__("s_099aebf4");
extern const char m090ced08_4[] __asm__("s_099aec20");
extern const char m090ced08_5[] __asm__("s_099aec40");
extern const char m090ced08_6[] __asm__("s_099aec64");
extern const char m090ced08_7[] __asm__("s_099aec94");
extern const char m090ced08_8[] __asm__("s_099aecbc");
extern const char m090ced08_9[] __asm__("s_099aece0");
extern const char m090ced08_10[] __asm__("s_099aed08");
extern const char m090ced08_11[] __asm__("s_099aed34");
extern const char m090ced08_12[] __asm__("s_099aed64");
extern const char m090ced08_13[] __asm__("s_099aed84");
extern const char m090ced08_14[] __asm__("s_099aedac");
extern const char m090ced08_15[] __asm__("s_099aedd8");
extern const char m090ced08_16[] __asm__("s_099aee00");

struct S090ced08 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090ced08");
};

void S090ced08::f(SaMsg *p)
{
    CHBTrace trace(&t090ced08);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090ced08_1, name());
        if (obj()->m_118)
            hbErrorMsg(1901, file090ced08, m090ced08_2);
        else {
            trace.info(m090ced08_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090ced08_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090ced08_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ced08_6, n, value(arg));
        int ok;
        {
            CHBString s(m090ced08_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1921, file090ced08);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090ced08_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090ced08_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090ced08_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ced08_11, n, value(arg));
        int ok;
        {
            CHBString s(m090ced08_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1938, file090ced08);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090ced08_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ced08_14, n, value(arg));
        int ok;
        {
            CHBString s(m090ced08_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1947, file090ced08);
    } else {
        int n = name();
        trace.error(m090ced08_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090d37d0 __asm__("d_09d7f324");
extern const char file090d37d0[] __asm__("s_099afe88");
extern const char m090d37d0_1[] __asm__("s_099b089c");
extern const char m090d37d0_2[] __asm__("s_099b08d4");
extern const char m090d37d0_3[] __asm__("s_099b0908");
extern const char m090d37d0_4[] __asm__("s_099b0934");
extern const char m090d37d0_5[] __asm__("s_099b0954");
extern const char m090d37d0_6[] __asm__("s_099b0978");
extern const char m090d37d0_7[] __asm__("s_099b09a8");
extern const char m090d37d0_8[] __asm__("s_099b09d0");
extern const char m090d37d0_9[] __asm__("s_099b09f4");
extern const char m090d37d0_10[] __asm__("s_099b0a1c");
extern const char m090d37d0_11[] __asm__("s_099b0a48");
extern const char m090d37d0_12[] __asm__("s_099b0a78");
extern const char m090d37d0_13[] __asm__("s_099b0a98");
extern const char m090d37d0_14[] __asm__("s_099b0ac0");
extern const char m090d37d0_15[] __asm__("s_099b0aec");
extern const char m090d37d0_16[] __asm__("s_099b0b14");

struct S090d37d0 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090d37d0");
};

void S090d37d0::f(SaMsg *p)
{
    CHBTrace trace(&t090d37d0);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090d37d0_1, name());
        if (obj()->m_118)
            hbErrorMsg(1226, file090d37d0, m090d37d0_2);
        else {
            trace.info(m090d37d0_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090d37d0_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090d37d0_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d37d0_6, n, value(arg));
        int ok;
        {
            CHBString s(m090d37d0_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1246, file090d37d0);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090d37d0_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090d37d0_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090d37d0_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d37d0_11, n, value(arg));
        int ok;
        {
            CHBString s(m090d37d0_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1263, file090d37d0);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090d37d0_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d37d0_14, n, value(arg));
        int ok;
        {
            CHBString s(m090d37d0_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1272, file090d37d0);
    } else {
        int n = name();
        trace.error(m090d37d0_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090d6440 __asm__("d_09d7f3c4");
extern const char file090d6440[] __asm__("s_099b1720");
extern const char m090d6440_1[] __asm__("s_099b1a04");
extern const char m090d6440_2[] __asm__("s_099b1a3c");
extern const char m090d6440_3[] __asm__("s_099b1a70");
extern const char m090d6440_4[] __asm__("s_099b1a9c");
extern const char m090d6440_5[] __asm__("s_099b1abc");
extern const char m090d6440_6[] __asm__("s_099b1ae0");
extern const char m090d6440_7[] __asm__("s_099b1b10");
extern const char m090d6440_8[] __asm__("s_099b1b38");
extern const char m090d6440_9[] __asm__("s_099b1b5c");
extern const char m090d6440_10[] __asm__("s_099b1b84");
extern const char m090d6440_11[] __asm__("s_099b1bb0");
extern const char m090d6440_12[] __asm__("s_099b1be0");
extern const char m090d6440_13[] __asm__("s_099b1c00");
extern const char m090d6440_14[] __asm__("s_099b1c28");
extern const char m090d6440_15[] __asm__("s_099b1c54");
extern const char m090d6440_16[] __asm__("s_099b1c7c");

struct S090d6440 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090d6440");
};

void S090d6440::f(SaMsg *p)
{
    CHBTrace trace(&t090d6440);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090d6440_1, name());
        if (obj()->m_118)
            hbErrorMsg(439, file090d6440, m090d6440_2);
        else {
            trace.info(m090d6440_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090d6440_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090d6440_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d6440_6, n, value(arg));
        int ok;
        {
            CHBString s(m090d6440_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(459, file090d6440);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090d6440_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090d6440_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090d6440_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d6440_11, n, value(arg));
        int ok;
        {
            CHBString s(m090d6440_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(476, file090d6440);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090d6440_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090d6440_14, n, value(arg));
        int ok;
        {
            CHBString s(m090d6440_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(485, file090d6440);
    } else {
        int n = name();
        trace.error(m090d6440_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090dd83c __asm__("d_09d7f464");
extern const char file090dd83c[] __asm__("s_099b22c8");
extern const char m090dd83c_1[] __asm__("s_099b5aa8");
extern const char m090dd83c_2[] __asm__("s_099b5ae0");
extern const char m090dd83c_3[] __asm__("s_099b5b14");
extern const char m090dd83c_4[] __asm__("s_099b5b40");
extern const char m090dd83c_5[] __asm__("s_099b5b60");
extern const char m090dd83c_6[] __asm__("s_099b5b84");
extern const char m090dd83c_7[] __asm__("s_099b5bb4");
extern const char m090dd83c_8[] __asm__("s_099b5bdc");
extern const char m090dd83c_9[] __asm__("s_099b5c00");
extern const char m090dd83c_10[] __asm__("s_099b5c28");
extern const char m090dd83c_11[] __asm__("s_099b5c54");
extern const char m090dd83c_12[] __asm__("s_099b5c84");
extern const char m090dd83c_13[] __asm__("s_099b5ca4");
extern const char m090dd83c_14[] __asm__("s_099b5ccc");
extern const char m090dd83c_15[] __asm__("s_099b5cf8");
extern const char m090dd83c_16[] __asm__("s_099b5d20");

struct S090dd83c : SaBase {
    void f(SaMsg *p) __asm__("FUN_090dd83c");
};

void S090dd83c::f(SaMsg *p)
{
    CHBTrace trace(&t090dd83c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090dd83c_1, name());
        if (obj()->m_118)
            hbErrorMsg(4546, file090dd83c, m090dd83c_2);
        else {
            trace.info(m090dd83c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090dd83c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090dd83c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090dd83c_6, n, value(arg));
        int ok;
        {
            CHBString s(m090dd83c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(4566, file090dd83c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090dd83c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090dd83c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090dd83c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090dd83c_11, n, value(arg));
        int ok;
        {
            CHBString s(m090dd83c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(4583, file090dd83c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090dd83c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090dd83c_14, n, value(arg));
        int ok;
        {
            CHBString s(m090dd83c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(4592, file090dd83c);
    } else {
        int n = name();
        trace.error(m090dd83c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090e8118 __asm__("d_09d7f504");
extern const char file090e8118[] __asm__("s_099b8af0");
extern const char m090e8118_1[] __asm__("s_099b8cc0");
extern const char m090e8118_2[] __asm__("s_099b8cf8");
extern const char m090e8118_3[] __asm__("s_099b8d2c");
extern const char m090e8118_4[] __asm__("s_099b8d58");
extern const char m090e8118_5[] __asm__("s_099b8d78");
extern const char m090e8118_6[] __asm__("s_099b8d9c");
extern const char m090e8118_7[] __asm__("s_099b8dcc");
extern const char m090e8118_8[] __asm__("s_099b8df4");
extern const char m090e8118_9[] __asm__("s_099b8e18");
extern const char m090e8118_10[] __asm__("s_099b8e40");
extern const char m090e8118_11[] __asm__("s_099b8e6c");
extern const char m090e8118_12[] __asm__("s_099b8e9c");
extern const char m090e8118_13[] __asm__("s_099b8ebc");
extern const char m090e8118_14[] __asm__("s_099b8ee4");
extern const char m090e8118_15[] __asm__("s_099b8f10");
extern const char m090e8118_16[] __asm__("s_099b8f38");

struct S090e8118 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090e8118");
};

void S090e8118::f(SaMsg *p)
{
    CHBTrace trace(&t090e8118);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090e8118_1, name());
        if (obj()->m_118)
            hbErrorMsg(314, file090e8118, m090e8118_2);
        else {
            trace.info(m090e8118_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090e8118_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090e8118_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e8118_6, n, value(arg));
        int ok;
        {
            CHBString s(m090e8118_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(334, file090e8118);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090e8118_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090e8118_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090e8118_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e8118_11, n, value(arg));
        int ok;
        {
            CHBString s(m090e8118_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(351, file090e8118);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090e8118_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e8118_14, n, value(arg));
        int ok;
        {
            CHBString s(m090e8118_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(360, file090e8118);
    } else {
        int n = name();
        trace.error(m090e8118_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090e9648 __asm__("d_09d7f5a4");
extern const char file090e9648[] __asm__("s_099b9518");
extern const char m090e9648_1[] __asm__("s_099b9660");
extern const char m090e9648_2[] __asm__("s_099b9698");
extern const char m090e9648_3[] __asm__("s_099b96cc");
extern const char m090e9648_4[] __asm__("s_099b96f8");
extern const char m090e9648_5[] __asm__("s_099b9718");
extern const char m090e9648_6[] __asm__("s_099b973c");
extern const char m090e9648_7[] __asm__("s_099b976c");
extern const char m090e9648_8[] __asm__("s_099b9794");
extern const char m090e9648_9[] __asm__("s_099b97b8");
extern const char m090e9648_10[] __asm__("s_099b97e0");
extern const char m090e9648_11[] __asm__("s_099b980c");
extern const char m090e9648_12[] __asm__("s_099b983c");
extern const char m090e9648_13[] __asm__("s_099b985c");
extern const char m090e9648_14[] __asm__("s_099b9884");
extern const char m090e9648_15[] __asm__("s_099b98b0");
extern const char m090e9648_16[] __asm__("s_099b98d8");

struct S090e9648 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090e9648");
};

void S090e9648::f(SaMsg *p)
{
    CHBTrace trace(&t090e9648);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090e9648_1, name());
        if (obj()->m_118)
            hbErrorMsg(306, file090e9648, m090e9648_2);
        else {
            trace.info(m090e9648_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090e9648_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090e9648_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e9648_6, n, value(arg));
        int ok;
        {
            CHBString s(m090e9648_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(326, file090e9648);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090e9648_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090e9648_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090e9648_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e9648_11, n, value(arg));
        int ok;
        {
            CHBString s(m090e9648_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(343, file090e9648);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090e9648_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090e9648_14, n, value(arg));
        int ok;
        {
            CHBString s(m090e9648_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(352, file090e9648);
    } else {
        int n = name();
        trace.error(m090e9648_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090eb320 __asm__("d_09d7f644");
extern const char file090eb320[] __asm__("s_099b9dd0");
extern const char m090eb320_1[] __asm__("s_099ba6f4");
extern const char m090eb320_2[] __asm__("s_099ba72c");
extern const char m090eb320_3[] __asm__("s_099ba760");
extern const char m090eb320_4[] __asm__("s_099ba78c");
extern const char m090eb320_5[] __asm__("s_099ba7ac");
extern const char m090eb320_6[] __asm__("s_099ba7d0");
extern const char m090eb320_7[] __asm__("s_099ba800");
extern const char m090eb320_8[] __asm__("s_099ba828");
extern const char m090eb320_9[] __asm__("s_099ba84c");
extern const char m090eb320_10[] __asm__("s_099ba874");
extern const char m090eb320_11[] __asm__("s_099ba8a0");
extern const char m090eb320_12[] __asm__("s_099ba8d0");
extern const char m090eb320_13[] __asm__("s_099ba8f0");
extern const char m090eb320_14[] __asm__("s_099ba918");
extern const char m090eb320_15[] __asm__("s_099ba944");
extern const char m090eb320_16[] __asm__("s_099ba96c");

struct S090eb320 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090eb320");
};

void S090eb320::f(SaMsg *p)
{
    CHBTrace trace(&t090eb320);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090eb320_1, name());
        if (obj()->m_118)
            hbErrorMsg(540, file090eb320, m090eb320_2);
        else {
            trace.info(m090eb320_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090eb320_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090eb320_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090eb320_6, n, value(arg));
        int ok;
        {
            CHBString s(m090eb320_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(560, file090eb320);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090eb320_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090eb320_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090eb320_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090eb320_11, n, value(arg));
        int ok;
        {
            CHBString s(m090eb320_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(577, file090eb320);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090eb320_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090eb320_14, n, value(arg));
        int ok;
        {
            CHBString s(m090eb320_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(586, file090eb320);
    } else {
        int n = name();
        trace.error(m090eb320_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090ee254 __asm__("d_09d7f6e4");
extern const char file090ee254[] __asm__("s_099bb444");
extern const char m090ee254_1[] __asm__("s_099bb620");
extern const char m090ee254_2[] __asm__("s_099bb658");
extern const char m090ee254_3[] __asm__("s_099bb68c");
extern const char m090ee254_4[] __asm__("s_099bb6b8");
extern const char m090ee254_5[] __asm__("s_099bb6d8");
extern const char m090ee254_6[] __asm__("s_099bb6fc");
extern const char m090ee254_7[] __asm__("s_099bb72c");
extern const char m090ee254_8[] __asm__("s_099bb754");
extern const char m090ee254_9[] __asm__("s_099bb778");
extern const char m090ee254_10[] __asm__("s_099bb7a0");
extern const char m090ee254_11[] __asm__("s_099bb7cc");
extern const char m090ee254_12[] __asm__("s_099bb7fc");
extern const char m090ee254_13[] __asm__("s_099bb81c");
extern const char m090ee254_14[] __asm__("s_099bb844");
extern const char m090ee254_15[] __asm__("s_099bb870");
extern const char m090ee254_16[] __asm__("s_099bb898");

struct S090ee254 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090ee254");
};

void S090ee254::f(SaMsg *p)
{
    CHBTrace trace(&t090ee254);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090ee254_1, name());
        if (obj()->m_118)
            hbErrorMsg(324, file090ee254, m090ee254_2);
        else {
            trace.info(m090ee254_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090ee254_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090ee254_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ee254_6, n, value(arg));
        int ok;
        {
            CHBString s(m090ee254_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(344, file090ee254);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090ee254_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090ee254_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090ee254_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ee254_11, n, value(arg));
        int ok;
        {
            CHBString s(m090ee254_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(361, file090ee254);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090ee254_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ee254_14, n, value(arg));
        int ok;
        {
            CHBString s(m090ee254_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(370, file090ee254);
    } else {
        int n = name();
        trace.error(m090ee254_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090f01d4 __asm__("d_09d7f784");
extern const char file090f01d4[] __asm__("s_099bbe34");
extern const char m090f01d4_1[] __asm__("s_099bc8b8");
extern const char m090f01d4_2[] __asm__("s_099bc8f0");
extern const char m090f01d4_3[] __asm__("s_099bc924");
extern const char m090f01d4_4[] __asm__("s_099bc950");
extern const char m090f01d4_5[] __asm__("s_099bc970");
extern const char m090f01d4_6[] __asm__("s_099bc994");
extern const char m090f01d4_7[] __asm__("s_099bc9c4");
extern const char m090f01d4_8[] __asm__("s_099bc9ec");
extern const char m090f01d4_9[] __asm__("s_099bca10");
extern const char m090f01d4_10[] __asm__("s_099bca38");
extern const char m090f01d4_11[] __asm__("s_099bca64");
extern const char m090f01d4_12[] __asm__("s_099bca94");
extern const char m090f01d4_13[] __asm__("s_099bcab4");
extern const char m090f01d4_14[] __asm__("s_099bcadc");
extern const char m090f01d4_15[] __asm__("s_099bcb08");
extern const char m090f01d4_16[] __asm__("s_099bcb30");

struct S090f01d4 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090f01d4");
};

void S090f01d4::f(SaMsg *p)
{
    CHBTrace trace(&t090f01d4);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090f01d4_1, name());
        if (obj()->m_118)
            hbErrorMsg(738, file090f01d4, m090f01d4_2);
        else {
            trace.info(m090f01d4_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090f01d4_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090f01d4_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f01d4_6, n, value(arg));
        int ok;
        {
            CHBString s(m090f01d4_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(758, file090f01d4);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090f01d4_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090f01d4_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090f01d4_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f01d4_11, n, value(arg));
        int ok;
        {
            CHBString s(m090f01d4_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(775, file090f01d4);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090f01d4_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f01d4_14, n, value(arg));
        int ok;
        {
            CHBString s(m090f01d4_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(784, file090f01d4);
    } else {
        int n = name();
        trace.error(m090f01d4_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090f3350 __asm__("d_09d7f824");
extern const char file090f3350[] __asm__("s_099bd760");
extern const char m090f3350_1[] __asm__("s_099bdbcc");
extern const char m090f3350_2[] __asm__("s_099bdc04");
extern const char m090f3350_3[] __asm__("s_099bdc38");
extern const char m090f3350_4[] __asm__("s_099bdc64");
extern const char m090f3350_5[] __asm__("s_099bdc84");
extern const char m090f3350_6[] __asm__("s_099bdca8");
extern const char m090f3350_7[] __asm__("s_099bdcd8");
extern const char m090f3350_8[] __asm__("s_099bdd00");
extern const char m090f3350_9[] __asm__("s_099bdd24");
extern const char m090f3350_10[] __asm__("s_099bdd4c");
extern const char m090f3350_11[] __asm__("s_099bdd78");
extern const char m090f3350_12[] __asm__("s_099bdda8");
extern const char m090f3350_13[] __asm__("s_099bddc8");
extern const char m090f3350_14[] __asm__("s_099bddf0");
extern const char m090f3350_15[] __asm__("s_099bde1c");
extern const char m090f3350_16[] __asm__("s_099bde44");

struct S090f3350 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090f3350");
};

void S090f3350::f(SaMsg *p)
{
    CHBTrace trace(&t090f3350);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090f3350_1, name());
        if (obj()->m_118)
            hbErrorMsg(1037, file090f3350, m090f3350_2);
        else {
            trace.info(m090f3350_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090f3350_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090f3350_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f3350_6, n, value(arg));
        int ok;
        {
            CHBString s(m090f3350_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1057, file090f3350);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090f3350_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090f3350_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090f3350_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f3350_11, n, value(arg));
        int ok;
        {
            CHBString s(m090f3350_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1074, file090f3350);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090f3350_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f3350_14, n, value(arg));
        int ok;
        {
            CHBString s(m090f3350_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1083, file090f3350);
    } else {
        int n = name();
        trace.error(m090f3350_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090f5e08 __asm__("d_09d7f8c4");
extern const char file090f5e08[] __asm__("s_099be644");
extern const char m090f5e08_1[] __asm__("s_099bed94");
extern const char m090f5e08_2[] __asm__("s_099bedcc");
extern const char m090f5e08_3[] __asm__("s_099bee00");
extern const char m090f5e08_4[] __asm__("s_099bee2c");
extern const char m090f5e08_5[] __asm__("s_099bee4c");
extern const char m090f5e08_6[] __asm__("s_099bee70");
extern const char m090f5e08_7[] __asm__("s_099beea0");
extern const char m090f5e08_8[] __asm__("s_099beec8");
extern const char m090f5e08_9[] __asm__("s_099beeec");
extern const char m090f5e08_10[] __asm__("s_099bef14");
extern const char m090f5e08_11[] __asm__("s_099bef40");
extern const char m090f5e08_12[] __asm__("s_099bef70");
extern const char m090f5e08_13[] __asm__("s_099bef90");
extern const char m090f5e08_14[] __asm__("s_099befb8");
extern const char m090f5e08_15[] __asm__("s_099befe4");
extern const char m090f5e08_16[] __asm__("s_099bf00c");

struct S090f5e08 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090f5e08");
};

void S090f5e08::f(SaMsg *p)
{
    CHBTrace trace(&t090f5e08);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090f5e08_1, name());
        if (obj()->m_118)
            hbErrorMsg(1149, file090f5e08, m090f5e08_2);
        else {
            trace.info(m090f5e08_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090f5e08_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090f5e08_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f5e08_6, n, value(arg));
        int ok;
        {
            CHBString s(m090f5e08_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1169, file090f5e08);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090f5e08_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090f5e08_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090f5e08_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f5e08_11, n, value(arg));
        int ok;
        {
            CHBString s(m090f5e08_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1186, file090f5e08);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090f5e08_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f5e08_14, n, value(arg));
        int ok;
        {
            CHBString s(m090f5e08_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1195, file090f5e08);
    } else {
        int n = name();
        trace.error(m090f5e08_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090f9ee0 __asm__("d_09d7f964");
extern const char file090f9ee0[] __asm__("s_099bfa28");
extern const char m090f9ee0_1[] __asm__("s_099c0b20");
extern const char m090f9ee0_2[] __asm__("s_099c0b58");
extern const char m090f9ee0_3[] __asm__("s_099c0b8c");
extern const char m090f9ee0_4[] __asm__("s_099c0bb8");
extern const char m090f9ee0_5[] __asm__("s_099c0bd8");
extern const char m090f9ee0_6[] __asm__("s_099c0bfc");
extern const char m090f9ee0_7[] __asm__("s_099c0c2c");
extern const char m090f9ee0_8[] __asm__("s_099c0c54");
extern const char m090f9ee0_9[] __asm__("s_099c0c78");
extern const char m090f9ee0_10[] __asm__("s_099c0ca0");
extern const char m090f9ee0_11[] __asm__("s_099c0ccc");
extern const char m090f9ee0_12[] __asm__("s_099c0cfc");
extern const char m090f9ee0_13[] __asm__("s_099c0d1c");
extern const char m090f9ee0_14[] __asm__("s_099c0d44");
extern const char m090f9ee0_15[] __asm__("s_099c0d70");
extern const char m090f9ee0_16[] __asm__("s_099c0d98");

struct S090f9ee0 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090f9ee0");
};

void S090f9ee0::f(SaMsg *p)
{
    CHBTrace trace(&t090f9ee0);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090f9ee0_1, name());
        if (obj()->m_118)
            hbErrorMsg(1766, file090f9ee0, m090f9ee0_2);
        else {
            trace.info(m090f9ee0_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090f9ee0_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090f9ee0_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f9ee0_6, n, value(arg));
        int ok;
        {
            CHBString s(m090f9ee0_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1786, file090f9ee0);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090f9ee0_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090f9ee0_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090f9ee0_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f9ee0_11, n, value(arg));
        int ok;
        {
            CHBString s(m090f9ee0_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1803, file090f9ee0);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090f9ee0_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090f9ee0_14, n, value(arg));
        int ok;
        {
            CHBString s(m090f9ee0_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1812, file090f9ee0);
    } else {
        int n = name();
        trace.error(m090f9ee0_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090fe188 __asm__("d_09d7fa04");
extern const char file090fe188[] __asm__("s_099c1f68");
extern const char m090fe188_1[] __asm__("s_099c215c");
extern const char m090fe188_2[] __asm__("s_099c2194");
extern const char m090fe188_3[] __asm__("s_099c21c8");
extern const char m090fe188_4[] __asm__("s_099c21f4");
extern const char m090fe188_5[] __asm__("s_099c2214");
extern const char m090fe188_6[] __asm__("s_099c2238");
extern const char m090fe188_7[] __asm__("s_099c2268");
extern const char m090fe188_8[] __asm__("s_099c2290");
extern const char m090fe188_9[] __asm__("s_099c22b4");
extern const char m090fe188_10[] __asm__("s_099c22dc");
extern const char m090fe188_11[] __asm__("s_099c2308");
extern const char m090fe188_12[] __asm__("s_099c2338");
extern const char m090fe188_13[] __asm__("s_099c2358");
extern const char m090fe188_14[] __asm__("s_099c2380");
extern const char m090fe188_15[] __asm__("s_099c23ac");
extern const char m090fe188_16[] __asm__("s_099c23d4");

struct S090fe188 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090fe188");
};

void S090fe188::f(SaMsg *p)
{
    CHBTrace trace(&t090fe188);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090fe188_1, name());
        if (obj()->m_118)
            hbErrorMsg(354, file090fe188, m090fe188_2);
        else {
            trace.info(m090fe188_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090fe188_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090fe188_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090fe188_6, n, value(arg));
        int ok;
        {
            CHBString s(m090fe188_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(374, file090fe188);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090fe188_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090fe188_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090fe188_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090fe188_11, n, value(arg));
        int ok;
        {
            CHBString s(m090fe188_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(391, file090fe188);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090fe188_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090fe188_14, n, value(arg));
        int ok;
        {
            CHBString s(m090fe188_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(400, file090fe188);
    } else {
        int n = name();
        trace.error(m090fe188_16, n, value(arg));
    }
}

extern const CHBTraceInfo t090ffd60 __asm__("d_09d7faa4");
extern const char file090ffd60[] __asm__("s_099c2944");
extern const char m090ffd60_1[] __asm__("s_099c2dcc");
extern const char m090ffd60_2[] __asm__("s_099c2e04");
extern const char m090ffd60_3[] __asm__("s_099c2e38");
extern const char m090ffd60_4[] __asm__("s_099c2e64");
extern const char m090ffd60_5[] __asm__("s_099c2e84");
extern const char m090ffd60_6[] __asm__("s_099c2ea8");
extern const char m090ffd60_7[] __asm__("s_099c2ed8");
extern const char m090ffd60_8[] __asm__("s_099c2f00");
extern const char m090ffd60_9[] __asm__("s_099c2f24");
extern const char m090ffd60_10[] __asm__("s_099c2f4c");
extern const char m090ffd60_11[] __asm__("s_099c2f78");
extern const char m090ffd60_12[] __asm__("s_099c2fa8");
extern const char m090ffd60_13[] __asm__("s_099c2fc8");
extern const char m090ffd60_14[] __asm__("s_099c2ff0");
extern const char m090ffd60_15[] __asm__("s_099c301c");
extern const char m090ffd60_16[] __asm__("s_099c3044");

struct S090ffd60 : SaBase {
    void f(SaMsg *p) __asm__("FUN_090ffd60");
};

void S090ffd60::f(SaMsg *p)
{
    CHBTrace trace(&t090ffd60);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m090ffd60_1, name());
        if (obj()->m_118)
            hbErrorMsg(432, file090ffd60, m090ffd60_2);
        else {
            trace.info(m090ffd60_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m090ffd60_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m090ffd60_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ffd60_6, n, value(arg));
        int ok;
        {
            CHBString s(m090ffd60_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(452, file090ffd60);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m090ffd60_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m090ffd60_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m090ffd60_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ffd60_11, n, value(arg));
        int ok;
        {
            CHBString s(m090ffd60_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(469, file090ffd60);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m090ffd60_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m090ffd60_14, n, value(arg));
        int ok;
        {
            CHBString s(m090ffd60_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(478, file090ffd60);
    } else {
        int n = name();
        trace.error(m090ffd60_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09101f78 __asm__("d_09d7fb44");
extern const char file09101f78[] __asm__("s_099c3844");
extern const char m09101f78_1[] __asm__("s_099c40e8");
extern const char m09101f78_2[] __asm__("s_099c4120");
extern const char m09101f78_3[] __asm__("s_099c4154");
extern const char m09101f78_4[] __asm__("s_099c4180");
extern const char m09101f78_5[] __asm__("s_099c41a0");
extern const char m09101f78_6[] __asm__("s_099c41c4");
extern const char m09101f78_7[] __asm__("s_099c41f4");
extern const char m09101f78_8[] __asm__("s_099c421c");
extern const char m09101f78_9[] __asm__("s_099c4240");
extern const char m09101f78_10[] __asm__("s_099c4268");
extern const char m09101f78_11[] __asm__("s_099c4294");
extern const char m09101f78_12[] __asm__("s_099c42c4");
extern const char m09101f78_13[] __asm__("s_099c42e4");
extern const char m09101f78_14[] __asm__("s_099c430c");
extern const char m09101f78_15[] __asm__("s_099c4338");
extern const char m09101f78_16[] __asm__("s_099c4360");

struct S09101f78 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09101f78");
};

void S09101f78::f(SaMsg *p)
{
    CHBTrace trace(&t09101f78);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09101f78_1, name());
        if (obj()->m_118)
            hbErrorMsg(520, file09101f78, m09101f78_2);
        else {
            trace.info(m09101f78_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09101f78_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09101f78_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09101f78_6, n, value(arg));
        int ok;
        {
            CHBString s(m09101f78_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(540, file09101f78);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09101f78_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09101f78_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09101f78_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09101f78_11, n, value(arg));
        int ok;
        {
            CHBString s(m09101f78_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(557, file09101f78);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09101f78_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09101f78_14, n, value(arg));
        int ok;
        {
            CHBString s(m09101f78_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(566, file09101f78);
    } else {
        int n = name();
        trace.error(m09101f78_16, n, value(arg));
    }
}

extern const CHBTraceInfo t091043cc __asm__("d_09d7fbe4");
extern const char file091043cc[] __asm__("s_099c4dd0");
extern const char m091043cc_1[] __asm__("s_099c5188");
extern const char m091043cc_2[] __asm__("s_099c51c0");
extern const char m091043cc_3[] __asm__("s_099c51f4");
extern const char m091043cc_4[] __asm__("s_099c5220");
extern const char m091043cc_5[] __asm__("s_099c5240");
extern const char m091043cc_6[] __asm__("s_099c5264");
extern const char m091043cc_7[] __asm__("s_099c5294");
extern const char m091043cc_8[] __asm__("s_099c52bc");
extern const char m091043cc_9[] __asm__("s_099c52e0");
extern const char m091043cc_10[] __asm__("s_099c5308");
extern const char m091043cc_11[] __asm__("s_099c5334");
extern const char m091043cc_12[] __asm__("s_099c5364");
extern const char m091043cc_13[] __asm__("s_099c5384");
extern const char m091043cc_14[] __asm__("s_099c53ac");
extern const char m091043cc_15[] __asm__("s_099c53d8");
extern const char m091043cc_16[] __asm__("s_099c5400");

struct S091043cc : SaBase {
    void f(SaMsg *p) __asm__("FUN_091043cc");
};

void S091043cc::f(SaMsg *p)
{
    CHBTrace trace(&t091043cc);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m091043cc_1, name());
        if (obj()->m_118)
            hbErrorMsg(376, file091043cc, m091043cc_2);
        else {
            trace.info(m091043cc_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m091043cc_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m091043cc_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091043cc_6, n, value(arg));
        int ok;
        {
            CHBString s(m091043cc_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(396, file091043cc);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m091043cc_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m091043cc_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m091043cc_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091043cc_11, n, value(arg));
        int ok;
        {
            CHBString s(m091043cc_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(413, file091043cc);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m091043cc_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091043cc_14, n, value(arg));
        int ok;
        {
            CHBString s(m091043cc_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(422, file091043cc);
    } else {
        int n = name();
        trace.error(m091043cc_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09106454 __asm__("d_09d7fc84");
extern const char file09106454[] __asm__("s_099c5adc");
extern const char m09106454_1[] __asm__("s_099c5f00");
extern const char m09106454_2[] __asm__("s_099c5f38");
extern const char m09106454_3[] __asm__("s_099c5f6c");
extern const char m09106454_4[] __asm__("s_099c5f98");
extern const char m09106454_5[] __asm__("s_099c5fb8");
extern const char m09106454_6[] __asm__("s_099c5fdc");
extern const char m09106454_7[] __asm__("s_099c600c");
extern const char m09106454_8[] __asm__("s_099c6034");
extern const char m09106454_9[] __asm__("s_099c6058");
extern const char m09106454_10[] __asm__("s_099c6080");
extern const char m09106454_11[] __asm__("s_099c60ac");
extern const char m09106454_12[] __asm__("s_099c60dc");
extern const char m09106454_13[] __asm__("s_099c60fc");
extern const char m09106454_14[] __asm__("s_099c6124");
extern const char m09106454_15[] __asm__("s_099c6150");
extern const char m09106454_16[] __asm__("s_099c6178");

struct S09106454 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09106454");
};

void S09106454::f(SaMsg *p)
{
    CHBTrace trace(&t09106454);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09106454_1, name());
        if (obj()->m_118)
            hbErrorMsg(579, file09106454, m09106454_2);
        else {
            trace.info(m09106454_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09106454_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09106454_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09106454_6, n, value(arg));
        int ok;
        {
            CHBString s(m09106454_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(599, file09106454);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09106454_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09106454_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09106454_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09106454_11, n, value(arg));
        int ok;
        {
            CHBString s(m09106454_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(616, file09106454);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09106454_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09106454_14, n, value(arg));
        int ok;
        {
            CHBString s(m09106454_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(625, file09106454);
    } else {
        int n = name();
        trace.error(m09106454_16, n, value(arg));
    }
}

extern const CHBTraceInfo t091093b8 __asm__("d_09d7fd24");
extern const char file091093b8[] __asm__("s_099c68f8");
extern const char m091093b8_1[] __asm__("s_099c7b38");
extern const char m091093b8_2[] __asm__("s_099c7b70");
extern const char m091093b8_3[] __asm__("s_099c7ba4");
extern const char m091093b8_4[] __asm__("s_099c7bd0");
extern const char m091093b8_5[] __asm__("s_099c7bf0");
extern const char m091093b8_6[] __asm__("s_099c7c14");
extern const char m091093b8_7[] __asm__("s_099c7c44");
extern const char m091093b8_8[] __asm__("s_099c7c6c");
extern const char m091093b8_9[] __asm__("s_099c7c90");
extern const char m091093b8_10[] __asm__("s_099c7cb8");
extern const char m091093b8_11[] __asm__("s_099c7ce4");
extern const char m091093b8_12[] __asm__("s_099c7d14");
extern const char m091093b8_13[] __asm__("s_099c7d34");
extern const char m091093b8_14[] __asm__("s_099c7d5c");
extern const char m091093b8_15[] __asm__("s_099c7d88");
extern const char m091093b8_16[] __asm__("s_099c7db0");

struct S091093b8 : SaBase {
    void f(SaMsg *p) __asm__("FUN_091093b8");
};

void S091093b8::f(SaMsg *p)
{
    CHBTrace trace(&t091093b8);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m091093b8_1, name());
        if (obj()->m_118)
            hbErrorMsg(974, file091093b8, m091093b8_2);
        else {
            trace.info(m091093b8_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m091093b8_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m091093b8_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091093b8_6, n, value(arg));
        int ok;
        {
            CHBString s(m091093b8_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(994, file091093b8);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m091093b8_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m091093b8_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m091093b8_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091093b8_11, n, value(arg));
        int ok;
        {
            CHBString s(m091093b8_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1011, file091093b8);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m091093b8_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m091093b8_14, n, value(arg));
        int ok;
        {
            CHBString s(m091093b8_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1020, file091093b8);
    } else {
        int n = name();
        trace.error(m091093b8_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0910ef7c __asm__("d_09d7fdc4");
extern const char file0910ef7c[] __asm__("s_099c8f24");
extern const char m0910ef7c_1[] __asm__("s_099ca04c");
extern const char m0910ef7c_2[] __asm__("s_099ca084");
extern const char m0910ef7c_3[] __asm__("s_099ca0b8");
extern const char m0910ef7c_4[] __asm__("s_099ca0e4");
extern const char m0910ef7c_5[] __asm__("s_099ca104");
extern const char m0910ef7c_6[] __asm__("s_099ca128");
extern const char m0910ef7c_7[] __asm__("s_099ca158");
extern const char m0910ef7c_8[] __asm__("s_099ca180");
extern const char m0910ef7c_9[] __asm__("s_099ca1a4");
extern const char m0910ef7c_10[] __asm__("s_099ca1cc");
extern const char m0910ef7c_11[] __asm__("s_099ca1f8");
extern const char m0910ef7c_12[] __asm__("s_099ca228");
extern const char m0910ef7c_13[] __asm__("s_099ca248");
extern const char m0910ef7c_14[] __asm__("s_099ca270");
extern const char m0910ef7c_15[] __asm__("s_099ca29c");
extern const char m0910ef7c_16[] __asm__("s_099ca2c4");

struct S0910ef7c : SaBase {
    void f(SaMsg *p) __asm__("FUN_0910ef7c");
};

void S0910ef7c::f(SaMsg *p)
{
    CHBTrace trace(&t0910ef7c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0910ef7c_1, name());
        if (obj()->m_118)
            hbErrorMsg(2074, file0910ef7c, m0910ef7c_2);
        else {
            trace.info(m0910ef7c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0910ef7c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0910ef7c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0910ef7c_6, n, value(arg));
        int ok;
        {
            CHBString s(m0910ef7c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(2094, file0910ef7c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0910ef7c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0910ef7c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0910ef7c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0910ef7c_11, n, value(arg));
        int ok;
        {
            CHBString s(m0910ef7c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(2111, file0910ef7c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0910ef7c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0910ef7c_14, n, value(arg));
        int ok;
        {
            CHBString s(m0910ef7c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(2120, file0910ef7c);
    } else {
        int n = name();
        trace.error(m0910ef7c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0911315c __asm__("d_09d7fe64");
extern const char file0911315c[] __asm__("s_099cb4cc");
extern const char m0911315c_1[] __asm__("s_099cb79c");
extern const char m0911315c_2[] __asm__("s_099cb7d4");
extern const char m0911315c_3[] __asm__("s_099cb808");
extern const char m0911315c_4[] __asm__("s_099cb834");
extern const char m0911315c_5[] __asm__("s_099cb854");
extern const char m0911315c_6[] __asm__("s_099cb878");
extern const char m0911315c_7[] __asm__("s_099cb8a8");
extern const char m0911315c_8[] __asm__("s_099cb8d0");
extern const char m0911315c_9[] __asm__("s_099cb8f4");
extern const char m0911315c_10[] __asm__("s_099cb91c");
extern const char m0911315c_11[] __asm__("s_099cb948");
extern const char m0911315c_12[] __asm__("s_099cb978");
extern const char m0911315c_13[] __asm__("s_099cb998");
extern const char m0911315c_14[] __asm__("s_099cb9c0");
extern const char m0911315c_15[] __asm__("s_099cb9ec");
extern const char m0911315c_16[] __asm__("s_099cba14");

struct S0911315c : SaBase {
    void f(SaMsg *p) __asm__("FUN_0911315c");
};

void S0911315c::f(SaMsg *p)
{
    CHBTrace trace(&t0911315c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0911315c_1, name());
        if (obj()->m_118)
            hbErrorMsg(786, file0911315c, m0911315c_2);
        else {
            trace.info(m0911315c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0911315c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0911315c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911315c_6, n, value(arg));
        int ok;
        {
            CHBString s(m0911315c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(806, file0911315c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0911315c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0911315c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0911315c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911315c_11, n, value(arg));
        int ok;
        {
            CHBString s(m0911315c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(823, file0911315c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0911315c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911315c_14, n, value(arg));
        int ok;
        {
            CHBString s(m0911315c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(832, file0911315c);
    } else {
        int n = name();
        trace.error(m0911315c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09115478 __asm__("d_09d7ff04");
extern const char file09115478[] __asm__("s_099cc09c");
extern const char m09115478_1[] __asm__("s_099cc660");
extern const char m09115478_2[] __asm__("s_099cc698");
extern const char m09115478_3[] __asm__("s_099cc6cc");
extern const char m09115478_4[] __asm__("s_099cc6f8");
extern const char m09115478_5[] __asm__("s_099cc718");
extern const char m09115478_6[] __asm__("s_099cc73c");
extern const char m09115478_7[] __asm__("s_099cc76c");
extern const char m09115478_8[] __asm__("s_099cc794");
extern const char m09115478_9[] __asm__("s_099cc7b8");
extern const char m09115478_10[] __asm__("s_099cc7e0");
extern const char m09115478_11[] __asm__("s_099cc80c");
extern const char m09115478_12[] __asm__("s_099cc83c");
extern const char m09115478_13[] __asm__("s_099cc85c");
extern const char m09115478_14[] __asm__("s_099cc884");
extern const char m09115478_15[] __asm__("s_099cc8b0");
extern const char m09115478_16[] __asm__("s_099cc8d8");

struct S09115478 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09115478");
};

void S09115478::f(SaMsg *p)
{
    CHBTrace trace(&t09115478);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09115478_1, name());
        if (obj()->m_118)
            hbErrorMsg(576, file09115478, m09115478_2);
        else {
            trace.info(m09115478_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09115478_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09115478_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09115478_6, n, value(arg));
        int ok;
        {
            CHBString s(m09115478_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(596, file09115478);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09115478_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09115478_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09115478_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09115478_11, n, value(arg));
        int ok;
        {
            CHBString s(m09115478_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(613, file09115478);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09115478_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09115478_14, n, value(arg));
        int ok;
        {
            CHBString s(m09115478_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(622, file09115478);
    } else {
        int n = name();
        trace.error(m09115478_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09117888 __asm__("d_09d7ffa4");
extern const char file09117888[] __asm__("s_099cd268");
extern const char m09117888_1[] __asm__("s_099cd484");
extern const char m09117888_2[] __asm__("s_099cd4bc");
extern const char m09117888_3[] __asm__("s_099cd4f0");
extern const char m09117888_4[] __asm__("s_099cd51c");
extern const char m09117888_5[] __asm__("s_099cd53c");
extern const char m09117888_6[] __asm__("s_099cd560");
extern const char m09117888_7[] __asm__("s_099cd590");
extern const char m09117888_8[] __asm__("s_099cd5b8");
extern const char m09117888_9[] __asm__("s_099cd5dc");
extern const char m09117888_10[] __asm__("s_099cd604");
extern const char m09117888_11[] __asm__("s_099cd630");
extern const char m09117888_12[] __asm__("s_099cd660");
extern const char m09117888_13[] __asm__("s_099cd680");
extern const char m09117888_14[] __asm__("s_099cd6a8");
extern const char m09117888_15[] __asm__("s_099cd6d4");
extern const char m09117888_16[] __asm__("s_099cd6fc");

struct S09117888 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09117888");
};

void S09117888::f(SaMsg *p)
{
    CHBTrace trace(&t09117888);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09117888_1, name());
        if (obj()->m_118)
            hbErrorMsg(345, file09117888, m09117888_2);
        else {
            trace.info(m09117888_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09117888_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09117888_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09117888_6, n, value(arg));
        int ok;
        {
            CHBString s(m09117888_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(365, file09117888);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09117888_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09117888_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09117888_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09117888_11, n, value(arg));
        int ok;
        {
            CHBString s(m09117888_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(382, file09117888);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09117888_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09117888_14, n, value(arg));
        int ok;
        {
            CHBString s(m09117888_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(391, file09117888);
    } else {
        int n = name();
        trace.error(m09117888_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0911a87c __asm__("d_09d80044");
extern const char file0911a87c[] __asm__("s_099cdd18");
extern const char m0911a87c_1[] __asm__("s_099ce930");
extern const char m0911a87c_2[] __asm__("s_099ce968");
extern const char m0911a87c_3[] __asm__("s_099ce99c");
extern const char m0911a87c_4[] __asm__("s_099ce9c8");
extern const char m0911a87c_5[] __asm__("s_099ce9e8");
extern const char m0911a87c_6[] __asm__("s_099cea0c");
extern const char m0911a87c_7[] __asm__("s_099cea3c");
extern const char m0911a87c_8[] __asm__("s_099cea64");
extern const char m0911a87c_9[] __asm__("s_099cea88");
extern const char m0911a87c_10[] __asm__("s_099ceab0");
extern const char m0911a87c_11[] __asm__("s_099ceadc");
extern const char m0911a87c_12[] __asm__("s_099ceb0c");
extern const char m0911a87c_13[] __asm__("s_099ceb2c");
extern const char m0911a87c_14[] __asm__("s_099ceb54");
extern const char m0911a87c_15[] __asm__("s_099ceb80");
extern const char m0911a87c_16[] __asm__("s_099ceba8");

struct S0911a87c : SaBase {
    void f(SaMsg *p) __asm__("FUN_0911a87c");
};

void S0911a87c::f(SaMsg *p)
{
    CHBTrace trace(&t0911a87c);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0911a87c_1, name());
        if (obj()->m_118)
            hbErrorMsg(1578, file0911a87c, m0911a87c_2);
        else {
            trace.info(m0911a87c_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0911a87c_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0911a87c_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911a87c_6, n, value(arg));
        int ok;
        {
            CHBString s(m0911a87c_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(1598, file0911a87c);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0911a87c_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0911a87c_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0911a87c_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911a87c_11, n, value(arg));
        int ok;
        {
            CHBString s(m0911a87c_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(1615, file0911a87c);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0911a87c_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911a87c_14, n, value(arg));
        int ok;
        {
            CHBString s(m0911a87c_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(1624, file0911a87c);
    } else {
        int n = name();
        trace.error(m0911a87c_16, n, value(arg));
    }
}

extern const CHBTraceInfo t0911e0ac __asm__("d_09d800e4");
extern const char file0911e0ac[] __asm__("s_099cfa14");
extern const char m0911e0ac_1[] __asm__("s_099d011c");
extern const char m0911e0ac_2[] __asm__("s_099d0154");
extern const char m0911e0ac_3[] __asm__("s_099d0188");
extern const char m0911e0ac_4[] __asm__("s_099d01b4");
extern const char m0911e0ac_5[] __asm__("s_099d01d4");
extern const char m0911e0ac_6[] __asm__("s_099d01f8");
extern const char m0911e0ac_7[] __asm__("s_099d0228");
extern const char m0911e0ac_8[] __asm__("s_099d0250");
extern const char m0911e0ac_9[] __asm__("s_099d0274");
extern const char m0911e0ac_10[] __asm__("s_099d029c");
extern const char m0911e0ac_11[] __asm__("s_099d02c8");
extern const char m0911e0ac_12[] __asm__("s_099d02f8");
extern const char m0911e0ac_13[] __asm__("s_099d0318");
extern const char m0911e0ac_14[] __asm__("s_099d0340");
extern const char m0911e0ac_15[] __asm__("s_099d036c");
extern const char m0911e0ac_16[] __asm__("s_099d0394");

struct S0911e0ac : SaBase {
    void f(SaMsg *p) __asm__("FUN_0911e0ac");
};

void S0911e0ac::f(SaMsg *p)
{
    CHBTrace trace(&t0911e0ac);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m0911e0ac_1, name());
        if (obj()->m_118)
            hbErrorMsg(498, file0911e0ac, m0911e0ac_2);
        else {
            trace.info(m0911e0ac_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m0911e0ac_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m0911e0ac_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911e0ac_6, n, value(arg));
        int ok;
        {
            CHBString s(m0911e0ac_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(518, file0911e0ac);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m0911e0ac_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m0911e0ac_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m0911e0ac_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911e0ac_11, n, value(arg));
        int ok;
        {
            CHBString s(m0911e0ac_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(535, file0911e0ac);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m0911e0ac_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m0911e0ac_14, n, value(arg));
        int ok;
        {
            CHBString s(m0911e0ac_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(544, file0911e0ac);
    } else {
        int n = name();
        trace.error(m0911e0ac_16, n, value(arg));
    }
}

extern const CHBTraceInfo t09120690 __asm__("d_09d80184");
extern const char file09120690[] __asm__("s_099d0d34");
extern const char m09120690_1[] __asm__("s_099d0fb0");
extern const char m09120690_2[] __asm__("s_099d0fe8");
extern const char m09120690_3[] __asm__("s_099d101c");
extern const char m09120690_4[] __asm__("s_099d1048");
extern const char m09120690_5[] __asm__("s_099d1068");
extern const char m09120690_6[] __asm__("s_099d108c");
extern const char m09120690_7[] __asm__("s_099d10bc");
extern const char m09120690_8[] __asm__("s_099d10e4");
extern const char m09120690_9[] __asm__("s_099d1108");
extern const char m09120690_10[] __asm__("s_099d1130");
extern const char m09120690_11[] __asm__("s_099d115c");
extern const char m09120690_12[] __asm__("s_099d118c");
extern const char m09120690_13[] __asm__("s_099d11ac");
extern const char m09120690_14[] __asm__("s_099d11d4");
extern const char m09120690_15[] __asm__("s_099d1200");
extern const char m09120690_16[] __asm__("s_099d1228");

struct S09120690 : SaBase {
    void f(SaMsg *p) __asm__("FUN_09120690");
};

void S09120690::f(SaMsg *p)
{
    CHBTrace trace(&t09120690);
    SaHdr &hdr = p->m_hdr;
    int arg = p->m_arg;
    if (trace.isEnabled(8) && lockStatus(&saLock) != -1) {
        trace.warning(m09120690_1, name());
        if (obj()->m_118)
            hbErrorMsg(354, file09120690, m09120690_2);
        else {
            trace.info(m09120690_3);
            unlockStatus(&saLock);
        }
    }
    int type = hdr.m_type;
    if (type == 0x200) {
        int n = name();
        trace.info(m09120690_4, n, value(arg));
        v11(arg);
    } else if (type == 0x201) {
        int n = name();
        trace.info(m09120690_5, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09120690_6, n, value(arg));
        int ok;
        {
            CHBString s(m09120690_7);
            ok = post(6, &s, o);
        }
        if (!ok)
            hbAssertFailed(374, file09120690);
    } else if (type == 0x202) {
        int n = name();
        trace.info(m09120690_8, n, value(arg));
        v11(arg);
    } else if (type == 0x203) {
        int n = name();
        trace.info(m09120690_9, n, value(arg));
        v11(arg);
    } else if (type == 0x204) {
        int n = name();
        trace.info(m09120690_10, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09120690_11, n, value(arg));
        int ok;
        {
            CHBString s(m09120690_12);
            ok = post(5, &s, o);
        }
        if (!ok)
            hbAssertFailed(391, file09120690);
    } else if (type == 0x205) {
        int n = name();
        trace.info(m09120690_13, n, value(arg));
        int o = other(arg);
        if (lockStatus(&saLock) != -1)
            return;
        n = name();
        trace.info(m09120690_14, n, value(arg));
        int ok;
        {
            CHBString s(m09120690_15);
            ok = post(4, &s, o);
        }
        if (!ok)
            hbAssertFailed(400, file09120690);
    } else {
        int n = name();
        trace.error(m09120690_16, n, value(arg));
    }
}
