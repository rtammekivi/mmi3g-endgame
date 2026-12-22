/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN22CAudioManagementClientC2Ev=0x08391a80 _ZN22CAudioManagementClientD2Ev=0x08391aa4 _ZN17CMicrophoneClientC2Ev=0x08fb6540 _ZN17CMicrophoneClientD2Ev=0x08fb6564 _ZN16CTelephonyClientC2Ev=0x084709d4 _ZN16CTelephonyClientD2Ev=0x084709f8 _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN15CTelAudioConfigC1Ev=0x0898d318 _ZN15CTelAudioConfigD1Ev=0x08f7faa0 _ZTV17CGTelAudioHandler=0x0993676c _ZN17CGTelAudioHandlerC1Ev=0x08f7fd94 _ZN17CGTelAudioHandlerD1Ev=0x08f7fbfc _ZN17CGTelAudioHandlerD0Ev=0x08f7fb04 _ZN17CGTelAudioHandlerD2Ev=0x08f7fcc8 */
#pragma interface "CGTelAudioHandler.cc"
#include "CHBTrace.h"
#include "CHBString.h"

struct CHBMessage {
    int m_0[6];
    unsigned m_result;
    unsigned m_id;

    const unsigned &id() const { return m_id; }
};

class CAudioManagementClient {
public:
    CAudioManagementClient();
    virtual ~CAudioManagementClient();
    virtual void onAudioManagementMessage(const CHBMessage &message) = 0;

private:
    int m_4[3];
};

class CMicrophoneClient {
public:
    CMicrophoneClient();
    virtual ~CMicrophoneClient();
    virtual void onMicrophoneMessage(const CHBMessage &message) = 0;

private:
    int m_4[3];
};

class CTelephonyClient {
public:
    CTelephonyClient();
    virtual ~CTelephonyClient();
    virtual void onTelephonyMessage(const CHBMessage &message) = 0;

private:
    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimeout() = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int interval, int count) __asm__("FUN_08094afc");
    int isRunning() const { return m_handle != 0; }

private:
    int m_0[3];
    int m_handle;
};

enum DataState {
    DataUnknown,
    DataInvalid,
    DataValid,
};

class CAudioManagementProxy {
public:
    static void release(const char *name) __asm__("FUN_083907e4");
    void fadeToConnection(const int &sink, const int &source) __asm__("FUN_08390b34");
    void registerSource(const int &id, unsigned char functionBlock, unsigned char instance, unsigned char number)
        __asm__("FUN_08390948");
    void registerSink(const int &id, unsigned char functionBlock, unsigned char instance, unsigned char number)
        __asm__("FUN_083909fc");

    int m_0[25];
    int m_connection;
    int m_104[33];
    int m_connectionState;
    int m_240[3];
    int m_sinkState;
    int m_sourceState;
    int m_errorState;
    int m_264[4];
    int m_sink;
    int m_284;
    int m_source;
    int m_292;
    unsigned m_error;

    int connectionState() const { return m_connectionState; }
    const int &connection() const { return m_connection; }
    int sinkState() const { return m_sinkState; }
    const int &sink() const { return m_sink; }
    int sourceState() const { return m_sourceState; }
    const int &source() const { return m_source; }
    int errorState() const { return m_errorState; }
    const unsigned &error() const { return m_error; }
};

class CMicrophoneProxy {
public:
    static void release(const char *name) __asm__("FUN_08fb5ec8");
    void setMode(const int &mode) __asm__("FUN_08fb5fd4");
    int connectionState() const { return m_connectionState; }
    const int &connection() const { return m_connection; }
    int modeState() const { return m_modeState; }
    const unsigned &mode() const { return m_mode; }
    static int isConnected(int state, int connection) { return (state == DataValid) & (connection == 3); }
    int isConnected() const { return isConnected(connectionState(), connection()); }

private:

    int m_0[25];
    int m_connection;
    int m_104[2];
    unsigned m_mode;
    int m_116[4];
    int m_connectionState;
    int m_136;
    int m_modeState;
};

class CInstanceList {
public:
    int count() const { return m_count; }
    const unsigned char &operator[](int index) const __asm__("FUN_08085ec0");

private:
    int m_count;
    int m_4[3];
};

class CCallInformationList {
public:
    int count() const { return m_count; }

private:
    int m_revision;
    int m_count;
};

class CTelephonyProxy {
public:
    void release() __asm__("FUN_0846f8e8");

    int m_0[25];
    CInstanceList m_instances;
    unsigned char m_instance;
    int m_120[8];
    int m_handsFree;
    int m_156;
    int m_callState;
    int m_164[11];
    CCallInformationList m_establishingCalls;
    int m_216[9];
    CCallInformationList m_diallingCalls;
    int m_260[82];
    int m_callStateState;
    int m_592[3];
    int m_handsFreeState;
    int m_608[2];
    int m_diallingState;
    int m_620[5];
    int m_instanceState;
    int m_644;
    int m_instancesState;
    int m_652[2];
    int m_establishingState;
    int m_664[13];
    int m_dialState;
    int m_720[19];
    int m_dialResult;

    int handsFreeState() const { return m_handsFreeState; }
    const int &handsFree() const { return m_handsFree; }
    int callStateState() const { return m_callStateState; }
    const int &callState() const { return m_callState; }
    int establishingState() const { return m_establishingState; }
    const CCallInformationList &establishingCalls() const { return m_establishingCalls; }
    int diallingState() const { return m_diallingState; }
    const CCallInformationList &diallingCalls() const { return m_diallingCalls; }
    int dialState() const { return m_dialState; }
    const int &dialResult() const { return m_dialResult; }
    int instancesState() const { return m_instancesState; }
    const CInstanceList &instances() const { return m_instances; }
    int instanceState() const { return m_instanceState; }
    const unsigned char &instance() const { return m_instance; }
};

struct CTelAudioEndpoint {
    int m_id;
    unsigned char m_number;
    unsigned char m_functionBlock;
    unsigned char m_instance;
};

class CTelAudioSourceList {
public:
    int count() const { return m_count; }
    const CTelAudioEndpoint &operator[](int index) const __asm__("FUN_0898cef0");

private:
    int m_count;
    int m_4[4];
};

class CTelAudioSinkList {
public:
    int count() const { return m_count; }
    const CTelAudioEndpoint &operator[](int index) const __asm__("FUN_0898cf28");

private:
    int m_count;
    int m_4[4];
};

struct CTelAudioChannel {
    int m_sink;
    int m_source;
};

struct CTelAudioConfig {
    CTelAudioConfig();
    ~CTelAudioConfig();

    CHBString m_audioManagementName;
    CHBString m_microphoneName;
    int m_retryInterval;
    CTelAudioChannel m_channels[7];
    CTelAudioSourceList m_sources;
    CTelAudioSinkList m_sinks;
};

enum ChannelState {
    ChannelClosed,
    ChannelOpen,
    ChannelReleased,
};

class CGTelAudioHandler : public CAudioManagementClient, public CMicrophoneClient, public CTelephonyClient,
                          public CHBTimerListener {
public:
    CGTelAudioHandler();
    virtual ~CGTelAudioHandler();
    virtual void onAudioManagementMessage(const CHBMessage &message) __asm__("FUN_08f7f0a4");
    virtual void vf3();
    virtual void vf4();
    virtual void updateAudio() __asm__("FUN_08f7ee34");
    virtual void updateMicrophone() __asm__("FUN_08f7f8c0");
    virtual void registerEndpoints() __asm__("FUN_08f80194");
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void onMicrophoneMessage(const CHBMessage &message) __asm__("FUN_08f7f5dc");
    virtual void onTelephonyMessage(const CHBMessage &message) __asm__("FUN_08f7fe84");
    virtual void onTimeout();
    virtual void waitShortly() __asm__("FUN_08f7fa44");
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void onAudioLost();
    virtual void resetCall();
    virtual void requestChannel(int index);
    virtual void releaseChannel(int index);
    virtual void onIdle();
    virtual void onHandsFreeCall();
    virtual void onHandsetCall();
    virtual void onDialling();
    virtual void startMicrophone() __asm__("FUN_08f7f6c4");
    virtual void stopMicrophone() __asm__("FUN_08f7f760");
    virtual void resetMicrophone() __asm__("FUN_08f7f7fc");
    virtual int isMicrophoneNeeded();
    virtual void onMicrophoneChannelOpen();
    virtual void onMicrophoneChannelClosed();

private:
    CTelAudioConfig m_config;
    CAudioManagementProxy *m_audioManagement;
    CMicrophoneProxy *m_microphone;
    CTelephonyProxy *m_telephony;
    int m_audioAvailable;
    int m_microphoneConnected;
    int m_deviceAvailable;
    int m_telephonyAvailable;
    int m_registered;
    int m_acceptedByUser;
    int m_208;
    unsigned m_callState;
    int m_handsFree;
    int m_channelStates[7];
    CHBTimer m_retryTimer;
    int m_microphoneMuted;
    int m_callHandled;
    int m_microphoneRunning;
    int m_establishing;
    int m_dialling;
};

extern const CHBTraceInfo traceTelAudio __asm__("d_09d76b4c");
extern CGTelAudioHandler *telAudioHandler __asm__("d_09a5c8c0");
extern const char telAudioSource[] __asm__("s_09936848");
extern const char callAlreadyHandled[] __asm__("s_09936860");
extern const char invalidHandsFree[] __asm__("s_0993689c");
extern const char unhandledCallState[] __asm__("s_099368b8");
extern const char emptyText[] __asm__("s_099368d4");
extern const char notText[] __asm__("s_099368d8");
extern const char availability[] __asm__("s_099368e0");
extern const char errorInternal[] __asm__("s_09936914");
extern const char errorNotPossible[] __asm__("s_09936940");
extern const char errorNoResource[] __asm__("s_09936978");
extern const char errorAmplifier[] __asm__("s_099369b4");
extern const char startRetry[] __asm__("s_099369e4");
extern const char errorNotRegistered[] __asm__("s_09936a18");
extern const char errorUnknown[] __asm__("s_09936a50");
extern const char invalidError[] __asm__("s_09936a80");
extern const char invalidAudible[] __asm__("s_09936a9c");
extern const char unhandledAudioEvent[] __asm__("s_09936ae4");
extern const char unhandledMicEvent[] __asm__("s_09936b08");
extern const char micNotConnected[] __asm__("s_09936b28");
extern const char invalidMicMode[] __asm__("s_09936b44");
extern const char deviceNotAvailable[] __asm__("s_09936bcc");
extern const char invalidInstance[] __asm__("s_09936c00");
extern const char invalidInstances[] __asm__("s_09936c18");
extern const char invalidHandsFreeStatus[] __asm__("s_09936c34");
extern const char callStateSame[] __asm__("s_09936c4c");
extern const char invalidCallState[] __asm__("s_09936c68");
extern const char invalidEstablishing[] __asm__("s_09936c7c");
extern const char invalidDialling[] __asm__("s_09936c98");
extern const char invalidDialResult[] __asm__("s_09936cb0");
extern const char unhandledTelEvent[] __asm__("s_09936ccc");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
CHBString multiPartyCallStateText(unsigned state) __asm__("FUN_08f7dab4");

CGTelAudioHandler::CGTelAudioHandler()
    : m_audioManagement(0), m_microphone(0), m_telephony(0), m_audioAvailable(0), m_microphoneConnected(0),
      m_deviceAvailable(0), m_telephonyAvailable(0), m_registered(0), m_acceptedByUser(0), m_208(0), m_callState(0),
      m_handsFree(0), m_retryTimer(this), m_microphoneMuted(0), m_callHandled(0), m_microphoneRunning(0),
      m_establishing(0), m_dialling(0)
{
    telAudioHandler = this;
    for (unsigned char i = 0; i < 7; i++)
        m_channelStates[i] = ChannelClosed;
}

CGTelAudioHandler::~CGTelAudioHandler()
{
    if (m_telephony) {
        m_telephony->release();
        m_telephony = 0;
    }
    CAudioManagementProxy::release(m_config.m_audioManagementName.c_str());
    CMicrophoneProxy::release(m_config.m_microphoneName.c_str());
}

void CGTelAudioHandler::updateAudio()
{
    CHBTrace trace(&traceTelAudio);
    if (m_audioAvailable && m_telephonyAvailable) {
        switch (m_callState) {
        case 0:
            if (m_establishing || m_dialling)
                onDialling();
            else
                onIdle();
            break;
        case 1:
            if (m_callHandled)
                trace.warning(callAlreadyHandled);
            else if (m_acceptedByUser)
                requestChannel(1);
            else
                requestChannel(2);
            break;
        case 3:
        case 9:
        case 23:
            onDialling();
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 24:
        case 25:
        case 26:
            if (m_handsFree == 0)
                onHandsFreeCall();
            else if (m_handsFree == 1)
                onHandsetCall();
            else
                hbFatal(466, telAudioSource, invalidHandsFree);
            break;
        case 4:
            break;
        default:
            trace.error(unhandledCallState, multiPartyCallStateText(m_callState).c_str());
            break;
        }
    } else {
        trace.warning(availability, m_audioAvailable ? emptyText : notText, m_telephonyAvailable ? emptyText : notText);
        onIdle();
    }
}

void CGTelAudioHandler::onAudioManagementMessage(const CHBMessage &message)
{
    CHBTrace trace(&traceTelAudio);
    if (!m_audioManagement) {
        hbAssertFailed(522, telAudioSource);
    } else {
        switch (message.id()) {
        case 0xc0000005: {
            int state = m_audioManagement->connectionState();
            int connection = m_audioManagement->connection();
            if (state != DataValid)
                connection = 0;
            if (connection == 0)
                m_registered = 0;
            m_audioAvailable = connection;
            registerEndpoints();
            if (m_audioAvailable)
                updateAudio();
            else
                onAudioLost();
            break;
        }
        case 0x80000000: {
            int sinkState = m_audioManagement->sinkState();
            int sink = m_audioManagement->sink();
            int sourceState = m_audioManagement->sourceState();
            int source = m_audioManagement->source();
            if (sinkState == DataValid)
                if (sourceState == DataValid) {
                    if (m_config.m_channels[0].m_sink == sink && m_config.m_channels[0].m_source == source) {
                        m_channelStates[0] = ChannelOpen;
                        m_audioManagement->fadeToConnection(sink, source);
                    } else if (m_config.m_channels[1].m_sink == sink && m_config.m_channels[1].m_source == source) {
                        m_channelStates[1] = ChannelOpen;
                        m_audioManagement->fadeToConnection(sink, source);
                    } else if (m_config.m_channels[2].m_sink == sink && m_config.m_channels[2].m_source == source) {
                        m_channelStates[2] = ChannelOpen;
                        m_audioManagement->fadeToConnection(sink, source);
                        onMicrophoneChannelOpen();
                    } else if (m_config.m_channels[3].m_sink == sink && m_config.m_channels[3].m_source == source) {
                        m_channelStates[3] = ChannelOpen;
                        m_audioManagement->fadeToConnection(sink, source);
                    } else if (m_config.m_channels[4].m_sink == sink && m_config.m_channels[4].m_source == source) {
                        m_channelStates[4] = ChannelOpen;
                    } else if (m_config.m_channels[5].m_sink == sink && m_config.m_channels[5].m_source == source) {
                        m_channelStates[5] = ChannelOpen;
                    } else if (m_config.m_channels[6].m_sink == sink && m_config.m_channels[6].m_source == source) {
                        m_channelStates[6] = ChannelOpen;
                    }
                    updateMicrophone();
                }
            break;
        }
        case 0x80000002: {
            int sinkState = m_audioManagement->sinkState();
            int sink = m_audioManagement->sink();
            int sourceState = m_audioManagement->sourceState();
            int source = m_audioManagement->source();
            if (sinkState == DataValid)
                if (sourceState == DataValid) {
                    if (m_config.m_channels[0].m_sink == sink && m_config.m_channels[0].m_source == source) {
                        m_channelStates[0] = ChannelReleased;
                    } else if (m_config.m_channels[1].m_sink == sink && m_config.m_channels[1].m_source == source) {
                        m_channelStates[1] = ChannelReleased;
                    } else if (m_config.m_channels[2].m_sink == sink && m_config.m_channels[2].m_source == source) {
                        m_channelStates[2] = ChannelReleased;
                        onMicrophoneChannelClosed();
                    } else if (m_config.m_channels[3].m_sink == sink && m_config.m_channels[3].m_source == source) {
                        m_channelStates[3] = ChannelReleased;
                    } else if (m_config.m_channels[4].m_sink == sink && m_config.m_channels[4].m_source == source) {
                        m_channelStates[4] = ChannelReleased;
                    } else if (m_config.m_channels[5].m_sink == sink && m_config.m_channels[5].m_source == source) {
                        m_channelStates[5] = ChannelReleased;
                    } else if (m_config.m_channels[6].m_sink == sink && m_config.m_channels[6].m_source == source) {
                        m_channelStates[6] = ChannelReleased;
                    }
                }
            break;
        }
        case 0x80000004: {
            int errorState = m_audioManagement->errorState();
            unsigned error = m_audioManagement->error();
            if (errorState == DataValid) {
                int sinkState = m_audioManagement->sinkState();
                int sink = m_audioManagement->sink();
                if (sinkState != DataValid)
                    hbAssertFailed(698, telAudioSource);
                int sourceState = m_audioManagement->sourceState();
                int source = m_audioManagement->source();
                if (sourceState != DataValid)
                    hbAssertFailed(700, telAudioSource);
                switch (error) {
                case 0:
                    trace.warning(errorInternal, sink, source);
                    break;
                case 2:
                    trace.warning(errorNotPossible, sink, source);
                    break;
                case 3:
                    trace.warning(errorNoResource, sink, source);
                    break;
                case 4:
                    trace.warning(errorAmplifier, sink, source);
                    break;
                case 1:
                    trace.warning(errorNotRegistered, sink, source);
                    if (!m_retryTimer.isRunning()) {
                        int channels = 7;
                        for (int i = 0; i < channels; i++) {
                            if (m_config.m_channels[i].m_sink == sink && m_config.m_channels[i].m_source == source) {
                                trace.warning(startRetry, m_config.m_retryInterval);
                                m_retryTimer.start(m_config.m_retryInterval, 1);
                                break;
                            }
                        }
                    }
                    break;
                default:
                    trace.error(errorUnknown, error, sink, source);
                    break;
                }
            } else {
                trace.warning(invalidError);
            }
        }
        case 0x80000003: {
            int sinkState = m_audioManagement->sinkState();
            int sink = m_audioManagement->sink();
            int sourceState = m_audioManagement->sourceState();
            int source = m_audioManagement->source();
            if (sinkState == DataValid)
                if (sourceState == DataValid) {
                    if (m_config.m_channels[0].m_sink == sink && m_config.m_channels[0].m_source == source) {
                        ChannelState state = ChannelClosed;
                        m_channelStates[0] = state;
                    } else if (m_config.m_channels[1].m_sink == sink && m_config.m_channels[1].m_source == source) {
                        m_channelStates[1] = ChannelClosed;
                    } else if (m_config.m_channels[2].m_sink == sink && m_config.m_channels[2].m_source == source) {
                        m_channelStates[2] = ChannelClosed;
                        onMicrophoneChannelClosed();
                    } else if (m_config.m_channels[3].m_sink == sink && m_config.m_channels[3].m_source == source) {
                        m_channelStates[3] = ChannelClosed;
                    } else if (m_config.m_channels[4].m_sink == sink && m_config.m_channels[4].m_source == source) {
                        m_channelStates[4] = ChannelClosed;
                    } else if (m_config.m_channels[5].m_sink == sink && m_config.m_channels[5].m_source == source) {
                        m_channelStates[5] = ChannelClosed;
                    } else if (m_config.m_channels[6].m_sink == sink && m_config.m_channels[6].m_source == source) {
                        m_channelStates[6] = ChannelClosed;
                    }
                }
            break;
        }
        case 0x80000001: {
            int sinkState = m_audioManagement->sinkState();
            int sourceState = m_audioManagement->sourceState();
            if (sinkState == DataValid) {
                if (sourceState == DataValid)
                    break;
            }
            trace.warning(invalidAudible);
            break;
        }
        default:
            trace.warning(unhandledAudioEvent, message.id());
            break;
        }
    }
}

void CGTelAudioHandler::onMicrophoneMessage(const CHBMessage &message)
{
    CHBTrace trace(&traceTelAudio);
    if (!m_microphone) {
        hbAssertFailed(853, telAudioSource);
    } else {
        switch (message.id()) {
        case 0xc0000000: {
            int state = m_microphone->connectionState();
            int connection = m_microphone->connection();
            if (state == DataValid)
                m_microphoneConnected = connection == 3;
            break;
        }
        case 0xc0000002: {
            int state = m_microphone->modeState();
            unsigned mode = m_microphone->mode();
            if (state == DataValid) {
                switch (mode) {
                case 0:
                    m_microphoneMuted = 0;
                    break;
                case 1:
                    m_microphoneMuted = 0;
                    break;
                case 2:
                    m_microphoneMuted = 0;
                    break;
                case 3:
                    m_microphoneMuted = 1;
                    break;
                }
            }
            updateMicrophone();
            break;
        }
        default:
            trace.warning(unhandledMicEvent, message.id());
            break;
        }
    }
}

void CGTelAudioHandler::startMicrophone()
{
    CHBTrace trace(&traceTelAudio);
    if (!m_microphone) {
        hbAssertFailed(1087, telAudioSource);
    } else if (m_microphone->isConnected()) {
        if (!m_microphoneRunning)
            m_microphone->setMode(3);
    } else {
        trace.warning(micNotConnected);
    }
}

void CGTelAudioHandler::stopMicrophone()
{
    CHBTrace trace(&traceTelAudio);
    if (!m_microphone) {
        hbAssertFailed(1115, telAudioSource);
    } else if (m_microphone->isConnected()) {
        if (m_microphoneRunning)
            m_microphone->setMode(0);
    } else {
        trace.warning(micNotConnected);
    }
}

void CGTelAudioHandler::resetMicrophone()
{
    CHBTrace trace(&traceTelAudio);
    if (!m_microphone)
        hbAssertFailed(1143, telAudioSource);
    else if (m_microphone->isConnected())
    m_microphone->setMode(0);
    else
        trace.warning(micNotConnected);
}

void CGTelAudioHandler::updateMicrophone()
{
    CHBTrace trace(&traceTelAudio);
    if (!m_microphone) {
        hbAssertFailed(1174, telAudioSource);
    } else if (m_microphone->isConnected()) {
        unsigned mode = m_microphone->mode();
        if (m_microphone->modeState() != DataValid) {
            trace.warning(invalidMicMode);
            mode = 0;
        }
        if (!m_telephonyAvailable || !m_deviceAvailable) {
            if (mode == 3)
                resetMicrophone();
        } else if (isMicrophoneNeeded()) {
            if (mode == 0)
                startMicrophone();
            else
                stopMicrophone();
        } else if (mode == 3) {
            resetMicrophone();
        }
    } else {
        trace.warning(micNotConnected);
    }
}

void CGTelAudioHandler::waitShortly()
{
    CHBTrace trace(&traceTelAudio);
    for (int i = 0; i < 7; i++)
        ;
}

void CGTelAudioHandler::onTelephonyMessage(const CHBMessage &message)
{
    int none = 0;
    CHBTrace trace(&traceTelAudio);
    if (!m_telephony) {
        hbAssertFailed(912, telAudioSource);
    } else {
        switch (message.id()) {
        case 0xc0000011:
        case 0xc0000013: {
            int instancesState = m_telephony->instancesState();
            const CInstanceList &instances = m_telephony->instances();
            if (instancesState == DataValid) {
                int instanceState = m_telephony->instanceState();
                unsigned char instance = m_telephony->instance();
                if (instanceState == DataValid) {
                    m_telephonyAvailable = 1;
                    m_deviceAvailable = 0;
                    int count = instances.count();
                    for (int i = 0; i < count; i++) {
                        if (instances[i] == instance) {
                            m_deviceAvailable = 1;
                            break;
                        }
                    }
                    if (!m_deviceAvailable)
                        trace.warning(deviceNotAvailable, instance);
                } else {
                    trace.warning(invalidInstance);
                    m_telephonyAvailable = 0;
                }
            } else {
                trace.warning(invalidInstances);
                m_telephonyAvailable = 0;
                m_deviceAvailable = 0;
            }
            registerEndpoints();
            if (!m_telephonyAvailable) {
                onIdle();
                resetCall();
                onAudioLost();
            }
            updateAudio();
            updateMicrophone();
            break;
        }
        case 0xc0000008: {
            int state = m_telephony->handsFreeState();
            int handsFree = m_telephony->handsFree();
            if (state == DataValid) {
                m_handsFree = handsFree;
            } else {
                trace.warning(invalidHandsFreeStatus);
                m_handsFree = none;
            }
            updateAudio();
            updateMicrophone();
            break;
        }
        case 0xc0000004: {
            int state = m_telephony->callStateState();
            unsigned callState = m_telephony->callState();
            if (state == DataValid) {
                if (m_callState != callState)
                    m_callHandled = none;
                else
                    trace.warning(callStateSame);
                m_callState = callState;
            } else {
                trace.warning(invalidCallState);
                m_callState = none;
                m_callHandled = none;
            }
            updateAudio();
            updateMicrophone();
            break;
        }
        case 0xc0000016: {
            int state = m_telephony->establishingState();
            const CCallInformationList &calls = m_telephony->establishingCalls();
            if (state == DataValid) {
                m_establishing = calls.count() > 0;
            } else {
                trace.warning(invalidEstablishing);
                m_establishing = none;
            }
            break;
        }
        case 0xc000000b: {
            int state = m_telephony->diallingState();
            const CCallInformationList &calls = m_telephony->diallingCalls();
            if (state == DataValid) {
                m_dialling = calls.count() > 0;
            } else {
                trace.warning(invalidDialling);
                m_dialling = none;
            }
            break;
        }
        case 0x80000002: {
            int state = m_telephony->dialState();
            int result = m_telephony->dialResult();
            if (message.m_result == 0x200) {
                if (state == DataValid) {
                    if (result)
                        updateAudio();
                    break;
                }
            }
            trace.warning(invalidDialResult);
            updateAudio();
            break;
        }
        default:
            trace.warning(unhandledTelEvent, message.id());
            break;
        }
    }
}

void CGTelAudioHandler::registerEndpoints()
{
    CHBTrace trace(&traceTelAudio);
    if (!m_registered && m_deviceAvailable && m_audioAvailable && m_audioManagement) {
        int sources = m_config.m_sources.count();
        for (int i = 0; i < sources; i++) {
            const CTelAudioEndpoint &endpoint = m_config.m_sources[i];
            unsigned char functionBlock = m_config.m_sources[i].m_functionBlock;
            unsigned char instance = m_config.m_sources[i].m_instance;
            unsigned char number = m_config.m_sources[i].m_number;
            m_audioManagement->registerSource(endpoint.m_id, functionBlock, instance, number);
        }
        int sinks = m_config.m_sinks.count();
        for (int i = 0; i < sinks; i++) {
            const CTelAudioEndpoint &endpoint = m_config.m_sinks[i];
            unsigned char functionBlock = m_config.m_sinks[i].m_functionBlock;
            unsigned char instance = m_config.m_sinks[i].m_instance;
            unsigned char number = m_config.m_sinks[i].m_number;
            m_audioManagement->registerSink(endpoint.m_id, functionBlock, instance, number);
        }
        m_registered = 1;
    }
}
