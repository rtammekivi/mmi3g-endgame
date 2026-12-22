/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CChannelListC1Ev=0x08085636 _ZN12CChannelListD1Ev=0x0808588c _ZN15CHBMemoryStreamC1ERKS_=0x0807d454 _ZN15CHBMemoryStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo diagnosticsInfo __asm__("d_09cf6cdc");
extern const char sourceFile[] __asm__("d_095dfa00");
extern const char msgReceived[] __asm__("d_095dfd68");
extern const char msgError[] __asm__("d_095dfdd4");
extern const char msgNotAllocated[] __asm__("d_095dfe1c");
extern const char msgAllocated[] __asm__("d_095dfe74");
extern const char msgNoTable[] __asm__("d_095dfec0");
extern const char msgNoUnlock[] __asm__("d_095dff08");
extern const char msgNothing[] __asm__("d_095dff50");
extern const char msgAvailable[] __asm__("d_095dff84");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CDiagnosticsSlave {
public:
    CDiagnosticsSlave();
    virtual ~CDiagnosticsSlave();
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
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
};

class CLogListener {
public:
    CLogListener();
    virtual ~CLogListener();
    virtual void onLogState(int state);

private:
    int m_4[3];
};

class CTimerListener {
public:
    CTimerListener();
    virtual ~CTimerListener();

private:
    int m_4[3];
};

class CTimer {
public:
    void start(int interval, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    CTimer(CTimerListener *listener);

private:
    int m_0[4];
};

class CChannelList {
public:
    CChannelList();
    ~CChannelList();
    int count() const { return m_count; }
    const unsigned char &operator[](int index) const __asm__("FUN_08085ef4");
    int find(const unsigned char &channel) const __asm__("FUN_08346f6c");
    void append(const unsigned char &channel) __asm__("FUN_08066ae0");
    void resize(int count, const unsigned char &value) __asm__("FUN_08066840");

private:
    int m_count;
    int m_4[3];
};

struct CReportData {
    unsigned short m_0;
    unsigned char m_2;
    unsigned char m_3;
    unsigned char m_4;
    CChannelList m_8;
};

class CHBOutputStream {
private:
    int m_0;
};

class CHBInputStream {
private:
    int m_0;
};

class CHBMemoryStream : public CHBInputStream, public CHBOutputStream {
public:
    CHBMemoryStream(const CHBMemoryStream &other);
    ~CHBMemoryStream();
    unsigned size() const { return m_16; }
    const unsigned char *data() const __asm__("FUN_0807d964");

private:
    int m_8[2];
    int m_16;
    int m_20;
};

CHBOutputStream &operator<<(CHBOutputStream &stream, const unsigned char &value) __asm__("FUN_0805e97e");

class CGSyncSourceSRM {
public:
    CChannelList allocatedChannels(int count) __asm__("FUN_0903469c");
    void channelOwner(unsigned char channel, char &block, char &instance, unsigned char &function) __asm__("FUN_09034068");
    int isLocked() __asm__("FUN_090427e4");
    void unlock() __asm__("FUN_09042e88");
};

class CDiagnosticsLog;

class CSyncRoutingProxy {
public:
    unsigned char availableChannels(int &status) const { status = m_104; return m_100; }
    CHBMemoryStream allocationTable(int &status) const { status = m_128; return m_208; }

private:
    int m_0[25];
    unsigned char m_100;
    int m_104;
    int m_108[5];
    int m_128;
    int m_132[19];
    CHBMemoryStream m_208;
};

struct CHBSyncRoutingNotificationEvent {
    int m_0[7];
    unsigned m_28;
};

class CPAudi3GDiagnostics : public CDiagnosticsSlave, public CLogListener, public CTimerListener {
public:
    CPAudi3GDiagnostics(CDiagnosticsLog *log);
    virtual ~CPAudi3GDiagnostics();
    virtual void onLogState(int state);
    void processEvent(const CHBSyncRoutingNotificationEvent &event) __asm__("FUN_08749f84");

private:
    int countChannel(const CChannelList &list, unsigned char channel) __asm__("FUN_08749e98");
    void retrigger(CHBTrace &trace)
    {
        if (m_152 && m_152->isLocked())
            m_152->unlock();
        else
            trace.error(msgNoUnlock);
    }

    int m_36;
    char *m_40;
    int m_44;
    CSyncRoutingProxy *m_48;
    CReportData m_52;
    CTimer m_76;
    int m_state;
    unsigned m_96;
    int m_100;
    int m_104;
    int m_108;
    CHBMemoryStream m_112;
    CTimer m_136;
    CGSyncSourceSRM *m_152;
};

void CPAudi3GDiagnostics::processEvent(const CHBSyncRoutingNotificationEvent &event)
{
    CHBTrace trace(&diagnosticsInfo);
    trace.info(msgReceived, event.m_28, m_state);
    if (!m_48) {
        hbAssertFailed(484, sourceFile);
    } else if (event.m_28 == 0x80000002) {
        if (m_state == 1) {
            int status;
            CHBMemoryStream table = m_48->allocationTable(status);
            if (status == 2) {
                if (table.size() > 58)
                    hbAssertFailed(495, sourceFile);
                int i;
                CChannelList channels;
                for (i = 0; i < (int)table.size(); i++)
                    channels.append(table.data()[i] & 127);
                if (m_52.m_8.count() > 0) {
                    int valid = 1;
                    for (i = 0; i < m_52.m_8.count(); i++) {
                        if (m_52.m_8[i] < table.size() && (table.data()[m_52.m_8[i]] & 127) == 112) {
                            unsigned char channel = m_52.m_8[i];
                            int size = table.size();
                            unsigned char owner = table.data()[m_52.m_8[i]];
                            trace.info(msgError, m_52.m_2, channel, size, owner);
                            valid = 0;
                        }
                    }
                    if (!valid) {
                        m_112 << (unsigned char)1;
                        m_112 << (unsigned char)(m_96 >> 16);
                        m_112 << (unsigned char)(m_96 >> 8);
                        m_112 << (unsigned char)m_96;
                        m_112 << (unsigned char)(m_52.m_0 >> 8);
                        m_112 << (unsigned char)m_52.m_0;
                        m_112 << (unsigned char)m_52.m_2;
                        m_112 << (unsigned char)m_52.m_3;
                        m_112 << (unsigned char)m_52.m_4;
                        m_136.start(500, 1);
                    }
                    m_52.m_0 = 0;
                    m_52.m_2 = 0;
                    m_52.m_3 = 0;
                    m_52.m_4 = 0;
                    m_52.m_8.resize(0, 0);
                    if (m_52.m_8.count() != 0)
                        hbAssertFailed(560, sourceFile);
                } else if (m_152) {
                    int errors = 0;
                    CChannelList allocated = m_152->allocatedChannels(channels.count());
                    CChannelList reported;
                    for (i = 0; i < channels.count(); i++) {
                        if (channels[i] != 112 && reported.find(channels[i]) == -1 && allocated[i] == 112) {
                            trace.warning(msgNotAllocated, i, channels[i]);
                            errors++;
                            if (!m_100) {
                                m_112 << (unsigned char)3;
                                m_112 << (unsigned char)(m_96 >> 16);
                                m_112 << (unsigned char)(m_96 >> 8);
                                m_112 << (unsigned char)m_96;
                                m_112 << (unsigned char)0xdc;
                                m_112 << (unsigned char)0xdc;
                                m_112 << (unsigned char)0xdc;
                                m_112 << (unsigned char)countChannel(channels, channels[i]);
                                m_112 << (unsigned char)channels[i];
                            }
                            reported.append(channels[i]);
                        }
                    }
                    for (i = 0; i < allocated.count(); i++) {
                        if (allocated[i] != 112 && reported.find(allocated[i]) == -1 && channels[i] == 112) {
                            trace.warning(msgAllocated, i);
                            errors++;
                            if (!m_100) {
                                m_112 << (unsigned char)3;
                                m_112 << (unsigned char)(m_96 >> 16);
                                m_112 << (unsigned char)(m_96 >> 8);
                                m_112 << (unsigned char)m_96;
                                char block = 0xdc;
                                char instance = 0xdc;
                                unsigned char function = 0xdc;
                                unsigned char channel = allocated[i];
                                m_152->channelOwner(channel, block, instance, function);
                                m_112 << (unsigned char)block;
                                m_112 << (unsigned char)instance;
                                m_112 << function;
                                m_112 << (unsigned char)countChannel(allocated, allocated[i]);
                                m_112 << (unsigned char)allocated[i];
                            }
                            reported.append(allocated[i]);
                        }
                    }
                    if (errors) {
                        if (!m_100) {
                            m_136.start(500, 1);
                            m_100 = 1;
                        }
                    } else {
                        m_100 = errors;
                    }
                }
            } else {
                trace.error(msgNoTable);
            }
            m_state = 0;
            retrigger(trace);
        } else {
            trace.error(msgNothing);
        }
    } else if (event.m_28 == 0xc0000000) {
        int status;
        unsigned char available = m_48->availableChannels(status);
        if (status == 2) {
            trace.info(msgAvailable, available);
            if (available) {
                m_108 = 1;
            } else {
                m_108 = 0;
                m_136.stop();
                m_100 = 0;
                if (m_state == 1) {
                    m_state = 0;
                    retrigger(trace);
                }
            }
        }
    }
}
