/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1EPv=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo logDevInfo __asm__("d_09cf6b70");
extern const char resetText[] __asm__("s_095de740");
extern const char infoText[] __asm__("s_095de76c");
extern const char streamText[] __asm__("s_095de794");
extern const char failedText[] __asm__("s_095de7b4");

struct CMostMessage {
    char m_0[20];
    int m_opType;
    short m_24;
    unsigned short m_function;
};

class CHBMessageStream {
public:
    CHBMessageStream(void *data);
    ~CHBMessageStream();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void *buf, unsigned len);
    bool readByte(unsigned char &b) { return read(&b, 1) == 1; }
    unsigned remaining() const { return m_size > m_pos ? m_size - m_pos : 0; }
    unsigned size() const { return m_size; }

    int m_4[3];
    unsigned m_size;
    unsigned m_pos;
};

inline bool sameInfo(int current, int info)
{
    return info == current;
}

class CLogDevInfoProperty {
public:
    virtual void v0();
    virtual void v1();
    virtual void cancel();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual int notifyClients();

    int code() const __asm__("FUN_087590bc");
    int info() const __asm__("FUN_087590d8");
    int setCode(int code) __asm__("FUN_087590f4");
    int setInfo(int info) __asm__("FUN_0875914c");
    int setFlags(int flags) __asm__("FUN_087591a4");
    void setOk() __asm__("FUN_08741d84");
    int process() __asm__("FUN_08099b1a");

    void clearPending() { reinterpret_cast<int &>(m_pending) = 0; }

    char m_4[80];
    void *m_pending;
};

struct CRemoteAccessProperties {
    char m_0[184];
    CLogDevInfoProperty m_184;
};

struct CRemotePayload {
    void *data() __asm__("FUN_0809baa4");
};

class CRemoteService {
public:
    int reset() __asm__("FUN_08c5d65c");

    char m_0[0x1d8];
    CRemotePayload m_payload;
};

class CRemoteSession {
public:
    CRemoteService *service() __asm__("FUN_08754eb8");
};

class CRemoteAccessDevImpl {
public:
    void processLogDevInfoEvent(const CMostMessage &message) __asm__("FUN_08742b28");

private:
    char m_0[160];
    CRemoteAccessProperties *m_160;
    int m_164[7];
    CRemoteSession *m_192;
};

inline unsigned char convertFlags(unsigned char f)
{
    unsigned out = f & 0x10;
    if ((f >> 5) & 1)
        out |= 8;
    unsigned top = f & 0x80;
    top |= out;
    if ((f >> 6) & 1)
        top |= 1;
    return top;
}

void CRemoteAccessDevImpl::processLogDevInfoEvent(const CMostMessage &message)
{
    CHBTrace trace(&logDevInfo);
    switch (message.m_opType) {
    case 11:
        trace.info(resetText);
        m_192->service()->reset();
        break;
    case 1:
        trace.info(infoText);
        if (message.m_function == 0xd0b) {
            CHBMessageStream stream(m_192->service()->m_payload.data());
            trace.info(streamText, stream.remaining(), stream.size());
            unsigned char mode, b1, b2, hi, lo, info, flags;
            if (stream.readByte(mode) && stream.readByte(b1) && stream.readByte(b2)) {
                if (stream.readByte(hi) && stream.readByte(lo)) {
                    unsigned high = hi << 8;
                    int id = lo;
                    id |= high;
                    if (id != 0) {
                        bool ok = stream.readByte(info) && stream.readByte(flags);
                        if (ok && (mode == 2 || (mode == 1 && m_160->m_184.code() == id && sameInfo(m_160->m_184.info(), info)))) {
                            flags = convertFlags(flags);
                            CLogDevInfoProperty &prop = m_160->m_184;
                            prop.setCode(id);
                            prop.setInfo(info);
                            prop.setFlags(flags);
                            prop.notifyClients();
                            prop.process();
                        }
                    }
                }
            }
        }
        break;
    case 16:
        if (message.m_function == 0xd0b) {
            trace.info(failedText);
            CLogDevInfoProperty &prop = m_160->m_184;
            prop.cancel();
            prop.setOk();
            prop.clearPending();
            prop.notifyClients();
            prop.process();
        }
        break;
    }
}
