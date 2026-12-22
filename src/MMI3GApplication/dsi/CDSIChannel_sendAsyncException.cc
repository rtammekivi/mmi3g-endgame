/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CDSITelegramC1Eisiiii=0x08700b78 */
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);

extern const CHBTraceInfo s_exceptionTrace __asm__("d_09cf60bc");
extern const char s_sendingException[] __asm__("s_095d561c");
extern const char s_payload[] __asm__("s_095d5650");
extern const char s_channelFile[] __asm__("s_095d560c");
extern int s_channelState __asm__("d_09cf5e04");
int waitForState(int *state) __asm__("FUN_086fb6d4");
int nextSerial() __asm__("FUN_08700ad0");

class CDSITelegram {
public:
    CDSITelegram(int type, short id, int kind, int command, int serial, int size);
    virtual void v0();
    virtual void release();
    int payload() __asm__("FUN_08700ccc");
    int header() __asm__("FUN_086fcee4");
    int capacity() { return m_capacity - header(); }
    void setException(int code, const CHBString &text, int serial) __asm__("FUN_08700d14");
    int m_4[10];
    unsigned char m_isAsync;
    unsigned char m_isException;
    int m_30[5];
    int m_capacity;
    int m_48[2];
};

class CDSIChannel {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int send(CDSITelegram *telegram);
    int sendAsyncException(int type, int id, int code, const CHBString &text, int serial) __asm__("FUN_086fef64");
};

int CDSIChannel::sendAsyncException(int type, int id, int code, const CHBString &text, int serial)
{
    CHBTrace trace(&s_exceptionTrace);
    if (trace.isEnabled(64))
        trace.debug(s_sendingException, type, id, code, text.c_str(), code);
    CDSITelegram *telegram = new CDSITelegram(type, id, 4, -26224, nextSerial(), 256);
    telegram->setException(code, CHBString(text), serial);
    if (waitForState(&s_channelState) != -1) {
        if (telegram)
            telegram->release();
        if (waitForState(&s_channelState) != -1)
            return 0;
    }
    int limit = telegram->m_capacity;
    limit -= telegram->header();
    limit -= 2;
    int payload = telegram->payload();
    if (payload > limit) {
        trace.error(s_payload, payload, limit);
        hbAssertFailed(295, s_channelFile);
    }
    telegram->m_isAsync = 1;
    telegram->m_isException = 1;
    return send(telegram);
}
