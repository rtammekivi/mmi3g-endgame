/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo sinkInfo __asm__("d_09cf6760");
extern const char failedText[] __asm__("d_095dad08");
extern const char invalidSinkText[] __asm__("d_095dad24");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[3];
};

class CHBInputStream {
public:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
    CHBMemoryStream &operator=(const CHBMemoryStream &other) __asm__("FUN_0807d6b4");
    void append(const CHBMemoryStream &source, unsigned length) __asm__("FUN_0807db64");
    void rewind() { m_20 = 0; }
    unsigned available() const { return m_16 > m_20 ? m_16 - m_20 : 0; }

private:
    unsigned m_16;
    unsigned m_20;
};

class CHBString;

class CSinkNames {
public:
    int count() const { return m_count; }
    int indexOf(const unsigned char &sink) const __asm__("FUN_0873b1cc");
    const CHBString &nameAt(int index) const __asm__("FUN_0873a968");
    const unsigned char &sinkAt(int index) const __asm__("FUN_0873a980");

private:
    int m_count;
    int m_4[6];
};

struct CSinkRequest {
    int m_0;
    int m_4;
    unsigned m_8;
    int m_12;
    int m_16;
};

struct CMostMessage {
    int target() const { return m_20.m_16; }
    const CSinkRequest &request() const { return m_20; }

    int m_0[5];
    CSinkRequest m_20;
};

class CMostProperty {
public:
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CSinkInfoResult : public CMostProperty {
public:
    int sink() __asm__("FUN_08757bb0");
    int setSink(unsigned char sink) __asm__("FUN_08757bcc");
    int setKind(int kind) __asm__("FUN_08757c24");
    int setInfo(const CHBMemoryStream &info) __asm__("FUN_08757c80");

private:
    int m_0[1];
};

class CMmeDevImpl {
public:
    void onSinkInfoGet(const CMostMessage &message, CSinkInfoResult &result) __asm__("FUN_0873b224");

private:
    void sendError(CMostProperty &property, int code, unsigned char info, int target) __asm__("FUN_0873a610");

    int m_0[150];
    CSinkNames m_600;
    int m_628[43];
    CHBMemoryStream m_800;
    CHBMemoryStream m_824;
};

void CMmeDevImpl::onSinkInfoGet(const CMostMessage &message, CSinkInfoResult &result)
{
    CHBTrace trace(&sinkInfo);
    unsigned char sink = result.sink();
    int index = m_600.indexOf(sink);
    unsigned char count = 2;
    unsigned char version = 0;
    unsigned char audio = 2;
    unsigned char video = 3;
    if (index >= 0) {
        CHBMemoryStream stream;
        result.setSink(sink);
        result.setTarget(message.request().m_16);
        stream << count;
        int sent = 0;
        switch (sink) {
        case 1:
            result.setKind(0);
            stream << audio;
            stream << version;
            m_800.rewind();
            stream.append(m_800, m_800.available());
            result.setInfo(stream);
            sent = result.send();
            break;
        case 2:
            result.setKind(17);
            stream << video;
            stream << version;
            m_800.rewind();
            stream.append(m_800, m_800.available());
            result.setInfo(stream);
            sent = result.send();
            break;
        case 3:
            result.setKind(0);
            stream << audio;
            stream << version;
            m_824.rewind();
            stream.append(m_824, m_824.available());
            result.setInfo(stream);
            sent = result.send();
            break;
        case 4:
            result.setKind(17);
            stream << video;
            stream << version;
            m_824.rewind();
            stream.append(m_824, m_824.available());
            result.setInfo(stream);
            sent = result.send();
            break;
        }
        if (!sent)
            trace.info(failedText);
    } else {
        trace.info(invalidSinkText, sink);
        sendError(result, 6, 0, message.request().m_16);
    }
}
