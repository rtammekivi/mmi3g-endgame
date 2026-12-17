/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10CDial9fcacC1Ev=0x087370b8 _ZN10CDial9fcacD1Ev=0x08737078 */
#include "CHBTrace.h"

extern const CHBTraceInfo trace_07ec __asm__("d_09d05ee0");
extern const char msg_07ec_no[] __asm__("s_096f08c4");
extern const char msg_07ec_1[] __asm__("s_096f08d4");
extern const char msg_07ec_3[] __asm__("s_096f08e8");
extern const char msg_07ec_4[] __asm__("s_096f0900");
extern const char msg_07ec_5[] __asm__("s_096f0918");
extern const char msg_07ec_7[] __asm__("s_096f092c");
extern const char msg_07ec_8[] __asm__("s_096f0944");
extern const char msg_07ec_9[] __asm__("s_096f095c");
extern const char msg_07ec_u[] __asm__("s_096f097c");

struct Job07ec {
    int m_0;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
};

struct Ctx07ec {
    char m_0[0x118];
    Job07ec *m_118;
    Job07ec *m_11c;
};

extern "C" Ctx07ec *F08968034(void *) __asm__("FUN_08968034");
extern "C" void *F0896e7a4() __asm__("FUN_0896e7a4");
extern "C" Job07ec *F0896e5ec(void *) __asm__("FUN_0896e5ec");
extern "C" int F0896ca6e(Job07ec *) __asm__("FUN_0896ca6e");
extern "C" Job07ec *F0896cd78(Job07ec *) __asm__("FUN_0896cd78");
extern "C" void F08976c64(Ctx07ec *, int) __asm__("FUN_08976c64");

class C089707ec {
public:
    void execJob() __asm__("FUN_089707ec");

private:
    int m_0;
    int m_4;
    void *m_8;
};

void C089707ec::execJob()
{
    CHBTrace trace(&trace_07ec);
    int next = 5;
    register Ctx07ec *(*getCtx)(void *) __asm__("r10") = F08968034;
    __asm__("" : "+r"(getCtx));
    Job07ec *job = getCtx(m_8)->m_11c;
    if (job == 0) {
        job = F0896e5ec(F0896e7a4());
        if (job == 0) {
            trace.error(msg_07ec_no);
            goto done;
        }
    }
    if (job->m_c == 10) {
        getCtx(m_8)->m_11c = job;
        if (F0896ca6e(job) <= 0)
            goto done;
        job = F0896cd78(job);
    }
    if (job != 0) {
        getCtx(m_8)->m_118 = job;
        if (job->m_14 != 0) {
            switch (job->m_c) {
            case 1:
                trace.info(msg_07ec_1);
                next = 6;
                break;
            case 3:
                trace.info(msg_07ec_3);
                next = 8;
                break;
            case 4:
                trace.info(msg_07ec_4);
                next = 11;
                break;
            case 5:
                trace.info(msg_07ec_5);
                next = 12;
                break;
            case 6:
                trace.info(msg_07ec_5);
                next = 13;
                break;
            case 7:
                trace.info(msg_07ec_7);
                next = 16;
                break;
            case 8:
                trace.info(msg_07ec_8);
                next = 19;
                break;
            case 9:
                trace.info(msg_07ec_9);
                next = 20;
                break;
            default:
                trace.error(msg_07ec_u);
                job->m_14 = 0;
                break;
            }
        }
    }
done:
    F08976c64(F08968034(m_8), next);
}

extern const CHBTraceInfo trace_d8b4 __asm__("d_09d061dc");
extern const char msg_d8b4_0[] __asm__("s_096f4e00");
extern const char msg_d8b4_1[] __asm__("s_096f4e20");
extern const char msg_d8b4_2[] __asm__("s_096f4e44");
extern const char msg_d8b4_4[] __asm__("s_096f4e64");
extern const char msg_d8b4_5[] __asm__("s_096f4e88");
extern const char msg_d8b4_6[] __asm__("s_096f4ea0");
extern const char msg_d8b4_d[] __asm__("s_096f4ec0");
extern "C" void F08988694(void *, int) __asm__("FUN_08988694");
extern "C" void *F089a26f0(void *) __asm__("FUN_089a26f0");
extern "C" void F0921f0a0(void *) __asm__("FUN_0921f0a0");
extern "C" void F09226c74(void *) __asm__("FUN_09226c74");
extern "C" void F0897c308(void *, const int &) __asm__("FUN_0897c308");
extern "C" void F092286d8(void *) __asm__("FUN_092286d8");
extern "C" void F0921d068(void *) __asm__("FUN_0921d068");

struct Sub6c_d8b4 {
    int m_0;
    int m_4;
};

struct Dev4f4_d8b4 {
    char m_0[0x22c];
    int m_22c;
};

struct Sub4bc_d8b4 {
    char m_0[56];
    Dev4f4_d8b4 *m_38;
};

class C0897d8b4 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(int x);
    void setTelMode(int mode) __asm__("FUN_0897d8b4");

private:
    char m_4[108 - 4];
    Sub6c_d8b4 m_6c;
    char m_74[0x4bc - 0x74];
    Sub4bc_d8b4 m_4bc;
    char m_4f8[0x5d0 - 0x4f8];
    void *m_5d0;
    char m_5d4[0x6f8 - 0x5d4];
    char m_6f8[0xd04 - 0x6f8];
    char m_d04[0xf70 - 0xd04];
    int m_f70;
};

void C0897d8b4::setTelMode(int mode)
{
    CHBTrace trace(&trace_d8b4);
    m_4bc.m_38->m_22c = mode;
    F08988694(m_d04, 1);
    Sub6c_d8b4 *sub = &m_6c;
    __asm__("" : "+r"(sub));
    int sp = sub->m_4;
    switch (mode) {
    case 0:
        trace.info(msg_d8b4_0);
        sp = 4;
        m_f70 = 0;
        F0921f0a0(F089a26f0(m_6f8));
        break;
    case 1:
        trace.info(msg_d8b4_1);
        sp = 0;
        m_f70 = 1;
        break;
    case 2:
    case 3:
        trace.info(msg_d8b4_2);
        sp = 1;
        m_f70 = 1;
        break;
    case 4:
        trace.info(msg_d8b4_4);
        sp = 2;
        m_f70 = 1;
        break;
    case 5:
        trace.info(msg_d8b4_5);
        sp = 3;
        m_f70 = 0;
        break;
    case 6:
        trace.info(msg_d8b4_6);
        F0921f0a0(F089a26f0(m_6f8));
        break;
    default:
        trace.error(msg_d8b4_d);
        m_f70 = 0;
        F09226c74(m_4bc.m_38);
        return;
    }
    F0897c308(this, sp);
    F092286d8(m_4bc.m_38);
    F0921d068(m_5d0);
    if (m_f70 == 0)
        v8(255);
    else
        v8(0);
}

extern const CHBTraceInfo trace_fcac __asm__("d_09d060e0");
extern const char msg_fcac_1[] __asm__("s_096f6888");
extern const char msg_fcac_2[] __asm__("s_096f68cc");
extern const int d_09d06054 __asm__("d_09d06054");
extern "C" const int *F0897fc68(void *, int) __asm__("FUN_0897fc68");
extern "C" const int *F0897f9a4(void *, int) __asm__("FUN_0897f9a4");
extern "C" int F0806d7e8(void *, const int *) __asm__("FUN_0806d7e8");
extern "C" int F0898fa7c(void *, const int &, const int &) __asm__("FUN_0898fa7c");
extern "C" int F0897de48(void *, int) __asm__("FUN_0897de48");

struct CDial9fcac {
    char m_0[64];
    int m_40;
    int m_44;
    int m_48;
    int m_4c;
    int m_50;
    int m_54;
    CDial9fcac();
    ~CDial9fcac();
};

class C0897fcac {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(const int &res, const CDial9fcac &d);
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63();
    virtual void v64(); virtual void v65(); virtual void v66();
    virtual void v67(const int &net, const int &st, const int &res);
    void onClir(int res, int reason, int a3, void *p1, void *p2, void *p3) __asm__("FUN_0897fcac");

private:
    char m_4[0x4e4 - 4];
    void *m_4e4;
};

void C0897fcac::onClir(int res, int reason, int a3, void *p1, void *p2, void *p3)
{
    CHBTrace trace(&trace_fcac);
    int clirNet;
    int clirState;
    switch (*F0897fc68(p2, 0)) {
    case 0: clirNet = 0; break;
    case 1: clirNet = 1; break;
    case 2: clirNet = 2; break;
    default: break;
    }
    switch (*F0897f9a4(p1, 0)) {
    case 0: clirState = 0; break;
    case 1: clirState = 1; break;
    case 2: clirState = 2; break;
    case 3: clirState = 3; break;
    case 4: clirState = 4; break;
    default: break;
    }
    if (F0806d7e8(p3, &d_09d06054) != 0) {
        CDial9fcac dial;
        dial.m_48 = clirNet;
        dial.m_4c = clirState;
        v55(F0898fa7c(m_4e4, res, reason), dial);
        trace.info(msg_fcac_1);
    } else {
        v67(clirNet, clirState, F0897de48(this, res));
        trace.info(msg_fcac_2);
    }
}
