/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBTrace.h"

extern const CHBTraceInfo routingInfo __asm__("d_09cf67f0");
extern const char eventText[] __asm__("d_095dac90");
extern const char handleText[] __asm__("d_095dacc0");
extern const char unhandledText[] __asm__("d_095dacf0");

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
    void clear()
    {
        CHBMemoryStream empty;
        *this = empty;
    }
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

private:
    int m_0[118];
};

class CDisconnectResult : public CMostProperty {
public:

private:
    int m_0[118];
};

struct CAudioDevice {
    char m_0[8312];
    CConnectResult m_8312;
    CDisconnectResult m_8784;
};

class CSyncStatus {
public:
    int value() const { return m_0; }

private:
    int m_0;
};

class CSyncRouting {
public:
    const CHBString &handle() const { return m_144; }
    const CHBString &relatedHandle() const { return m_148; }
    int status() const { return m_152.value(); }
    const CHBMemoryStream &data() const { return m_156; }

private:
    int m_0[36];
    CHBString m_144;
    CHBString m_148;
    CSyncStatus m_152;
    CHBMemoryStream m_156;
};

class CSyncController {
public:
    void processEvent(const CMostMessage &message) __asm__("FUN_081c8470");
    const CSyncRouting &routing() const { return *m_52; }

private:
    int m_0[13];
    CSyncRouting *m_52;
    int m_56[101];
};

class CMmeDevImpl {
public:
    void processSyncRoutingEvent(const CMostMessage &message) __asm__("FUN_0873a9b0");

private:
    void processSyncInitResponse(const CSinkRequest &request, CMostProperty &property, int sink, unsigned operation) __asm__("FUN_0873a6c0");

    int m_0[32];
    CSyncController m_128;
    int m_588[2];
    CAudioDevice *m_596;
    CSinkNames m_600;
    int m_628[43];
    CHBMemoryStream m_800;
    CHBMemoryStream m_824;
};

void CMmeDevImpl::processSyncRoutingEvent(const CMostMessage &message)
{
    CHBTrace trace(&routingInfo);
    trace.info(eventText);
    const CSinkRequest &request = message.m_20;
    if (message.m_20.m_8 == 0x80000000 || message.m_20.m_8 == 0x80000001) {
        int count = m_600.count();
        {
            CHBString handle = m_128.routing().handle();
            if (trace.isEnabled(64))
                trace.debug(handleText, m_128.routing().handle().text(), m_128.routing().relatedHandle().text(), m_128.routing().status());
            for (int i = 0; i < count; i++) {
                if (handle == m_600.nameAt(i)) {
                    unsigned operation = request.m_8;
                    switch (operation) {
                    case 0x80000000: {
                        CMostProperty &property = m_596->m_8312;
                        unsigned char sink = m_600.sinkAt(i);
                        processSyncInitResponse(request, property, sink, operation);
                        const CHBMemoryStream &data = m_128.routing().data();
                        switch (m_600.sinkAt(i)) {
                        case 1:
                        case 2:
                            m_800 = data;
                            break;
                        case 3:
                        case 4:
                            m_824 = data;
                            break;
                        default:
                            trace.warning(unhandledText);
                            break;
                        }
                        return;
                    }
                    case 0x80000001: {
                        CMostProperty &property = m_596->m_8784;
                        unsigned char sink = m_600.sinkAt(i);
                        processSyncInitResponse(request, property, sink, operation);
                        switch (m_600.sinkAt(i)) {
                        case 1:
                        case 2:
                            m_800.clear();
                            break;
                        case 3:
                        case 4:
                            m_824.clear();
                            break;
                        default:
                            trace.warning(unhandledText);
                            break;
                        }
                        return;
                    }
                    }
                    break;
                }
            }
        }
        m_128.processEvent(message);
    } else {
        m_128.processEvent(message);
    }
}
