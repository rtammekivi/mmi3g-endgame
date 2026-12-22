/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN11CDiagStreamC1Ev=0x0807dd08 _ZN11CDiagStreamC1ERKS_=0x0807d454 _ZN11CDiagStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo s_telegramTrace __asm__("d_09cf5b98");
extern const char s_telegram[] __asm__("s_095d0f84");
extern const char s_byte[] __asm__("s_095d0fb4");

struct CDiagWriter {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void *data, int size);
};

class CDiagStream {
public:
    CDiagStream();
    CDiagStream(const CDiagStream &stream);
    ~CDiagStream();
    int write(const void *data, int size) { return (&m_writer)->write(data, size); }
    int m_0;
    CDiagWriter m_writer;
    int m_8[4];
};

struct CPDiagnosis {
    void sendDiagTelegram(int size, const unsigned char *data, unsigned function) __asm__("FUN_086f1818");
    void sendDiagTelegram(int size, const unsigned char *data) __asm__("FUN_086f1ba4");
    void send(unsigned function, const CDiagStream &stream) __asm__("FUN_086f4cb8");
};

void CPDiagnosis::sendDiagTelegram(int size, const unsigned char *data, unsigned function)
{
    CHBTrace trace(&s_telegramTrace);
    trace.info(s_telegram, function);
    if (!data)
        return;
    for (int i = 0; (i < size) & (i < 20); i++)
        trace.info(s_byte, data[i]);
    CDiagStream stream;
    stream.write(data, size);
    send(function, CDiagStream(stream));
}

void CPDiagnosis::sendDiagTelegram(int size, const unsigned char *data)
{
    CHBTrace trace(&s_telegramTrace);
    CDiagStream stream;
    if ((size > 1) & (data != 0)) {
        stream.write(data + 2, size - 2);
        unsigned short function = data[0] << 8 | data[1];
        trace.info(s_telegram, function);
        for (int i = 2; (i < size) & (i < 22); i++)
            trace.info(s_byte, data[i]);
        send(function, CDiagStream(stream));
    }
}
