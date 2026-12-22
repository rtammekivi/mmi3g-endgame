#ifndef CPDIAGNOSIS_H
#define CPDIAGNOSIS_H

#pragma interface

class CDiagService {
public:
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
};

class CDiagAnswers {
public:
    virtual void a0();
    virtual void a1();
    int m_4;
};

class CDiagFblock : public CDiagService, public CDiagAnswers {
public:
    CDiagFblock();
    ~CDiagFblock();
};

class CTimerHandler {
public:
    CTimerHandler();
    ~CTimerHandler();
    virtual void t0();
    virtual void t1();
    int m_4[4];
};

class COnOffHandler {
public:
    COnOffHandler();
    ~COnOffHandler();
    virtual void o0();
    virtual void o1();
    virtual void o2();
    int m_4[3];
};

class CDiagObserver {
public:
    CDiagObserver();
    ~CDiagObserver();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    int m_4[26];
};

class CPowerObserver {
public:
    CPowerObserver();
    ~CPowerObserver();
    virtual void p0();
    virtual void p1();
    virtual void p2();
    int m_4[3];
};

class CLockObserver {
public:
    CLockObserver();
    ~CLockObserver();
    virtual void l0();
    virtual void l1();
    virtual void l2();
    int m_4[3];
};

class CTriggerPanel {
public:
    CTriggerPanel();
    ~CTriggerPanel();
    virtual void g0();
    virtual void g1();
    virtual void g2();
    void open() __asm__("FUN_086f17b0");
    void close() __asm__("FUN_086f17cc");
    int m_4[3];
};

class CDiagStream {
public:
    CDiagStream();
    ~CDiagStream();
    int m_0[6];
};

class CDiagFunctions {
public:
    CDiagFunctions(int size);
    ~CDiagFunctions();
    int m_0[4];
};

struct CPowerSubject {
    void attach(unsigned event, CPowerObserver *observer) __asm__("FUN_087195f0");
    void detach(CPowerObserver *observer) __asm__("FUN_08719618");
    void release() __asm__("FUN_08719590");
};

struct CLockSubject {
    void attach(unsigned event, CLockObserver *observer) __asm__("FUN_08706944");
    void detach(CLockObserver *observer) __asm__("FUN_08706958");
    void release() __asm__("FUN_087068fc");
};

struct CDiagTimer {
    void start(COnOffHandler *handler) __asm__("FUN_0808eec8");
};

class CDiagDescriptors {
public:
    CDiagDescriptors();
    void createAll(int from, int to, const char *name) __asm__("FUN_086f4bb8");
    int m_0[7];
};

CDiagTimer *createTimer(int kind, COnOffHandler *handler, int) __asm__("FUN_086f1d20");
CPowerSubject *powerSubject(const char *client) __asm__("FUN_0871951c");
CLockSubject *lockSubject(const char *client) __asm__("FUN_087068d0");

class CPDiagnosis : public CDiagFblock, public CTimerHandler, public COnOffHandler, public CDiagObserver, public CPowerObserver, public CLockObserver, public CTriggerPanel {
public:
    CPDiagnosis();
    virtual ~CPDiagnosis();
    CPDiagnosis *self() __asm__("FUN_086f17a0");
    void readRanges() __asm__("FUN_086f4c24");
    void readConfiguration(const char *name) __asm__("FUN_08fd3a04");
    void start() __asm__("FUN_086f4c48");
    CDiagStream m_stream;
    int m_e4[2];
    CPowerSubject *m_power;
    CLockSubject *m_lock;
    CDiagTimer *m_timer;
    int m_f8;
    CDiagDescriptors *m_descriptors;
    CDiagFunctions m_functions;
};

#endif
