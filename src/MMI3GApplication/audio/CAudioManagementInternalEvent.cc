/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceWrapper __asm__("d_09cd9120");
extern const char msgTriggerMixer[] __asm__("s_09494804");
extern const char msgChannelEvent[] __asm__("s_09494840");
extern const char msgMixerReady[] __asm__("s_0949487c");
extern const char msgResourceRejected[] __asm__("s_094948b8");
extern const char msgAmplifierReady[] __asm__("s_094948f8");
extern const char msgNotAvailable[] __asm__("s_09494938");
extern const char msgAmplifierNotReady[] __asm__("s_09494964");
extern const char msgPersistenceReady[] __asm__("s_094949a8");
extern const char msgManagerNotAvailable[] __asm__("s_094949e8");
extern const char msgAmplifierName[] __asm__("s_09494a08");
extern const char msgUnknownEvent[] __asm__("s_09494a48");

enum {
    TRIGGER_MIXER = 1,
    CHANNEL_EVENT = 2,
    MIXER_READY = 4,
    RESOURCE_REJECTED = 8,
    AMPLIFIER_READY = 16,
    AMPLIFIER_NOT_READY = 17,
    PERSISTENCE_READY = 18,
    AMPLIFIER_NAME = 38
};

class AudioManager {
public:
    void reset(int available) __asm__("FUN_083805dc");
    void mixerReady() __asm__("FUN_083808bc");
    void resourceRejected(const int &resource) __asm__("FUN_083808d4");
    void triggerMixer() __asm__("FUN_083808fc");
    void channelEvent(const unsigned char &channel) __asm__("FUN_08380914");
};

class CAudioMngWrapper {
public:
    void restoreSettings() __asm__("FUN_08365484");
    void setAvailable(const int &available) __asm__("FUN_08365778");
    void setAmplifierName(unsigned char name) __asm__("FUN_083659a0");

    int m_0[6];
    AudioManager *m_manager;
    int m_28[7];
    int m_persistenceReady;
    int m_amplifierReady;
};

struct SAudioEvent {
    int m_type;
    unsigned char m_value;
    int m_resource;
};

class CAudioManagementEvent {
public:
    const SAudioEvent &data() const { return m_data; }
    const int &type() const { return m_data.m_type; }

    int m_0[5];
    SAudioEvent m_data;
};

class CAudioManagementInternalEvent {
public:
    void processEvent(const CAudioManagementEvent *const event) __asm__("FUN_08365a08");

private:
    int m_0[4];
    CAudioMngWrapper *m_wrapper;
};

void CAudioManagementInternalEvent::processEvent(const CAudioManagementEvent *const event)
{
    CHBTrace trace(&traceWrapper);
    const SAudioEvent &data = event->m_data;
    switch (data.m_type) {
    case TRIGGER_MIXER:
        trace.info(msgTriggerMixer);
        if (m_wrapper->m_manager)
            m_wrapper->m_manager->triggerMixer();
        break;
    case CHANNEL_EVENT:
        trace.info(msgChannelEvent);
        if (m_wrapper->m_manager) {
            unsigned char channel = data.m_value;
            m_wrapper->m_manager->channelEvent(channel);
        }
        break;
    case MIXER_READY:
        trace.info(msgMixerReady);
        if (m_wrapper->m_manager)
            m_wrapper->m_manager->mixerReady();
        break;
    case RESOURCE_REJECTED:
        trace.info(msgResourceRejected);
        if (m_wrapper->m_manager) {
            int resource = data.m_resource;
            m_wrapper->m_manager->resourceRejected(resource);
        }
        break;
    case AMPLIFIER_READY:
        trace.info(msgAmplifierReady);
        m_wrapper->m_amplifierReady = 1;
        m_wrapper->restoreSettings();
        if (m_wrapper->m_manager && m_wrapper->m_persistenceReady == 1) {
            m_wrapper->m_manager->reset(1);
            m_wrapper->setAvailable(1);
        } else {
            trace.info(msgNotAvailable);
        }
        break;
    case AMPLIFIER_NOT_READY:
        trace.info(msgAmplifierNotReady);
        m_wrapper->m_amplifierReady = 0;
        if (m_wrapper->m_manager)
            m_wrapper->m_manager->reset(0);
        m_wrapper->setAvailable(0);
        break;
    case PERSISTENCE_READY:
        trace.info(msgPersistenceReady);
        m_wrapper->m_persistenceReady = 1;
        if (m_wrapper->m_manager && m_wrapper->m_amplifierReady == 1) {
            m_wrapper->m_manager->reset(1);
            m_wrapper->setAvailable(1);
        } else {
            trace.info(msgManagerNotAvailable);
        }
        break;
    case AMPLIFIER_NAME:
        trace.info(msgAmplifierName);
        m_wrapper->setAmplifierName(data.m_value);
        break;
    default:
        trace.error(msgUnknownEvent);
        break;
    }
}
