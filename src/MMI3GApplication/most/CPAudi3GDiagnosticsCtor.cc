/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CDiagnosticsSlaveC2Ev=0x0904162c _ZN12CLogListenerC2Ev=0x08de84b8 _ZN14CTimerListenerC2Ev=0x0808581c _ZN11CReportDataC1Ev=0x0874906c _ZN6CTimerC1EP14CTimerListener=0x08094968 _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _Znaj=0x0807e760 _ZTV19CPAudi3GDiagnostics=0x095df950 _ZN19CPAudi3GDiagnosticsC1EP15CDiagnosticsLog=0x08749d50 */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo diagnosticsInfo __asm__("d_09cf6cdc");
extern const char sourceFile[] __asm__("d_095dfa00");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CDiagnosticsSlave {
public:
    CDiagnosticsSlave();
    virtual ~CDiagnosticsSlave();
    virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30();
};

class CLogListener {
public:
    CLogListener();
    virtual ~CLogListener();
    virtual void onLogState(int state);
private:
    int m_4[3];
};

class CTimerListener {
public:
    CTimerListener();
    virtual ~CTimerListener();
private:
    int m_4[3];
};

class CTimer {
public:
    CTimer(CTimerListener *listener);
private:
    int m_0[4];
};

class CChannelList {
public:
    int count() const { return m_count; }
private:
    int m_count;
    int m_4[3];
};

struct CReportData {
    CReportData();
    unsigned short m_0;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    CChannelList m_8;
};

class CHBMemoryStream {
public:
    CHBMemoryStream();
private:
    int m_0[6];
};

class CDiagnosticsLog {
public:
    void registerListener(unsigned id, CLogListener *listener) __asm__("FUN_08de7c1c");
};

class CGSyncSourceSRM;

class CPAudi3GDiagnostics : public CDiagnosticsSlave, public CLogListener, public CTimerListener {
public:
    CPAudi3GDiagnostics(CDiagnosticsLog *log);
    virtual ~CPAudi3GDiagnostics();
    virtual void onLogState(int state);
    CPAudi3GDiagnostics *self() __asm__("FUN_0874905c") __attribute__((const));

private:
    int m_36;
    char *m_40;
    int m_44;
    CDiagnosticsLog *m_48;
    CReportData m_52;
    CTimer m_76;
    int m_state;
    unsigned m_96;
    int m_100;
    int m_104;
    int m_108;
    CHBMemoryStream m_112;
    CTimer m_136;
    CGSyncSourceSRM *m_152;
};

CPAudi3GDiagnostics::CPAudi3GDiagnostics(CDiagnosticsLog *log)
    : m_36(0), m_40(new char[180]), m_44(0), m_48(log),
      m_76(self()), m_state(0), m_96(0xdeadbeef), m_100(0), m_104(0), m_108(0),
      m_136(self()), m_152(0)
{
    CHBTrace trace(&diagnosticsInfo);
    if (m_52.m_8.count() != 0)
        hbAssertFailed(55, sourceFile);
    if (m_40) {
        for (unsigned i = 0; i < 180; i++)
            m_40[i] = 0;
    }
    if (m_48)
        m_48->registerListener(0xc0000000, this);
}
