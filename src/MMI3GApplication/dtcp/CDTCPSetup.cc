/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CDTCPSetupC1Ev=0x086f06dc _ZTV10CDTCPSetup=0x095d0514 _ZN14CDTCPSetupStubC2Ev=0x08fd1e08 _ZN13CTimerHandlerC2Ev=0x08075388 _ZN11CDSPChannelC1Ev=0x08739e14 _ZN11CDSPMessageC1Ev=0x0873a00c _ZN11CDSPMessageD1Ev=0x0873a0e0 _ZN13CSignalStreamC1Ev=0x0807dd08 _ZN13CSignalStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"
#pragma interface

extern const CHBTraceInfo s_setupTrace __asm__("d_09cf5b74");
extern const CHBTraceInfo s_parameterTrace __asm__("d_09cf5b44");
extern const char s_noChannel[] __asm__("s_095d0600");
extern const char s_channelOpened[] __asm__("s_095d0630");
extern const CHBTraceInfo s_mappingTrace __asm__("d_09cf5b68");
extern const char s_loadingMapping[] __asm__("s_095d0860");
extern const char s_seedLength[] __asm__("s_095d0884");
extern const char s_loadingSeed[] __asm__("s_095d08d4");
extern const CHBTraceInfo s_keyTrace __asm__("d_09cf5b50");
extern const char s_loadingKeys[] __asm__("s_095d09ac");
extern const char s_keyLength[] __asm__("s_095d09ec");
extern const char s_engineeringKey[] __asm__("s_095d0a34");
extern const char s_productionKey[] __asm__("s_095d0a68");
extern const unsigned char s_engineeringKeys[] __asm__("d_095d056c");
extern const CHBTraceInfo s_revocationTrace __asm__("d_09cf5b5c");
extern const char s_loadingRevocation[] __asm__("s_095d08f0");
extern const char s_revocationLength[] __asm__("s_095d0924");
extern const char s_sendingRevocation[] __asm__("s_095d097c");
extern const CHBTraceInfo s_sendTrace __asm__("d_09cf5b38");
extern const char s_sendFailed[] __asm__("s_095d07dc");
extern const char s_sent[] __asm__("s_095d082c");
extern const char s_loading[] __asm__("s_095d0a98");
extern const char s_source[] __asm__("s_095d0ac8");
extern const char s_packetFormat[] __asm__("s_095d0ae0");
extern const char s_mediaType[] __asm__("s_095d0af8");
extern const char s_packetLength[] __asm__("s_095d0b10");
extern const char s_frameSize[] __asm__("s_095d0b28");

const char *functionName(unsigned short function) __asm__("FUN_086f0858");
const char *commandName(unsigned char command) __asm__("FUN_086f092c");

class CDSPChannel {
public:
    CDSPChannel();
    int open() __asm__("FUN_08739e9c");
    int send(const void *data, unsigned size) __asm__("FUN_08739e6c");
    int lastError() __asm__("FUN_08739e5c");
    int m_0[4];
};

struct CSignalWriter {
    int put(const unsigned char &value) __asm__("FUN_0805e97e");
    int put(const unsigned short &value) __asm__("FUN_0805e9ba");
    int m_0[5];
};

class CSignalStream {
public:
    CSignalStream();
    ~CSignalStream();
    void clear() __asm__("FUN_0807a1cc");
    void put(const unsigned char &value) { m_writer.put(value); }
    void put(const unsigned short &value) { m_writer.put(value); }
    int m_0;
    CSignalWriter m_writer;
};

struct CSignalReader {
    int get(unsigned char &value) __asm__("FUN_0805e960");
    unsigned remaining() const { return m_end > m_at ? m_end - m_at : 0; }
    int m_0[4];
    unsigned m_end;
    unsigned m_at;
};

class CDSPMessage {
public:
    CDSPMessage();
    ~CDSPMessage();
    void close() __asm__("FUN_0873a0ee");
    unsigned char m_words;
    int m_4;
    unsigned char m_target;
    unsigned char m_source;
    unsigned short m_function;
    unsigned char m_command;
    unsigned char m_data[247];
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
    virtual void startExchange();
    virtual void v9();
    virtual void waitForRevocation();
    virtual void v11();
    virtual void waitForKeys();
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
    void loadKeys(CSignalReader *keys) __asm__("FUN_086f0d9c");
    void loadRevocationList(CSignalReader *list) __asm__("FUN_086f0c3c");
    void loadStreamMapping(CSignalReader *seed) __asm__("FUN_086f0af0");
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

void appendStream(CDSPMessage *message, const CSignalStream &stream) __asm__("FUN_086f06ac");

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
    stream.put(parameters->m_source);
    stream.put(parameters->m_packetFormat);
    stream.put(parameters->m_mediaType);
    stream.put(parameters->m_packetLength);
    stream.put(parameters->m_frameSize);
    stream.put((unsigned char)3);
    send(4000, 2, stream);
    waitForAnswer();
}

void CDTCPSetup::loadStreamMapping(CSignalReader *seed)
{
    CHBTrace trace(&s_mappingTrace);
    trace.info(s_loadingMapping);
    CSignalStream mapping;
    mapping.put((unsigned char)6);
    mapping.put((unsigned char)1);
    send(4004, 2, mapping);
    if (seed->remaining() != 20)
        trace.error(s_seedLength, seed->remaining(), 20);
    CSignalStream stream;
    unsigned char byte;
    unsigned short length = 0;
    stream.put(length);
    for (int i = 0; i < 20; i++) {
        byte = 0;
        if (seed->remaining())
            seed->get(byte);
        stream.put(byte);
    }
    trace.info(s_loadingSeed);
    send(3845, 2, stream);
    startExchange();
}

void CDTCPSetup::loadRevocationList(CSignalReader *list)
{
    CHBTrace trace(&s_revocationTrace);
    if (trace.isEnabled(64))
        trace.debug(s_loadingRevocation, list->remaining());
    if (list->remaining() != 1024)
        trace.error(s_revocationLength, 1024, list->remaining());
    unsigned char byte;
    for (unsigned char index = 0; index <= 7; index++) {
        CSignalStream stream;
            byte = 1;
        stream.put(byte);
        stream.put(index);
        for (unsigned char i = 0; i < 128; i++) {
            byte = 0;
            if (list->remaining())
                list->get(byte);
            stream.put(byte);
        }
        trace.info(s_sendingRevocation, index, 7);
        send(3845, 2, stream);
    }
    waitForRevocation();
}


void CDTCPSetup::send(int function, int command, const CSignalStream &stream)
{
    CHBTrace trace(&s_sendTrace);
    CDSPMessage message;
    message.m_target = 0xf1;
    message.m_source = 1;
    message.m_function = function;
    message.m_command = command;
    appendStream(&message, stream);
    message.close();
    unsigned char size = message.m_words * 4;
    int result = m_channel.send(&message.m_4, size);
    if (result < 0)
        trace.error(s_sendFailed, result, m_channel.lastError());
    else if (trace.isEnabled(64)) {
        unsigned char target = message.m_target;
        unsigned char source = message.m_source;
        const char *name = functionName(message.m_function);
        const char *command = commandName(message.m_command);
        trace.debug(s_sent, target, source, name, command);
    }
}


void CDTCPSetup::loadKeys(CSignalReader *keys)
{
    CHBTrace trace(&s_keyTrace);
    if (trace.isEnabled(64))
        trace.debug(s_loadingKeys, keys->remaining());
    if (keys->remaining() != 148)
        trace.error(s_keyLength, 148);
    CSignalStream stream;
    unsigned char byte;
    int isEngineering = 1;
    int i;
    for (i = 0; i < 40; i++) {
        if (keys->remaining()) {
            keys->get(byte);
            stream.put(byte);
            if (byte)
                isEngineering = 0;
        } else {
            isEngineering = 1;
            break;
        }
    }
    if (isEngineering == 1) {
        trace.info(s_engineeringKey);
        stream.clear();
        for (i = 0; i < 148; i++)
            stream.put(s_engineeringKeys[i]);
    } else {
        trace.info(s_productionKey);
        for (i = 0; i < 108; i++) {
            byte = 0;
            if (keys->remaining())
                keys->get(byte);
            stream.put(byte);
        }
    }
    send(3841, 2, stream);
    waitForKeys();
}
