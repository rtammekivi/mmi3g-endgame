/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBString.h"
#include "CHBTrace.h"
#include "libcImports.h"

#pragma interface

struct CDSIExceptionMap;

extern CDSIExceptionMap s_exceptionMap __asm__("d_09cf5e04");
extern const CHBTraceInfo s_processTrace __asm__("d_09cf607c");
extern const char s_received[] __asm__("s_095d50f8");
extern const char s_readFailed[] __asm__("s_095d511c");
extern const char s_setNotifications[] __asm__("s_095d513c");
extern const char s_clearNotifications[] __asm__("s_095d5168");
extern const char s_request[] __asm__("s_095d5194");
extern const char s_exception[] __asm__("s_095d51b8");
extern const char s_adapterFile[] __asm__("s_095d4d18");

int currentException(CDSIExceptionMap *map) __asm__("FUN_086fb6d4");
void setException(CDSIExceptionMap *map, int error) __asm__("FUN_086fb7b4");
void clearException(CDSIExceptionMap *map) __asm__("FUN_086fb854");
int startTime() __asm__("FUN_080807ac");
int elapsedTime(int start) __asm__("FUN_080966b0");

struct CDSIStream {
    CHBString text(int isFull) __asm__("FUN_08701228");
    int size() __asm__("FUN_08700ccc");
    int m_0[9];
    short m_type;
    int m_28[8];
    int m_state;
};

class CDSIServiceAdapter {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int processRequest(CDSIStream *stream);
    void processStream(CDSIStream *stream) __asm__("FUN_086fe6d8");
    const char *name() __asm__("FUN_086fcfd8");
    void processNotifications(CDSIStream *stream, int isSetting) __asm__("FUN_086fdf04");
    void recordCall(int, short function, unsigned size, int duration) __asm__("FUN_086fe4dc");
    int sendException(int error, CHBString text, short type) __asm__("FUN_086fe5dc");
    int m_4[35];
    int m_isMeasuring;
};

void CDSIServiceAdapter::processStream(CDSIStream *stream)
{
    CHBTrace trace(&s_processTrace);
    short type = 0;
    if (trace.isEnabled(64))
        trace.debug(s_received, name(), stream->text(0).c_str());
    if (stream->m_state == 104) {
        if (trace.isEnabled(64))
            trace.debug(s_readFailed, name());
        setException(&s_exceptionMap, 5);
    } else {
        int start = 0;
        if (m_isMeasuring)
            start = startTime();
        type = stream->m_type;
        if (type == -28672) {
            if (trace.isEnabled(64))
                trace.debug(s_setNotifications, name());
            processNotifications(stream, 1);
        } else if (type == -28671) {
            if (trace.isEnabled(64))
                trace.debug(s_clearNotifications, name());
            processNotifications(stream, 0);
        } else {
            if (trace.isEnabled(64))
                trace.debug(s_request, name());
            processRequest(stream);
        }
        if (m_isMeasuring && currentException(&s_exceptionMap) == -1) {
            int duration = elapsedTime(start);
            int size = stream->size();
            do {
                recordCall(1, type, size, duration);
            } while (0);
        }
    }
    if (currentException(&s_exceptionMap) != -1) {
        int exception = currentException(&s_exceptionMap);
        CHBString text;
        do {
            text.format(s_exception, name(), exception, -1, type);
        } while (0);
        clearException(&s_exceptionMap);
        sendException(-1, text, type);
        if (currentException(&s_exceptionMap) != -1)
            hbAssertFailed(325, s_adapterFile);
    }
}
