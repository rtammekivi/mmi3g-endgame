/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN26CPAudi3GAllocateLogDevCtrlC1Eiii=0x0874b8a8 */

#include "CHBTrace.h"

extern const CHBTraceInfo prioInfo __asm__("d_09cf6c78");
extern const CHBTraceInfo factoryInfo __asm__("d_09cf6ca0");
extern const CHBTraceInfo channelInfo __asm__("d_09cf6d04");
extern const char prioChannels[] __asm__("d_095df0c8");
extern const char prioNoChannel[] __asm__("d_095df118");
extern const char notifyEntered[] __asm__("d_095df16c");
extern const char notifyInvalid[] __asm__("d_095df1bc");
extern const char notifyUnknown[] __asm__("d_095df208");
extern const char factoryFile[] __asm__("d_095df4c8");
extern const char channelNumber[] __asm__("d_095e013c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int channelCount(int handle) __asm__("FUN_09043b86");

class CSyncChannelSRM {
public:
    virtual void v0();
    virtual void v1();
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
    virtual void setAvailable(int handle, int mask);
    void setNumberOfChannels(int count) __asm__("FUN_0874aee4");

private:
    int m_4[14];
    int m_60;
};

void CSyncChannelSRM::setNumberOfChannels(int count)
{
    CHBTrace trace(&channelInfo);
    trace.info(channelNumber, channelCount(m_60), count);
    if (count)
        setAvailable(m_60, -1);
    else
        setAvailable(m_60, 0);
}

int isValidResource(int resource) __asm__("FUN_08082e38");

class CPResourcePrioManagerDevImpl {
public:
    int isReady() __asm__("FUN_08743820");
    void setChannels(int channels) __asm__("FUN_08743af4");

private:
    int source() __asm__("FUN_087437fc");
    int sink() __asm__("FUN_0874380c");

    char m_0[720];
    CSyncChannelSRM *m_720;
};

int CPResourcePrioManagerDevImpl::isReady()
{
    int ready = 0;
    if (isValidResource(source()) && isValidResource(sink()))
        ready = 1;
    return ready;
}

void CPResourcePrioManagerDevImpl::setChannels(int channels)
{
    CHBTrace trace(&prioInfo);
    trace.info(prioChannels, channels);
    if (m_720)
        m_720->setNumberOfChannels(40);
    else
        trace.error(prioNoChannel);
}

struct CMostNotification {
    char m_0[28];
    unsigned m_28;
};

struct CMostControl {
    struct State {
        char m_0[36];
        unsigned char m_36;
        char m_37[7];
        int m_44;
    };
    char m_0[64];
    State m_64;
};

class CMostControlNotificationClient {
public:
    void onNotification(const CMostNotification &notification) __asm__("FUN_08743b68");

private:
    char m_0[16];
    CPResourcePrioManagerDevImpl *m_16;
    CMostControl *m_20;
};

void CMostControlNotificationClient::onNotification(const CMostNotification &notification)
{
    CHBTrace trace(&prioInfo);
    trace.info(notifyEntered, notification.m_28);
    if (m_20 && notification.m_28 == 0xc0000000) {
        CMostControl::State &state = m_20->m_64;
        int kind = state.m_44;
        unsigned char channels = state.m_36;
        if (kind == 2)
            m_16->setChannels(channels);
        else
            trace.error(notifyInvalid);
    } else {
        trace.error(notifyUnknown);
    }
}

class CPAudi3GAllocateLogDevCtrl;

class CPAudi3GGeneralLogDevFactory {
public:
    CPAudi3GAllocateLogDevCtrl *createNewGeneralLogDevCtrl(int id) __asm__("FUN_08744754");

private:
    int m_0;
    int m_4;
    int m_8;
};

class CPAudi3GAllocateLogDevCtrl {
public:
    CPAudi3GAllocateLogDevCtrl(int id, int manager, int client);
    void *operator new(unsigned size) __asm__("FUN_0807e738");

private:
    int m_0[48];
};

static inline void assertAllocated(const void *object)
{
    if (!object)
        hbAssertFailed(51, factoryFile);
}

CPAudi3GAllocateLogDevCtrl *CPAudi3GGeneralLogDevFactory::createNewGeneralLogDevCtrl(int id)
{
    CHBTrace trace(&factoryInfo);
    CPAudi3GAllocateLogDevCtrl *ctrl = new CPAudi3GAllocateLogDevCtrl(id, m_4, m_8);
    assertAllocated(ctrl);
    return ctrl;
}
