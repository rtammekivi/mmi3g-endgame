/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN25CASWDLCheckedSocketStreamC1EP14CCOMConnectioni=0x086be548 _ZN25CASWDLCheckedSocketStreamD1Ev=0x086be5a4 _ZN14CCOMStringListC1ERKS_=0x0806c508 _ZN14CCOMStringListD1Ev=0x0804d4b0 _ZN12CCOMByteListC1ERKS_=0x08085a24 _ZN12CCOMByteListD1Ev=0x0808588c _ZN9CHBStringD1Ev=0x08077774 _ZN12CCOMNameListC1Ev=0x0835cd10 _ZN12CCOMNameListD1Ev=0x0835cd58 _ZN12CCOMByteListC1Ev=0x08085636 */
#include "CSPHSwdlSelectionCOMProxy.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
CCOMStream &operator<<(CCOMStream &stream, const CSPHSwdlSelectionCOMProxy::EMessage &id) __asm__("FUN_086b6e76");
CCOMInput &readMessage(CCOMInput &stream, int &id) __asm__("FUN_086b6e58");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionMedium &value) __asm__("FUN_086b6eb2");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionSource &value) __asm__("FUN_086b6e94");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionMode &value) __asm__("FUN_086b6eee");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionState &value) __asm__("FUN_086b6f0c");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionResult &value) __asm__("FUN_086b6f2a");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlSelectionProgress &value) __asm__("FUN_086b6f48");
CCOMStream &operator<<(CCOMStream &stream, const CSwdlUpdateVersion &value) __asm__("FUN_086b3a0a");
CCOMInput &readMode(CCOMInput &stream, int &value) __asm__("FUN_086b6ed0");

extern const CHBTraceInfo s_traceProcessRequest __asm__("d_09ce50d4");
extern const CHBTraceInfo s_traceProcessNotify __asm__("d_09ce50e0");
extern const char s_file[] __asm__("s_095c5dc4");
extern const char s_processNotify[] __asm__("s_095c5de4");
extern const char s_processRequest[] __asm__("s_095c5e1c");
extern const char s_unknownRequest[] __asm__("s_095c5e50");

void CSPHSwdlSelectionCOMProxy::request2(const CSwdlSelectionMedium &medium, const CHBString &path)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request2 << medium << path;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request3(unsigned char value)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request3 << value;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request7(const CSwdlSelectionMode &mode)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request7 << mode;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request10(const CHBString &name, const CSwdlSelectionState &state)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request10 << name << state;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request11(unsigned id, const CHBString &text)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request11 << id << text;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request14(int id, const CSwdlSelectionResult &result)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request14 << id << result;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request13(const CHBString &name, const CSwdlSelectionState &state)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request13 << name << state;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request8(int id, unsigned count, const CHBString &text, int code)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request8 << id << count << text << code;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request18(const CSwdlSelectionProgress &progress, long long done, long long total, long long remaining)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request18 << progress << done << total << remaining;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request4(const CCOMStringList &names, const CCOMStringList &versions)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request4 << names << versions;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request1(const CSwdlSelectionSource &source, const CHBString &path, const CCOMStringList &names)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request1 << source << path << names;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::request12(const CCOMByteList &states, unsigned count)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        stream << Request12 << states << count;
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::update0(const CSwdlelectionUpdate &update, const CSwdlUpdateVersion &version)
{
    CCOMConnection *connection = this->connection();
    if (connection) {
        CASWDLCheckedSocketStream message(connection, CASWDLCheckedSocketStream::Request);
        CCOMStream &stream = message;
        stream << m_name;
        update.write(stream << Update0 << version);
        message.send(0);
    }
}

void CSPHSwdlSelectionCOMProxy::processNotify(CCOMInput &input)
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
    else if (id == Update5)
        notify(id, valid);
    else if (id == Update3)
        notify(id, valid);
    else if (id == Update4)
        notify(id, valid);
    else if (id == Update6)
        notify(id, valid);
    else if (id == Update7)
        notify(id, valid);
    else if (id == Update8)
        notify(id, valid);
    else if (id == Update11)
        notify(id, valid);
    else if (id == Update9)
        notify(id, valid);
    else if (id == Update10)
        notify(id, valid);
    else if (id == Update12)
        notify(id, valid);
    else if (id == Request6)
        notify(id, valid);
    else if (id == Request5)
        notify(id, valid);
    else
        hbAssertFailed(83, s_file);
}

void CSPHSwdlSelectionCOMProxy::processRequest(CCOMInput &input)
{
    CHBTrace trace(&s_traceProcessRequest);
    int id = -1;
    readMessage(input, id);
    trace.info(s_processRequest, id);
    switch (id) {
    case 24: {
        unsigned char flag;
        input >> flag;
        reply24(flag != 0);
        break;
    }
    case 0: {
        unsigned char flag;
        input >> flag;
        reply0(flag != 0);
        break;
    }
    case 1:
        reply1();
        break;
    case 6: {
        CHBString text;
        input >> text;
        reply6(text);
        break;
    }
    case 10: {
        CHBString text;
        input >> text;
        reply10(text);
        break;
    }
    case 2: {
        int mode;
        readMode(input, mode);
        reply2(mode);
        break;
    }
    case 3: {
        long number;
        input >> number;
        reply3(number);
        break;
    }
    case 4:
        reply4();
        break;
    case 17: {
        unsigned char flag;
        input >> flag;
        reply17(flag != 0);
        break;
    }
    case 5: {
        unsigned char value;
        input >> value;
        reply5(value);
        break;
    }
    case 7:
        reply7();
        break;
    case 15:
        reply15();
        break;
    case 8:
        reply8();
        break;
    case 22:
        reply22();
        break;
    case 9:
        reply9();
        break;
    case 20:
        reply20();
        break;
    case 11: {
        CHBString text;
        input >> text;
        reply11(text);
        break;
    }
    case 12: {
        CHBString text;
        input >> text;
        reply12(text);
        break;
    }
    case 13: {
        CHBString text;
        input >> text;
        reply13(text);
        break;
    }
    case 14: {
        CHBString text;
        input >> text;
        reply14(text);
        break;
    }
    case 19: {
        CHBString text;
        input >> text;
        reply19(text);
        break;
    }
    case 18:
        reply18();
        break;
    case 21: {
        CHBString name;
        input >> name;
        CHBString text;
        input >> text;
        CCOMNameList names;
        names.read(input);
        reply21(name, text, names);
        break;
    }
    case 23: {
        CHBString text;
        input >> text;
        CCOMByteList states;
        states.read(input);
        int count;
        input >> count;
        long number;
        input >> number;
        reply23(text, states, count, number);
        break;
    }
    case 25:
        reply25();
        break;
    case 27: {
        int count;
        input >> count;
        reply27(count);
        break;
    }
    case 26: {
        CHBString name;
        input >> name;
        CHBString text;
        input >> text;
        CCOMNameList names;
        names.read(input);
        reply26(name, text, names);
        break;
    }
    case 16:
        reply16();
        break;
    case 28:
        reply28();
        break;
    case 29:
        reply29();
        break;
    case 30:
        reply30();
        break;
    case 31: {
        int mode;
        readMode(input, mode);
        reply31(mode);
        break;
    }
    default:
        trace.error(s_unknownRequest, id);
    }
}
