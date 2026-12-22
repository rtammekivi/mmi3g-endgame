/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"

extern const CHBTraceInfo startResultInfo __asm__("d_09cf6808");
extern const char notFoundText[] __asm__("d_095dad3c");
extern const char busyText[] __asm__("d_095dad68");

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

struct CHBStringData {
    int m_0[4];
    char m_16;
    char m_text[1];
};

class CHBString {
public:
    CHBString(const CHBString &other);
    ~CHBString();
    bool operator==(const CHBString &other) const __asm__("FUN_0806d7e8");
    const char *text() const { return m_data->m_text; }

private:
    CHBStringData *m_data;
};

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
    int m_0[5];
    CSinkRequest m_20;
};

class CMostProperty {
public:
    void setTarget(int target) __asm__("FUN_08099c64");
    int send() __asm__("FUN_08099b1a");
};

class CConnectResult : public CMostProperty {
public:
    int channels() const __asm__("FUN_087559f8");
};

struct CAudioDevice {
    char m_0[8312];
    CConnectResult m_8312;
};

class CSyncClient {
public:
    int m_0;
};

class CSyncRouting {
public:
    int connect(CSyncClient *client, const CHBString &name, int channels, const CHBMemoryStream &data) __asm__("FUN_08de7cac");
    int disconnect(CSyncClient *client, const CHBString &name) __asm__("FUN_08de7d2c");
};

class CSyncController {
public:
    CSyncRouting *routing() const { return m_52; }

    int m_0[6];
    CSyncClient m_24;

private:
    int m_28[6];
    CSyncRouting *m_52;
    int m_56[102];
};

class CDTCPCommunication {
public:
    void channelAllocation(unsigned char source, bool allocated) __asm__("FUN_0873d728");

private:
    int m_0[42];
};

class CMmeDevImpl {
public:
    void onSTARTRESULT(const CMostMessage &message, CMostProperty &property, unsigned char sink, unsigned short function) __asm__("FUN_0873b56c");

private:
    void sendError(CMostProperty &property, int code, unsigned char info, int target) __asm__("FUN_0873a610");

    int m_0[32];
    CSyncController m_128;
    int m_592;
    CAudioDevice *m_596;
    CSinkNames m_600;
    int m_628;
    CDTCPCommunication m_632;
};

void CMmeDevImpl::onSTARTRESULT(const CMostMessage &message, CMostProperty &property, unsigned char sink, unsigned short function)
{
    CHBTrace trace(&startResultInfo);
    if (m_592 == 0) {
        int index = m_600.indexOf(sink);
        if (index >= 0) {
            m_628 = message.m_20.m_16;
            CHBString name = m_600.nameAt(index);
            m_592 = 1;
            switch (function) {
            case 274:
                m_128.routing()->disconnect(&m_128.m_24, name);
                m_632.channelAllocation(sink, false);
                break;
            case 273: {
                int channels = m_596->m_8312.channels();
                m_128.routing()->connect(&m_128.m_24, name, channels, CHBMemoryStream());
                m_632.channelAllocation(sink, true);
                break;
            }
            }
        } else {
            trace.warning(notFoundText);
        }
    } else {
        trace.warning(busyText);
        sendError(property, 64, 0, message.m_20.m_16);
    }
}
