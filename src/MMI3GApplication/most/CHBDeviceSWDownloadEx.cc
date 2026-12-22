/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo messageInfo __asm__("d_09cf7694");
extern const char msgActivate[] __asm__("s_095e509c");
extern const char msgProcess[] __asm__("s_095e50b4");
extern const unsigned short notificationKey __asm__("d_095e4fd2");

class CMostMessage {
public:
    unsigned short sender() const { return m_41 | m_40 << 8; }
    unsigned short function() const { return m_45 | m_44 << 8; }
    unsigned address() const { return sender() | m_24 << 16; }

    int m_0[6];
    short m_24;
    int m_28[3];
    unsigned char m_40;
    unsigned char m_41;
    unsigned char m_42;
    unsigned char m_43;
    unsigned char m_44;
    unsigned char m_45;
};

class CMostFunction {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int process(const unsigned char *data, unsigned address);
};

struct CMostFunctionEntry {
    int m_0;
    CMostFunction *m_function;
};

class CMostFunctionMap {
public:
    int find(const unsigned short &key) const __asm__("FUN_0808ffc0");
    int remove(const unsigned short &key) __asm__("FUN_08090004");
    CMostFunctionEntry &at(int index) __asm__("FUN_0808ee14");

private:
    int m_0[23];
};

struct CDownloadState {
    int m_0[6];
    int m_state;
};

class CHBDeviceSWDownloadEx {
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
    virtual void v10();
    virtual void v11();
    virtual void activate();
    void processMOSTMessage(const CMostMessage &message) __asm__("FUN_08767d28");

private:
    void processBase(const CMostMessage &message) __asm__("FUN_08091a54");
    void replyFunctions(const CMostMessage &message) __asm__("FUN_087679b4");

    int m_4[7];
    CMostFunctionMap m_32;
    CDownloadState m_124;
};

void CHBDeviceSWDownloadEx::processMOSTMessage(const CMostMessage &message)
{
    CHBTrace trace(&messageInfo);
    if (m_124.m_state != 2) {
        trace.info(msgActivate);
        activate();
    }
    unsigned short function = message.function();
    const unsigned char *data = &message.m_40;
    if (trace.isEnabled(64))
        trace.debug(msgProcess, function, message.sender());
    if (function == 0) {
        if (m_32.find(1))
            m_32.remove(notificationKey);
        replyFunctions(message);
        return;
    } else if (function == 2) {
        unsigned address = message.address();
        m_32.at(m_32.find(function)).m_function->process(data, address);
        return;
    } else {
        processBase(message);
        return;
    }
}
