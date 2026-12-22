/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CDiagStreamC1ERKS_=0x0807d454 _ZN11CDiagStreamD1Ev=0x0807d524 _ZN13CDiagTelegramC1Ei=0x08fd9ba8 _ZN13CDiagTelegramD1Ev=0x08fda0dc */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_receiveTrace __asm__("d_09cf5bbc");
extern const char s_fblock[] __asm__("s_095d0fbc");
extern const char s_function[] __asm__("s_095d0fc8");
extern const char s_activated[] __asm__("s_095d0fd4");
extern const char s_set[] __asm__("s_095d0fe0");
extern const char s_notStarted[] __asm__("s_095d0fec");
extern const char s_byte[] __asm__("s_095d0fb4");
extern const char s_noData[] __asm__("s_095d1010");
extern const char s_reason[] __asm__("s_095d1030");

class CDiagStream {
public:
    CDiagStream(const CDiagStream &stream);
    ~CDiagStream();
    CDiagStream &operator=(const CDiagStream &stream) __asm__("FUN_0807d6b4");
    int size() const { return m_size; }
    const unsigned char *data() const __asm__("FUN_0807d964");
    int m_0[4];
    int m_size;
    int m_14;
};

class CDiagTelegram {
public:
    CDiagTelegram(int kind);
    ~CDiagTelegram();
    int append(const void *data, int size, int) __asm__("FUN_08fda578");
    int m_0[15];
};

struct CDiagHeader {
    unsigned m_reason;
    unsigned short m_fblock;
    unsigned short m_function;
    int m_8[2];
    int m_size;
};

struct CDiagMessage {
    int m_0[5];
    CDiagHeader m_header;
};

class CDiagJob {
public:
    virtual void v0();
    virtual void release();
};

struct CDiagTimer;

int timerKind(CDiagTimer *timer) __asm__("FUN_086f16ac");
CDiagJob *timerJob(CDiagTimer *timer) __asm__("FUN_086f16ec");
void operator delete(void *);

struct CPDiagnosis {
    void receive(const CDiagMessage *message) __asm__("FUN_086f1904");
    void activate(CDiagStream stream) __asm__("FUN_086f4c58");
    const CDiagStream &streamOf(int function, int size) __asm__("FUN_086f4c90");
    int startupResult() __asm__("FUN_08fd3b4c");
    const unsigned char *startupData() __asm__("FUN_08fd3b64");
    void sendDiagTelegram(int size, const unsigned char *data, unsigned function) __asm__("FUN_086f1818");
    void process(const CDiagTelegram &telegram, int kind) __asm__("FUN_08fd3a20");
    void restart(CDiagTimer *timer) __asm__("FUN_08fd3a88");
    int m_0[51];
    CDiagStream m_stream;
    int m_e4[5];
    CDiagTimer *m_timer;
};

void CPDiagnosis::receive(const CDiagMessage *const message)
{
    CHBTrace trace(&s_receiveTrace);
    if (trace.isEnabled(64))
        trace.debug(s_fblock, message->m_header.m_fblock);
    if (trace.isEnabled(64))
        trace.debug(s_function, message->m_header.m_function);
    const CDiagHeader &header = message->m_header;
    switch (header.m_reason) {
    case 12:
        activate(m_stream);
        trace.info(s_activated);
        break;
    case 0:
    case 2:
    case 6:
    case 8: {
        trace.info(s_set);
        int function = message->m_header.m_function;
        const CDiagStream &content = streamOf(function, header.m_size);
        m_stream = content;
        if (!startupResult()) {
            sendDiagTelegram(10, startupData(), function);
            trace.info(s_notStarted);
            return;
        }
        unsigned char bytes[2];
        bytes[0] = function >> 8;
        bytes[1] = function;
        CDiagTelegram telegram(2);
        telegram.append(bytes, 2, 0);
        int size = m_stream.size();
        const unsigned char *data = m_stream.data();
        int hasData = size > 0 && data;
        if (hasData) {
            for (int i = 0; ((i < size) & (i < 20)) != 0; i++)
                trace.info(s_byte, data[i]);
            telegram.append(m_stream.data(), size, 0);
            process(telegram, 255);
            if (m_timer) {
                unsigned short count = 1;
                if (timerKind(m_timer) == 10)
                    count = 2;
                for (unsigned short i = 0; i < count; i++)
                    restart(m_timer);
                CDiagJob *job = timerJob(m_timer);
                if (job)
                    job->release();
                operator delete(m_timer);
                m_timer = 0;
            }
        } else {
            trace.info(s_noData);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(s_reason, message->m_header.m_reason);
        break;
    }
}
