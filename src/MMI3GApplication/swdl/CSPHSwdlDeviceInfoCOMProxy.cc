/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN14CCOMStringListC1ERKS_=0x0806c508 _ZN14CCOMStringListD1Ev=0x0804d4b0 _ZN12CCOMByteListC1ERKS_=0x08085a24 _ZN12CCOMByteListD1Ev=0x0808588c _ZN14CCOMNumberListC1ERKS_=0x0831b288 _ZN14CCOMNumberListD1Ev=0x080728e0 */
#include "CSPHSwdlDeviceInfoCOMProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CCOMStream &operator<<(CCOMStream &stream, const CSPHSwdlDeviceInfoCOMProxy::EMessage &id) __asm__("FUN_086bb16e");
CCOMInput &readMessage(CCOMInput &stream, int &id) __asm__("FUN_086bb150");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlDeviceInfoKind &value) __asm__("FUN_086bb1aa");

extern const CHBTraceInfo s_traceProcessNotify __asm__("d_09ce5128");
extern const CHBTraceInfo s_traceInterfaceVersion __asm__("d_09ce5110");
extern const char s_file[] __asm__("s_095c626c");
extern const char s_processNotify[] __asm__("s_095c628c");

void CSPHSwdlDeviceInfoCOMProxy::request9(const CSwdlDeviceInfoKind &kind, long device, long module, long file, unsigned done, unsigned total, const CHBString &name, const CHBString &version)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request9 << kind << device << module << file << done << total << name << version;
        message.send(0);
    }
}

void CSPHSwdlDeviceInfoCOMProxy::request1(const CCOMStringList &names, const CCOMNumberList &numbers, const CCOMByteList &states)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request1 << names << numbers << states;
        message.send(0);
    }
}

void CSPHSwdlDeviceInfoCOMProxy::getInterfaceVersion()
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

void CSPHSwdlDeviceInfoCOMProxy::processNotify(CCOMInput &input)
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
    else
        hbAssertFailed(55, s_file);
}
