/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/bt */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CEnumName.h"

extern const CHBTraceInfo trace_0108 __asm__("d_09cfcfc8");
extern const CEnumName tbl_0108[] __asm__("d_0965fdc4");
extern "C" const char *hmiValueName0108(const CEnumName *, int) __asm__("FUN_08825140");
extern const char msg_0108_avail[] __asm__("s_0965f920");
extern const char msg_0108_notavail[] __asm__("s_0965f92c");
extern const char msg_0108_enter[] __asm__("s_0965f93c");
extern const char msg_0108_leave[] __asm__("s_0965f974");

class CSwdlTarget0108 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33();
    virtual void v34(int x);
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(int x);
};

struct Wrap0108 {
    char m_0[36];
    CSwdlTarget0108 *m_24;
    char m_28[12];
    int m_34;
};

class CASWDLBthsUpdate0108 {
public:
    void onEventBthsAvailable(int avail, int mode) __asm__("FUN_08830108");

private:
    char m_0[64];
    Wrap0108 m_40;
};

void CASWDLBthsUpdate0108::onEventBthsAvailable(int avail, int mode)
{
    CHBTrace trace(&trace_0108);
    trace.info(msg_0108_enter, avail ? msg_0108_avail : msg_0108_notavail, mode, hmiValueName0108(tbl_0108, m_40.m_34));
    if (avail != 0) {
        if (m_40.m_34 != 1)
            m_40.m_24->v34(1);
    } else {
        if (m_40.m_34 != 1)
            m_40.m_24->v34(0);
        if (m_40.m_34 == 2) {
            m_40.m_34 = 0;
            m_40.m_24->v40(128);
        }
    }
    trace.info(msg_0108_leave, hmiValueName0108(tbl_0108, m_40.m_34));
}

extern const CHBTraceInfo trace_0b70 __asm__("d_09cfd0d0");
extern const CEnumName tbl_0b70[] __asm__("s_09660d2c");
extern const char msg_0b70a[] __asm__("s_096602fc");
extern const char msg_0b70b[] __asm__("s_09660328");
extern const char msg_0b70c[] __asm__("s_0966038c");
extern "C" int F08830af0(char *) __asm__("FUN_08830af0");
extern "C" void F08830b2c(char *) __asm__("FUN_08830b2c");

class CSWDLBthsClient0b70 {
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
    virtual void v36();
    virtual void v37();
    void onDownloadStateUpdate(const int &state, const int &valid) __asm__("FUN_08830b70");

private:
    char m_4[0x234 - 4];
    int m_234;
};

void CSWDLBthsClient0b70::onDownloadStateUpdate(const int &state, const int &valid)
{
    CHBTrace trace(&trace_0b70);
    if (valid == 2) {
        trace.info(msg_0b70a, hmiValueName0108(tbl_0b70, state));
        switch (state) {
        case 2:
            if (m_234 != 0)
                v36();
            else {
                trace.info(msg_0b70b);
                F08830af0((char *)this + 0x134);
            }
            break;
        case 4:
        case 5:
            trace.info(msg_0b70c);
            F08830b2c((char *)this + 0x134);
            break;
        case 7:
            v37();
            break;
        default:
            break;
        }
    }
}

extern const CHBTraceInfo trace_18e4 __asm__("d_09cfd0dc");
extern "C" void F086b1a1c(void *) __asm__("FUN_086b1a1c");
extern "C" void F086b2a78(void *, unsigned int, int) __asm__("FUN_086b2a78");
extern "C" void F0882fe88(void *, int) __asm__("FUN_0882fe88");
extern "C" void F086b1fa4(void *) __asm__("FUN_086b1fa4");

struct Item18e4 {
    char m_0[24];
    int m_18;
};

struct List18e4 {
    int m_count;
    Item18e4 *at(unsigned int i) __asm__("FUN_08644dcc");
};

struct Blk18e4 {
    int m_0;
    unsigned int m_idx;
    int m_8;
};

class CBths18e4 {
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
    virtual void v36();
    virtual void v37();
    void f088318e4() __asm__("FUN_088318e4");
};

static inline List18e4 *listAt18e4(void *p)
{
    register unsigned long k __asm__("r10") = 0x154;
    __asm__("" : "+r"(k));
    k += (unsigned long)p;
    return (List18e4 *)k;
}

void CBths18e4::f088318e4()
{
    register CBths18e4 *self __asm__("r8") = this;
    __asm__("" : "+r"(self));
    CHBTrace trace(&trace_18e4);
    if (*(int *)((char *)self + 0x1dc) != 0) {
        F086b1a1c(self);
    } else if (((List18e4 *)((char *)self + 0x154))->m_count > 0) {
        List18e4 *lst;
        while (((Blk18e4 *)((char *)self + 0x1bc))->m_idx < (unsigned int)(lst = listAt18e4(self))->m_count &&
               lst->at(((Blk18e4 *)((char *)self + 0x1bc))->m_idx)->m_18 == 0)
            ((Blk18e4 *)((char *)self + 0x1bc))->m_idx++;
        unsigned int n = lst->m_count;
        if (((Blk18e4 *)((char *)self + 0x1bc))->m_idx < n) {
            ((Blk18e4 *)((char *)self + 0x1bc))->m_8 = 0;
            F086b2a78(self, ((Blk18e4 *)((char *)self + 0x1bc))->m_idx, 1);
        } else {
            int k = 0x150;
            __asm__("" : "+r"(k));
            F0882fe88(*(void **)((char *)self + k), 0);
            F086b1fa4(self);
            self->v37();
        }
    } else {
        int k = 0x150;
        __asm__("" : "+r"(k));
        F0882fe88(*(void **)((char *)self + k), 0);
        F086b1fa4(self);
        self->v37();
    }
}
