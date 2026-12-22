/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN9CDiagTextC1Ei=0x086f169c _ZN10CDiagBytesC1Ei=0x08386b84 _ZN10CDiagBytesD1Ev=0x0835cd58 _ZN12CDiagNumbersC1Ei=0x080728b0 _ZN12CDiagNumbersD1Ev=0x080728e0 _ZN12CDiagMessageC1EiijiiP13CDiagTelegram=0x08fd716c _ZN11CDiagStreamC1Ei=0x0807dc60 _ZN11CDiagStreamD1Ev=0x0807d524 _ZN9CHBStringC1EPKcj=0x08078018 _ZN15CDiagDescriptorC1Eii=0x086f176e */
#define CHBSTRING_SIZED_CTOR
#include "CHBString.h"
#include "CHBTrace.h"

#pragma interface

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
void *operator new[](size_t size);

extern const CHBTraceInfo s_systemTrace __asm__("d_09cf5b8c");
extern const char s_byte[] __asm__("s_095d0fb4");
extern const char s_scopeAndKey[] __asm__("s_095d18c0");
extern const char s_writeInt[] __asm__("s_095d1904");
extern const char s_writeBuffer[] __asm__("s_095d1918");
extern const char s_writeArray[] __asm__("s_095d1930");
extern const char s_arrayValue[] __asm__("s_095d1944");
extern const char s_writeString[] __asm__("s_095d194c");
extern const char s_wrongSetType[] __asm__("s_095d1964");
extern const char s_readInt[] __asm__("s_095d19ac");
extern const char s_readBuffer[] __asm__("s_095d19d8");
extern const char s_readString[] __asm__("s_095d1a04");
extern const char s_readArray[] __asm__("s_095d1a30");
extern const char s_wrongGetType[] __asm__("s_095d1a5c");
extern const char s_wrongCommand[] __asm__("s_095d1aa4");
extern const char s_enterSession[] __asm__("s_095d1ae0");
extern const char s_exitSession[] __asm__("s_095d1b3c");
extern const char s_invalidId[] __asm__("s_095d1b98");
extern const char s_messageSent[] __asm__("s_095d1c04");
extern const char s_messageData[] __asm__("s_095d1c1c");
extern const char s_addId[] __asm__("s_095d1c30");
extern const char s_wrongScope[] __asm__("s_095d1c54");

class CDiagText {
public:
    CDiagText(int kind);
    int m_0;
};

struct CDiagTelegram {
    unsigned size() __asm__("FUN_08fd6558");
    unsigned short count() __asm__("FUN_08fd67a4");
    unsigned number(unsigned short index) __asm__("FUN_08fd6760");
    void appendByte(unsigned char value) __asm__("FUN_08fd70c4");
};

CDiagTelegram *createTelegram(const void *data, int size) __asm__("FUN_08fd6fa4");
void readBytes(CDiagTelegram *telegram, unsigned char *to, CDiagText *text) __asm__("FUN_08fd648c");

class CDiagBytes {
public:
    CDiagBytes(int size);
    ~CDiagBytes();
    void append(const char &value) __asm__("FUN_0832bf24");
    int m_0[4];
};

class CDiagNumbers {
public:
    CDiagNumbers(int size);
    ~CDiagNumbers();
    void append(const int &value) __asm__("FUN_0806dfe8");
    int m_0[4];
};

class CDiagSender {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    int m_4[3];
};

class CDiagJob {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void start();
    CDiagSender *m_sender;
};

class CDiagMessage {
public:
    CDiagMessage(int operation, int scope, unsigned key, int function, int type, CDiagTelegram *telegram);
    int operation() const __asm__("FUN_086f16ac");
    int scope() const __asm__("FUN_086f16bc");
    unsigned key() const __asm__("FUN_086f16cc");
    int type() const __asm__("FUN_086f16dc");
    CDiagTelegram *telegram() const __asm__("FUN_086f16ec");
    void setError() __asm__("FUN_086f16fc");
    int m_0[7];
};

CDiagJob *createJob(const CDiagMessage &message) __asm__("FUN_086f2f7c");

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
    CDiagStream(int size);
    ~CDiagStream();
    int write(const void *data, int size) { return (&m_writer)->write(data, size); }
    unsigned size() const { return m_size; }
    const unsigned char *data() const __asm__("FUN_0807d964");
    int m_0;
    CDiagWriter m_writer;
    int m_8[2];
    unsigned m_size;
    int m_14;
};

struct CPersistence {
    void writeInt(int scope, long long key, int value) __asm__("FUN_08719684");
    void writeBuffer(int scope, long long key, const CDiagBytes &value) __asm__("FUN_08719c9c");
    void writeArray(int scope, long long key, const CDiagNumbers &value) __asm__("FUN_08719d58");
    void writeString(int scope, long long key, const CHBString &value) __asm__("FUN_08719760");
    void readInt(int scope, long long key) __asm__("FUN_087196d0");
    void readBuffer(int scope, long long key) __asm__("FUN_08719718");
    void readString(int scope, long long key) __asm__("FUN_087197bc");
    void readArray(int scope, long long key) __asm__("FUN_08719804");
    void enterSession(const int &client) __asm__("FUN_087198e4");
    void exitSession(const int &client) __asm__("FUN_0871991c");
};

struct CLockSubject {
    void send(unsigned key, const CDiagStream &stream) __asm__("FUN_087069c0");
};

class CDiagDescriptor {
public:
    CDiagDescriptor(int operation, int type);
    int m_0[2];
};

struct CDiagFunctions {
    int add(const int &key, const CDiagDescriptor &descriptor) __asm__("FUN_086f3914");
    int m_0[4];
};

struct CPDiagnosis {
    void sendMessageToSystem(CDiagMessage *message) __asm__("FUN_086f3950");
    int m_0[47];
    CDiagSender m_sender;
    int m_cc[8];
    CPersistence *m_power;
    CLockSubject *m_lock;
    int m_f4;
    CDiagMessage *m_pending;
    int m_fc;
    CDiagFunctions m_functions;
};

void CPDiagnosis::sendMessageToSystem(CDiagMessage *message)
{
    CHBTrace trace(&s_systemTrace);
    if (!message)
        return;
    CDiagTelegram *telegram = message->telegram();
    int scope = message->scope();
    if (scope == -99)
        scope = 100;
    switch (scope) {
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
    case 105:
    case 106:
    case 107: {
        unsigned keyLow = message->key();
        long long key = keyLow;
        trace.info(s_scopeAndKey, scope, keyLow);
        scope -= 100;
        switch (message->operation()) {
        case 1:
            switch (message->type()) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                if (trace.isEnabled(64))
                    trace.debug(s_writeInt, telegram->number(0));
                m_power->writeInt(scope, key, telegram->number(0));
                break;
            case 11: {
                unsigned char *data = new unsigned char[telegram->size()];
                if (data) {
                    CDiagText text(1);
                    readBytes(telegram, data, &text);
                    CDiagBytes bytes(telegram->size());
                    if (trace.isEnabled(64))
                        trace.debug(s_writeBuffer, telegram->size());
                    for (unsigned i = 0; i < telegram->size(); i++) {
                        bytes.append((char)data[i]);
                        trace.info(s_byte, data[i]);
                    }
                    m_power->writeBuffer(scope, key, bytes);
                    delete[] data;
                }
                break;
            }
            case 14: {
                CDiagNumbers numbers(telegram->count());
                if (trace.isEnabled(64))
                    trace.debug(s_writeArray, telegram->size());
                for (unsigned i = 0; i < telegram->size(); i++) {
                    numbers.append((int)telegram->number(i));
                    if (trace.isEnabled(64))
                        trace.debug(s_arrayValue, telegram->number(i));
                }
                m_power->writeArray(scope, key, numbers);
                break;
            }
            case 13: {
                int length = telegram->count();
                if (trace.isEnabled(64))
                    trace.debug(s_writeString, length);
                unsigned char *data = new unsigned char[length];
                if (data) {
                    CDiagText text(1);
                    readBytes(telegram, data, &text);
                    CHBString string((const char *)data, length);
                    m_power->writeString(scope, key, string);
                    delete[] data;
                }
                break;
            }
            default:
                trace.error(s_wrongSetType, message->type());
                break;
            }
            break;
        case 2:
            switch (message->type()) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                trace.info(s_readInt);
                m_power->readInt(scope, key);
                break;
            case 11:
                trace.info(s_readBuffer);
                m_power->readBuffer(scope, key);
                break;
            case 13:
                trace.info(s_readString);
                m_power->readString(scope, key);
                break;
            case 14:
                trace.info(s_readArray);
                m_power->readArray(scope, key);
                break;
            default:
                trace.error(s_wrongGetType, message->type());
                break;
            }
            break;
        default:
            trace.error(s_wrongCommand, message->operation());
            break;
        }
        break;
    }
    case 50: {
        if (message->operation() == 11)
            return;
        if (m_pending)
            operator delete(m_pending);
        CDiagTelegram *answer = createTelegram(0, 0);
        answer->appendByte(119);
        int operation = message->operation();
        unsigned key = message->key();
        m_pending = new CDiagMessage(operation, 50, key, -99, 2, answer);
        break;
    }
    case 200: {
        CDiagTelegram *answer = createTelegram(0, 0);
        if (answer)
            answer->appendByte(1);
        CDiagMessage reply(message->operation(), scope, message->key(), -99, message->type(), answer);
        if (message->key() == 1 && message->operation() == 1 && telegram) {
            if (telegram->number(0) == 1) {
                trace.info(s_enterSession);
                m_power->enterSession(2);
            } else {
                trace.info(s_exitSession);
                m_power->exitSession(2);
            }
        } else {
            trace.info(s_invalidId, message->key(), message->operation());
            reply.setError();
        }
        CDiagJob *job = createJob(reply);
        job->m_sender = &m_sender;
        job->start();
        break;
    }
    case 201: {
        unsigned short size = 0;
        int error = 0;
        CDiagTelegram *content = message->telegram();
        if (content)
            size = content->size();
        CDiagStream stream(size);
        if (size) {
            unsigned char *data = new unsigned char[size];
            if (data) {
                CDiagText text(1);
                readBytes(content, data, &text);
                if (size != stream.write(data, size))
                    error = 1;
                delete[] data;
            } else {
                error = 2;
            }
        }
        if (!error) {
            m_lock->send(message->key(), stream);
            trace.info(s_messageSent);
            for (unsigned short i = 0; i < stream.size(); i++)
                trace.info(s_messageData, i, stream.data()[i]);
            trace.info(s_addId, message->key(), message->operation());
            m_functions.add((int)message->key(), CDiagDescriptor(message->operation(), message->type()));
        } else {
            CDiagTelegram *answer = createTelegram(0, 0);
            if (answer)
                answer->appendByte(error);
            CDiagMessage reply(message->operation(), 200, message->key(), -99, message->type(), answer);
            reply.setError();
            CDiagJob *job = createJob(reply);
            job->m_sender = &m_sender;
            job->start();
        }
        break;
    }
    default:
        trace.error(s_wrongScope, message->scope());
        break;
    }
}
