/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN14CCOMStringListC1ERKS_=0x0806c508 _ZN14CCOMStringListD1Ev=0x0804d4b0 _ZN12CCOMByteListC1ERKS_=0x08085a24 _ZN12CCOMByteListD1Ev=0x0808588c _ZN15CCOMVersionListC1ERKS_=0x080bbb08 _ZN15CCOMVersionListD1Ev=0x0804d504 */
#include "CSPSwdlDevCtrlCOMProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CCOMStream &operator<<(CCOMStream &stream, const CSPSwdlDevCtrlCOMProxy::EMessage &id) __asm__("FUN_086b3a46");
CCOMStream &operator<<(CCOMStream &stream, const CSPSwdlDevCtrlCOMProxy::EReply &id) __asm__("FUN_086b3a46");
CCOMStream &operator<<(CCOMStream &stream, const ESwdlDevCtrlResult &result) __asm__("FUN_0852d0ea");
CCOMInput &readMessage(CCOMInput &stream, int &id) __asm__("FUN_086b3a28");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlDevCtrlKind &value) __asm__("FUN_086b3adc");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlDevCtrlState &value) __asm__("FUN_086b3afa");
CCOMInput &readKind(CCOMInput &stream, int &value) __asm__("FUN_086b3a64");
CCOMInput &readState(CCOMInput &stream, int &value) __asm__("FUN_086b3abe");

extern const CHBTraceInfo s_traceProcessRequest __asm__("d_09ce508c");
extern const CHBTraceInfo s_traceProcessNotify __asm__("d_09ce5098");
extern const char s_file[] __asm__("s_095c58f8");
extern const char s_processNotify[] __asm__("s_095c5914");
extern const char s_processRequest[] __asm__("s_095c5948");
extern const char s_unknownRequest[] __asm__("s_095c5978");

void CSPSwdlDevCtrlCOMProxy::sendReply5(ESwdlDevCtrlResult result)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Reply);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Reply5 << result;
        message.send(0);
    }
}

void CSPSwdlDevCtrlCOMProxy::request2(unsigned device, unsigned char type, unsigned char state)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request2 << device << type << state;
        message.send(0);
    }
}

void CSPSwdlDevCtrlCOMProxy::request1(const CCOMStringList &names, const CCOMByteList &types, unsigned char state)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request1 << names << types << state;
        message.send(0);
    }
}

void CSPSwdlDevCtrlCOMProxy::request11(const CSwdlDevCtrlKind &kind, const CSwdlDevCtrlState &state, const CCOMStringList &names, const CCOMVersionList &versions, const CCOMVersionList &sizes)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request11 << kind << state << names << versions << sizes;
        message.send(0);
    }
}

void CSPSwdlDevCtrlCOMProxy::processNotify(CCOMInput &input)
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
    else if (id == Update3)
        notify(id, valid);
    else if (id == Update4)
        notify(id, valid);
    else if (id == Update2)
        notify(id, valid);
    else if (id == Update1)
        notify(id, valid);
    else if (id == Update5)
        notify(id, valid);
    else if (id == Update7)
        notify(id, valid);
    else if (id == Update6)
        notify(id, valid);
    else if (id == Update8)
        notify(id, valid);
    else if (id == Update9)
        notify(id, valid);
    else if (id == Update10)
        notify(id, valid);
    else
        hbAssertFailed(75, s_file);
}

void CSPSwdlDevCtrlCOMProxy::processRequest(CCOMInput &input)
{
    CHBTrace trace(&s_traceProcessRequest);
    int id = -1;
    readMessage(input, id);
    trace.info(s_processRequest, id);
    switch (id) {
    case 5: {
        int kind;
        readKind(input, kind);
        unsigned char flag;
        input >> flag;
        reply5(kind, flag != 0);
        break;
    }
    case 6: {
        unsigned char flag;
        input >> flag;
        reply6(flag != 0);
        break;
    }
    case 7: {
        unsigned char flag;
        input >> flag;
        reply7(flag != 0);
        break;
    }
    case 4:
        reply4();
        break;
    case 0: {
        unsigned char value;
        input >> value;
        reply0(value);
        break;
    }
    case 1: {
        unsigned char first;
        input >> first;
        unsigned char second;
        input >> second;
        reply1(first, second);
        break;
    }
    case 2: {
        unsigned char first;
        input >> first;
        unsigned char second;
        input >> second;
        reply2(first, second);
        break;
    }
    case 3: {
        unsigned char first;
        input >> first;
        unsigned char second;
        input >> second;
        reply3(first, second);
        break;
    }
    case 8: {
        unsigned short value;
        input >> value;
        reply8(value);
        break;
    }
    case 9:
        reply9();
        break;
    case 10:
        reply10();
        break;
    case 11:
        reply11();
        break;
    case 15:
        reply15();
        break;
    case 12: {
        unsigned char flag;
        input >> flag;
        reply12(flag != 0);
        break;
    }
    case 13: {
        unsigned char flag;
        input >> flag;
        reply13(flag != 0);
        break;
    }
    case 14:
        reply14();
        break;
    case 16:
        reply16();
        break;
    case 17:
        reply17();
        break;
    case 18: {
        int state;
        readState(input, state);
        reply18(state);
        break;
    }
    case 19: {
        int state;
        readState(input, state);
        reply19(state);
        break;
    }
    case 20: {
        unsigned char flag;
        input >> flag;
        reply20(flag != 0);
        break;
    }
    case 21: {
        unsigned char flag;
        input >> flag;
        reply21(flag != 0);
        break;
    }
    default:
        trace.error(s_unknownRequest, id);
    }
}
