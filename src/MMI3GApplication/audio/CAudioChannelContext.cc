/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioChannel __asm__("d_09cd95c0");
extern const CHBTraceInfo traceAudioChannelGlobal __asm__("d_09cd95cc");
extern const char fileAudioChannel[] __asm__("s_094e2e8c");
extern const char msgInitChannels[] __asm__("s_094e2f9c");
extern const char msgInitResetFailed[] __asm__("s_094e2fc0");
extern const char msgGetSource[] __asm__("s_094e3070");
extern const char msgGetSink[] __asm__("s_094e30b0");
extern const char msgChannelRange[] __asm__("s_094e30f0");
extern const char msgSetSource[] __asm__("s_094e3134");
extern const char msgSetSink[] __asm__("s_094e3174");
extern const char msgSourceUnchanged[] __asm__("s_094e31b4");
extern const char msgNotUnused[] __asm__("s_094e3200");
extern const char msgSourceInvalid[] __asm__("s_094e324c");
extern const char msgBusyName[] __asm__("s_094e32a8");
extern const char msgBusy[] __asm__("s_094e32e0");
extern const char msgBusyInvalid[] __asm__("s_094e3314");
extern const unsigned audioChannelCount __asm__("d_094990e4");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void rpmInit(void *rpm) __asm__("FUN_083893c4");

class ACState {
public:
    virtual ~ACState();
    virtual const char *name();
    int m_4;
    int m_volume;
    int m_used;
};

class ACSink {
public:
    virtual ~ACSink();
    virtual int handle(int event);
    ACState *m_state;
    char m_8[0xb4];
    int m_connection;
};

struct ACItem {
    void getSource(int &a, int &b, unsigned short &c) __asm__("FUN_083853dc");
    void getSink(int &a, int &b, unsigned short &c) __asm__("FUN_083853f8");
    void setSource(unsigned a, unsigned b, unsigned short c) __asm__("FUN_083854fc");
    void setSink(unsigned a, unsigned b, unsigned short c) __asm__("FUN_08385512");
    void setChannel(unsigned short ch) __asm__("FUN_08385528");
    int sourceChanged(unsigned a, unsigned b, unsigned short c) __asm__("FUN_0838553a");
    short m_0;
    char m_2, m_3, m_4, m_5, m_6, m_7, m_8, m_9;
    char m_10;
    char m_11[29];
};

class CAudioChannels {
public:
    void InitChannels() __asm__("FUN_08385184");
    int getChannel(unsigned short ch, int &p0, int &p1, unsigned short &source, int &p3, int &p4,
                   unsigned short &sink) __asm__("FUN_08385414");
    int setChannel(int conn, unsigned short ch, unsigned short p0, unsigned p1, unsigned short source, unsigned p3,
                   unsigned p4, unsigned short sink) __asm__("FUN_08385564");
    int isBusy(int ch) __asm__("FUN_083857a4");

private:
    void *m_vptr;
    void *m_rpm;
    void *m_ampLC;
    ACSink **m_sinks;
    ACItem *m_items;
    void *m_settings;
    void *m_arg;
    unsigned short m_28;
};

void CAudioChannels::InitChannels()
{
    CHBTrace t(&traceAudioChannel);
    t.info(msgInitChannels);
    if (!m_sinks)
        hbAssertFailed(655, fileAudioChannel);
    if (m_rpm)
        rpmInit(m_rpm);
    for (unsigned char i = 1; i < 12; i++) {
        m_sinks[i]->m_connection = -1;
        if (!m_sinks[i]->handle(24))
            t.error(msgInitResetFailed);
        m_items[i].m_10 = 0;
        m_items[i].m_0 = 0;
        m_items[i].m_2 = 0;
        m_items[i].m_3 = 0;
        m_items[i].m_4 = 0;
        m_items[i].m_5 = 0;
        m_items[i].m_6 = 0;
        m_items[i].m_7 = 0;
        m_items[i].m_8 = 0;
        m_items[i].m_9 = 0;
    }
    m_28 = 0;
}

int CAudioChannels::getChannel(unsigned short ch, int &p0, int &p1, unsigned short &source, int &p3, int &p4,
                               unsigned short &sink)
{
    int ret = 0;
    CHBTrace t(&traceAudioChannelGlobal);
    if (ch <= 12) {
        m_items[ch].getSource(p0, p1, source);
        t.info(msgGetSource, ch, p0, p1, source);
        m_items[ch].getSink(p3, p4, sink);
        ret = 1;
        t.info(msgGetSink, ch, p3, p4, sink);
    } else {
        t.error(msgChannelRange, ch);
    }
    return ret;
}

int CAudioChannels::setChannel(int conn, unsigned short ch, unsigned short p0, unsigned p1, unsigned short source,
                               unsigned p3, unsigned p4, unsigned short sink)
{
    int ret = 0;
    CHBTrace t(&traceAudioChannelGlobal);
    if (ch <= 12) {
        if (audioChannelCount > (unsigned)conn) {
            if (m_sinks[ch]->m_state->m_used == 0) {
                t.info(msgSetSource, ch, p0, p1, source);
                m_items[ch].setSource(p0, p1, source);
                t.info(msgSetSink, ch, p3, p4, sink);
                m_items[ch].setSink(p3, p4, sink);
                m_items[ch].setChannel(ch);
                ret = 1;
                m_sinks[ch]->m_connection = conn;
            } else if (!m_items[ch].sourceChanged(p0, p1, source)) {
                t.info(msgSourceUnchanged);
                ret = 1;
                m_sinks[ch]->m_connection = conn;
            } else {
                t.warning(msgNotUnused);
            }
        } else {
            t.error(msgSourceInvalid);
        }
    } else {
        t.error(msgChannelRange, ch);
    }
    return ret;
}

int CAudioChannels::isBusy(int ch)
{
    int ret = 0;
    CHBTrace t(&traceAudioChannelGlobal);
    if (ch == 0) {
        for (int i = 1; i <= 12; i++) {
            if (m_sinks[i]->m_state->m_volume == 0) {
                ret = 1;
                if (t.isEnabled(64))
                    t.debug(msgBusyName, i, m_sinks[i]->m_state->name());
            }
        }
    } else if (ch <= 12) {
        if (m_sinks[ch]->m_state->m_volume == 0) {
            ret = 1;
            t.info(msgBusy, ch);
        }
    } else {
        t.error(msgBusyInvalid, ch);
    }
    return ret;
}
