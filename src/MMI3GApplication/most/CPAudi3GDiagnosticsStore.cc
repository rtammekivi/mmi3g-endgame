/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

#include "CHBTrace.h"

extern const CHBTraceInfo diagnosticsInfo __asm__("d_09cf6cdc");
extern const char storeEntered[] __asm__("d_095dfb50");
extern const char storeFinished[] __asm__("d_095dfb74");
extern const char sourceFile[] __asm__("d_095dfa00");
extern const char processStore[] __asm__("d_095dfcec");
extern const char reportState[] __asm__("d_095dfd2c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CHBBuffer {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned read(void *data, unsigned size);
    unsigned size() const { return m_16; }
    void clear() __asm__("FUN_0807a1cc");

private:
    int m_4[3];
    unsigned m_16;
    int m_20;
};

class CHBTimer {
public:
    int isRunning(int id) __asm__("FUN_080949b0");

private:
    int m_0[9];
};

class CHBReportData {
public:
    CHBReportData &operator=(const CHBReportData &data) __asm__("FUN_08086194");

private:
    int m_0[4];
};

struct CMostMessage {
    char m_0[20];
    int m_20;
};

class CPAudi3GDiagnostics {
public:
    void storeErrors(CHBBuffer *errors) __asm__("FUN_08749440");
    void processMessage(const CMostMessage &message) __asm__("FUN_08749b4c");
    void reportError(unsigned short function, unsigned char instance, unsigned char type, unsigned char error,
                     const CHBReportData &data) __asm__("FUN_08749ee4");

private:
    int m_0[10];
    unsigned char *m_40;
    unsigned m_44;
    int m_48;
    unsigned short m_52;
    unsigned char m_54;
    unsigned char m_55;
    unsigned char m_56;
    CHBReportData m_60;
    CHBTimer m_76;
    CHBBuffer m_112;
    CHBTimer m_136;
};

void CPAudi3GDiagnostics::storeErrors(CHBBuffer *errors)
{
    CHBTrace trace(&diagnosticsInfo);
    trace.warning(storeEntered);
    if (m_40) {
        unsigned size = errors->size();
        if (size - 1 <= 179) {
            for (unsigned i = 179; i > size - 1; i--)
                m_40[i] = m_40[i - size];
            if (size != errors->read(m_40, size)) {
                hbAssertFailed(775, sourceFile);
                trace.error(storeFinished);
            }
            m_44 += size;
            if (m_44 > 180)
                m_44 = 180;
        }
    }
}

void CPAudi3GDiagnostics::processMessage(const CMostMessage &message)
{
    CHBTrace trace(&diagnosticsInfo);
    if (!m_76.isRunning(message.m_20) && m_136.isRunning(message.m_20)) {
        trace.warning(processStore);
        CHBBuffer *errors = &m_112;
        storeErrors(errors);
        errors->clear();
    }
}
