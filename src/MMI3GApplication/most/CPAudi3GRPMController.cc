/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CHBMemoryStreamC1Ev=0x0807dd08 _ZN15CHBMemoryStreamD1Ev=0x0807d524 _ZN15CConnectionListC1Ev=0x08744434 _ZN15CConnectionListD1Ev=0x0805f374 _ZN12CChannelListD1Ev=0x0808588c */
#include "CHBTrace.h"

extern const CHBTraceInfo controllerInfo __asm__("d_09cf6c8c");
extern const char updateText[] __asm__("d_095df434");

class CHBOutputStream {
public:
    CHBOutputStream &operator<<(const unsigned char &value) __asm__("FUN_0805e97e");

private:
    int m_0[5];
};

class CHBInputStream {
public:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream();
    ~CHBMemoryStream();
};

class CChannelList {
public:
    CChannelList(const CChannelList &other);
    ~CChannelList();
    int count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");

private:
    int m_count;
    int m_4[3];
};

class CConnection {
public:
    virtual ~CConnection();
    unsigned source() const __asm__("FUN_09036f34");
    unsigned sink() const __asm__("FUN_09036f44");
    unsigned state() const __asm__("FUN_09036f54");
    CChannelList channels() const __asm__("FUN_09036fd0");
};

class CConnectionList {
public:
    CConnectionList();
    ~CConnectionList();
    int count() const { return m_count; }
    CConnection *&at(int index) __asm__("FUN_0805f3e4");

private:
    int m_count;
    int m_4[3];
};

class CConnectionSource {
public:
    virtual ~CConnectionSource();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual int connections(int kind, CConnectionList &list);
};

class CPAudi3GRPMController {
public:
    void updateSyncConnectionTable() __asm__("FUN_08744454");

private:
    int m_0[7];
    CConnectionSource *m_28;
};

void CPAudi3GRPMController::updateSyncConnectionTable()
{
    CHBTrace trace(&controllerInfo);
    trace.info(updateText);
    CConnectionList list;
    if (m_28->connections(1, list)) {
        CHBMemoryStream stream;
        int i;
        for (i = 0; i < list.count(); i++) {
            CConnection *connection = list.at(i);
            stream << (unsigned char)(connection->source() >> 24);
            stream << (unsigned char)(connection->source() >> 16);
            stream << (unsigned char)connection->source();
            stream << (unsigned char)(connection->sink() >> 24);
            stream << (unsigned char)(connection->sink() >> 16);
            stream << (unsigned char)connection->sink();
            stream << (unsigned char)connection->state();
            stream << (unsigned char)connection->channels().count();
            for (int j = 0; j < connection->channels().count(); j++)
                stream << connection->channels().at(j);
        }
        for (i = 0; i < list.count(); i++)
            delete list.at(i);
    }
}
