/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN9CHBStringD1Ev=0x08077774 */
#include "CSPHSwdlProgressCOMProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CCOMStream &operator<<(CCOMStream &stream, const CSPHSwdlProgressCOMProxy::EMessage &id) __asm__("FUN_086ba2d2");
CCOMInput &readMessage(CCOMInput &stream, int &id) __asm__("FUN_086ba2b4");
CCOMInput &readStep(CCOMInput &stream, int &step) __asm__("FUN_086ba30e");
CCOMInput &readResult(CCOMInput &stream, int &result) __asm__("FUN_086ba34a");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlProgressPhase &value) __asm__("FUN_086ba2f0");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlProgressStep &value) __asm__("FUN_086ba32c");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlUpdateVersion &value) __asm__("FUN_086b3a0a");

extern const CHBTraceInfo s_traceProcessNotify __asm__("d_09ce5104");
extern const CHBTraceInfo s_traceProcessRequest __asm__("d_09ce50f8");
extern const char s_processRequest[] __asm__("s_095c6030");
extern const char s_unknownRequest[] __asm__("s_095c6060");
extern const char s_file[] __asm__("s_095c5fdc");
extern const char s_processNotify[] __asm__("s_095c5ffc");

void CSPHSwdlProgressCOMProxy::request0(int current, int total, unsigned char percent, const CHBString &text)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request0 << current << total << percent << text;
        message.send(0);
    }
}

void CSPHSwdlProgressCOMProxy::request1(const CSwdlProgressPhase &phase, bool finished, const CHBString &text)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request1 << phase << finished << text;
        message.send(0);
    }
}

void CSPHSwdlProgressCOMProxy::request2(const CSwdlProgressStep &step, const CHBString &device, bool finished, int current, int total, const CHBString &text)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request2 << step << device << finished << current << total << text;
        message.send(0);
    }
}

void CSPHSwdlProgressCOMProxy::request3(const CSwdlProgressStep &step, const CHBString &text)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request3 << step << text;
        message.send(0);
    }
}

void CSPHSwdlProgressCOMProxy::update1(const CSwdlrogressUpdate &update, const CSwdlUpdateVersion &version)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        update.write(stream << Update1 << version);
        message.send(0);
    }
}

void CSPHSwdlProgressCOMProxy::processRequest(CCOMInput &input)
{
    CHBTrace trace(&s_traceProcessRequest);
    int id = -1;
    readMessage(input, id);
    trace.info(s_processRequest, id);
    switch (id) {
    case 0: {
        CHBString text;
        input >> text;
        reply0(text);
        break;
    }
    case 1: {
        int step;
        readStep(input, step);
        CHBString text;
        input >> text;
        int result;
        readResult(input, result);
        reply1(step, text, result);
        break;
    }
    default:
        trace.error(s_unknownRequest, id);
    }
}

void CSPHSwdlProgressCOMProxy::processNotify(CCOMInput &input)
{
    CHBTrace trace(&s_traceProcessNotify);
    int id = -1;
    readMessage(input, id);
    unsigned char flag = 0;
    input >> flag;
    int valid = flag != 0;
    trace.info(s_processNotify, id, valid);
    if (id == Update0)
        notify(id, valid);
    else if (id == Update1)
        notify(id, valid);
    else if (id == Update2)
        notify(id, valid);
    else if (id == Update3)
        notify(id, valid);
    else if (id == Update4)
        notify(id, valid);
    else if (id == Update5)
        notify(id, valid);
    else if (id == Request0)
        notify(id, valid);
    else if (id == Request1)
        notify(id, valid);
    else if (id == Request2)
        notify(id, valid);
    else if (id == Request3)
        notify(id, valid);
    else
        hbAssertFailed(73, s_file);
}
