/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CDTCPSetupC1Ev=0x086f06dc _ZTV10CDTCPSetup=0x095d0514 _ZN14CDTCPSetupStubC2Ev=0x08fd1e08 _ZN13CTimerHandlerC2Ev=0x08075388 _ZN11CDSPChannelC1Ev=0x08739e14 _ZN13CSignalStreamC1Ev=0x0807dd08 _ZN13CSignalStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"
#pragma interface

extern const CHBTraceInfo s_setupTrace __asm__("d_09cf5b74");
extern const CHBTraceInfo s_parameterTrace __asm__("d_09cf5b44");
extern const char s_noChannel[] __asm__("s_095d0600");
extern const char s_channelOpened[] __asm__("s_095d0630");
extern const char s_loading[] __asm__("s_095d0a98");
extern const char s_source[] __asm__("s_095d0ac8");
extern const char s_packetFormat[] __asm__("s_095d0ae0");
extern const char s_mediaType[] __asm__("s_095d0af8");
extern const char s_packetLength[] __asm__("s_095d0b10");
extern const char s_frameSize[] __asm__("s_095d0b28");

class CDSPChannel {
public:
    CDSPChannel();
    int open() __asm__("FUN_08739e9c");
    int m_0[4];
};

struct CSignalWriter {
    void put(const unsigned char &value) __asm__("FUN_0805e97e");
    void put(const unsigned short &value) __asm__("FUN_0805e9ba");
    int m_0[5];
};

class CSignalStream {
public:
    CSignalStream();
    ~CSignalStream();
    int m_0;
    CSignalWriter m_writer;
};

struct CDTCPMostParameters {
    unsigned char m_source;
    unsigned char m_packetFormat;
    unsigned char m_mediaType;
    unsigned short m_packetLength;
    unsigned short m_frameSize;
};

class CDTCPSetupStub {
public:
    CDTCPSetupStub();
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
    virtual void v12();
    virtual void waitForAnswer();
    virtual void v14();
    int m_4[26];
};

class CTimerHandler {
public:
    CTimerHandler();
    virtual void timeout();
    int m_4[4];
};

class CDTCPSetup : public CDTCPSetupStub, public CTimerHandler {
public:
    CDTCPSetup();
    virtual void v0();
    virtual void timeout();
    void loadMostParameters(const CDTCPMostParameters *parameters) __asm__("FUN_086f0f38");
    void send(int timeout, int command, const CSignalStream &stream) __asm__("FUN_086f09c4");
    CDSPChannel m_channel;
};

CDTCPSetup::CDTCPSetup()
{
    CHBTrace trace(&s_setupTrace);
    if (!m_channel.open())
        trace.error(s_noChannel);
    else
        trace.info(s_channelOpened);
}

void CDTCPSetup::loadMostParameters(const CDTCPMostParameters *parameters)
{
    CHBTrace trace(&s_parameterTrace);
    trace.info(s_loading);
    trace.info(s_source, parameters->m_source);
    trace.info(s_packetFormat, parameters->m_packetFormat);
    trace.info(s_mediaType, parameters->m_mediaType);
    trace.info(s_packetLength, parameters->m_packetLength);
    trace.info(s_frameSize, parameters->m_frameSize);
    CSignalStream stream;
    CSignalWriter &writer = stream.m_writer;
    writer.put(parameters->m_source);
    writer.put(parameters->m_packetFormat);
    writer.put(parameters->m_mediaType);
    writer.put(parameters->m_packetLength);
    writer.put(parameters->m_frameSize);
    writer.put((unsigned char)3);
    send(4000, 2, stream);
    waitForAnswer();
}
