/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListD1Ev=0x0808588c */
#include "CHBTrace.h"

extern const CHBTraceInfo syncInfo __asm__("d_09cf6d04");
extern const char deallocateText[] __asm__("d_095e0188");
extern const char notMatchText[] __asm__("d_095e01a8");
extern const char matchText[] __asm__("d_095e0208");
extern const char occupiedText[] __asm__("d_095e025c");
extern const char emptyText[] __asm__("d_095e0294");
extern const char sourceFile[] __asm__("d_095e0124");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CChannelList {
public:
    CChannelList(const CChannelList &other);
    ~CChannelList();
    int count() const { return m_count; }
    const unsigned char &at(int index) const __asm__("FUN_08085ef4");
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");

private:
    int m_count;
    int m_4[3];
};

class CSyncEndpoint {
public:
    virtual ~CSyncEndpoint();
    virtual int device();
    void setChannels(const CChannelList &channels) __asm__("FUN_09036af0");
};

class CSyncConnection {
public:
    int job() const __asm__("FUN_090455c0");
    CSyncEndpoint *sink() __asm__("FUN_090455d0");
};

CChannelList allocatedChannels(CSyncEndpoint *endpoint) __asm__("FUN_0874af58");

class CPSyncChannelSRM {
public:
    virtual ~CPSyncChannelSRM();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void deallocated(CSyncConnection *connection, int error);
    void deallocate(CSyncConnection *connection) __asm__("FUN_0874af7c");

private:
    int m_4[15];
    unsigned short m_device;
};

void CPSyncChannelSRM::deallocate(CSyncConnection *connection)
{
    CHBTrace trace(&syncInfo);
    trace.info(deallocateText);
    if (connection) {
        if (m_device != connection->sink()->device())
            hbAssertFailed(99, sourceFile);
        if (m_device != connection->sink()->device())
            trace.error(notMatchText, connection->job(), connection->sink()->device(), m_device);
        else
            trace.info(matchText, connection->job(), connection->sink()->device(), m_device);
        CSyncEndpoint *sink = connection->sink();
        CChannelList channels = allocatedChannels(sink);
        if (channels.count()) {
            channels.resize(0, 0);
            sink->setChannels(channels);
            trace.info(occupiedText, channels.count());
            deallocated(connection, 0);
        } else {
            trace.warning(emptyText);
            deallocated(connection, 0);
        }
    }
}
