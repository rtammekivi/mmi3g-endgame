/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 strlen=0x0804cc08 */
#include "CHBTrace.h"

extern const CHBTraceInfo ttyInfo __asm__("d_09cf6c00");
extern const char reasonText[] __asm__("d_095de4e0");
extern const char notInitializedText[] __asm__("d_095de518");
extern const char cannotActivateText[] __asm__("d_095de554");
extern const char activateText[] __asm__("d_095de588");
extern const char shellNotActiveText[] __asm__("d_095de5b8");
extern const char notActiveText[] __asm__("d_095de5ec");
extern const char writeText[] __asm__("d_095de600");
extern const char noCommandText[] __asm__("d_095de614");
extern const char readText[] __asm__("d_095de62c");
extern const char cannotSetText[] __asm__("d_095de63c");

struct CMostMessage {
    char m_0[20];
    int m_20;
    short m_24;
    unsigned short m_26;
};

extern "C" unsigned strlen(const char *text);

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const char *text, int length);
    void append(const char *text, int length) { write(text, length); }
    void operator<<(const char *text)
    {
        int length = strlen(text);
        write(text, length);
    }

protected:
    int m_4[2];
    unsigned m_12;
    int m_16;
};

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void *data, int length) const;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    int size() const { return m_12; }
};

class CRemoteActivateProperty {
public:
    int isInitialized() const __asm__("FUN_08759798");
    int state() const __asm__("FUN_0875977c");
};

class CRemoteCommandProperty {
public:
    const CHBMemoryStream &input() const __asm__("FUN_08759960");
    int setOutput(const CHBMemoryStream &stream) __asm__("FUN_0875997c");
    int send() __asm__("FUN_08099b1a");
};

struct CRemoteAccessProperties {
    char m_0[1300];
    CRemoteActivateProperty m_1300;
    char m_1301[379];
    CRemoteCommandProperty m_1680;
};

int writeChannel(int channel, const void *data, int length, int timeout) __asm__("FUN_0808017c");
int readChannel(int channel, void *data, int length, int timeout) __asm__("FUN_0808008c");

class CPDebugShell {
public:
    int isActive() __asm__("FUN_08743820");
    int input() __asm__("FUN_087437fc");
    int output() __asm__("FUN_0874380c");

private:
    int m_0[7];
};

class CRemoteAccessDevImpl {
public:
    void processTTY(const CMostMessage &message) __asm__("FUN_08742540");

private:
    char m_0[160];
    CRemoteAccessProperties *m_160;
    CPDebugShell m_164;
};

void CRemoteAccessDevImpl::processTTY(const CMostMessage &message)
{
    CHBTrace trace(&ttyInfo);
    if (trace.isEnabled(64))
        trace.debug(reasonText, message.m_20, message.m_26);
    CRemoteActivateProperty &activate = m_160->m_1300;
    if (!activate.isInitialized()) {
        trace.error(notInitializedText);
        return;
    }
    if (activate.state() != 1) {
        trace.error(cannotActivateText);
        return;
    }
    trace.info(activateText);
    CRemoteCommandProperty &command = m_160->m_1680;
    const CHBMemoryStream &request = command.input();
    CHBMemoryStream stream;
    if (!m_164.isActive()) {
        trace.error(shellNotActiveText);
        stream << notActiveText;
        command.setOutput(stream);
        command.send();
        return;
    }
    int input = m_164.input();
    int output = m_164.output();
    int size = request.size();
    if (size > 0) {
        char text[256];
        request.read(text, size);
        trace.info(writeText, text);
        writeChannel(input, text, size, 1000);
    } else {
        trace.info(noCommandText);
    }
    char buffer[80];
    int length;
    while ((length = readChannel(output, buffer, 80, 1000)) > 0) {
        trace.info(readText, length);
        CHBMemoryStream answer;
        answer.append(buffer, length);
        if (command.setOutput(answer))
            command.send();
        else
            trace.error(cannotSetText);
    }
}
