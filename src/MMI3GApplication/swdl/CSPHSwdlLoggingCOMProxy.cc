/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN14CCOMNumberListC1ERKS_=0x0831b288 _ZN14CCOMNumberListD1Ev=0x080728e0 */
#include "CSPHSwdlLoggingCOMProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CCOMStream &operator<<(CCOMStream &stream, const CSPHSwdlLoggingCOMProxy::EMessage &id) __asm__("FUN_086b60fa");
CCOMInput &readMessage(CCOMInput &stream, int &id) __asm__("FUN_086b60dc");

extern const CHBTraceInfo s_traceProcessNotify __asm__("d_09ce50bc");
extern const CHBTraceInfo s_traceInterfaceVersion __asm__("d_09ce50a4");
extern const char s_file[] __asm__("s_095c5af0");
extern const char s_processNotify[] __asm__("s_095c5b0c");

void CSPHSwdlLoggingCOMProxy::request2(unsigned id, const CHBString &device, const CHBString &module, unsigned version, const CHBString &name, int state, const CCOMNumberList &codes, unsigned count, unsigned long time, const CCOMNumberList &details)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request2 << id << device << module << version << name << state << codes << count << time << details;
        message.send(0);
    }
}

void CSPHSwdlLoggingCOMProxy::getInterfaceVersion()
{
    CHBTrace trace(&s_traceInterfaceVersion);
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Version);
        long major = 1;
        long minor = 1;
        message << m_name << major << minor;
        message.send(0);
    }
}

void CSPHSwdlLoggingCOMProxy::processNotify(CCOMInput &input)
{
    CHBTrace trace(&s_traceProcessNotify);
    int id = -1;
    readMessage(input, id);
    unsigned char flag = 0;
    input >> flag;
    int valid = flag != 0;
    trace.info(s_processNotify, id, valid);
    hbAssertFailed(53, s_file);
}
