/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c */
#include "CHBTrace.h"

extern const CHBTraceInfo syncInfo __asm__("d_09cf6d04");
extern const char allocText[] __asm__("d_095e02c8");
extern const char allocatedText[] __asm__("d_095e02e4");
extern const char sourceFile[] __asm__("d_095e0124");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CChannelList {
public:
    CChannelList();
    ~CChannelList();
    int count() const { return m_count; }
    void append(const unsigned char &channel) __asm__("FUN_08066ae0");

private:
    int m_count;
    int m_4[3];
};

class CSyncEndpoint {
public:
    virtual ~CSyncEndpoint();
    virtual int device();
    int width() const __asm__("FUN_09036ca4");
    void setChannels(const CChannelList &channels) __asm__("FUN_09036af0");
};

class CSyncConnection {
public:
    CSyncEndpoint *source() __asm__("FUN_0904572c");
    CSyncEndpoint *sink() __asm__("FUN_090455d0");
};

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
    virtual void allocated(CSyncConnection *connection, int error);
    void alloc(CSyncConnection *connection) __asm__("FUN_0874b108");

private:
    int m_4[15];
    unsigned short m_device;
};

void CPSyncChannelSRM::alloc(CSyncConnection *connection)
{
    CHBTrace trace(&syncInfo);
    trace.info(allocText);
    if (connection) {
        if (m_device != connection->source()->device())
            hbAssertFailed(69, sourceFile);
        CSyncEndpoint *source = connection->source();
        if (m_device != connection->sink()->device())
            hbAssertFailed(72, sourceFile);
        CSyncEndpoint *sink = connection->sink();
        CChannelList channels;
        int channel = 0;
        while (channels.count() < source->width()) {
            channels.append(channel);
            trace.info(allocatedText, channel++);
        }
        sink->setChannels(channels);
        allocated(connection, 0);
    }
}
