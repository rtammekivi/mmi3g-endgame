#ifndef CTTSPRESCTRL_H
#define CTTSPRESCTRL_H
#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"
#include "CTelList.h"

typedef CTelList<CHBString> CTTSStringList;

enum TTSEventResult {
    RESULT_OK_EVENT = 0x200,
    RESULT_INVALID = 0x201,
    RESULT_DATA_VALID = 0x202,
    RESULT_DATA_INVALID = 0x203,
    RESULT_REQUEST_ERROR = 0x204,
    RESULT_REQUEST_BUSY = 0x205
};

enum TTSValidity {
    TTS_DATA_VALID = 2
};

enum TTSRequestId {
    UPD_ID_NOP = -1,
    UPD_ID_requestAudioTrigger = 0,
    UPD_ID_requestSetLanguage = 1,
    UPD_ID_requestSetSpeed = 2,
    UPD_ID_requestSetVolume = 3,
    UPD_ID_requestSetVoice = 4,
    UPD_ID_requestSetPitch = 5
};

enum TTSJobType {
    TTSJOB_REQUEST_AUDIO_TRIGGER = 0,
    TTSJOB_REQUEST_SET_LANGUAGE = 1,
    TTSJOB_REQUEST_SET_VOICE = 2,
    TTSJOB_REQUEST_SET_VOLUME = 3,
    TTSJOB_REQUEST_SET_SPEECH = 4,
    TTSJOB_REQUEST_SET_PITCH = 5,
    TTSJOB_INTERNAL_GET_REQUEST = 6,
    TTSJOB_INTERNAL_SET_REQUEST = 7
};

enum TTSJobDirection {
    TTSJOB_SET = 0,
    TTSJOB_GET = 1,
    TTSJOB_ERR = 2
};

enum TTSJobState {
    TTSJOB_RUNNING = 0,
    TTSJOB_WAITING = 1
};

enum TTSJobValueType {
    TTSJOB_VALUE_STRING = 0,
    TTSJOB_VALUE_INT = 1,
    TTSJOB_VALUE_NONE = 2
};

enum TTSParameter {
    TTSPAR_NONE = 0,
    TTSPAR_AVAILLANG = 1,
    TTSPAR_SPEED = 2,
    TTSPAR_VOLUME = 3,
    TTSPAR_PITCH = 4,
    TTSPAR_VOICEID = 5,
    TTSPAR_MINSPEED = 6,
    TTSPAR_MAXSPEED = 7,
    TTSPAR_MINVOLUME = 8,
    TTSPAR_MAXVOLUME = 9,
    TTSPAR_MINPITCH = 10,
    TTSPAR_MAXPITCH = 11,
    TTSPAR_LANG = 12,
    TTSPAR_AVAILVOICEID = 13
};

enum TTSResponse {
    TTSRES_OK = 0,
    TTSRES_ABORTED = 1,
    TTSRES_ERROR = 3,
    TTSRES_NO_ROLE = 4,
    TTSRES_ROLE_ALREADY_SET = 5,
    TTSRES_ALREADY_RUNNING = 6,
    TTSRES_NOT_RUNNING = 7,
    TTSRES_LANGUAGE_NOT_SUPPORTED = 8,
    TTSRES_VOICE_NOT_SUPPORTED = 9,
    TTSRES_OUT_OF_RANGE = 10
};

enum TTSAudioMode {
    AUDIOMODE_START = 0,
    AUDIOMODE_REPEAT = 1,
    AUDIOMODE_ABORT = 2,
    AUDIOMODE_PAUSE = 3
};

enum TTSState {
    TTSSTATE_IDLE = 0,
    TTSSTATE_RUNNING = 1,
    TTSSTATE_STOPPING = 2
};

enum TTSInputMode {
    INPUTMODE_TEXT = 0,
    INPUTMODE_SMS = 1
};

enum TTSRoleName {
    ROLENAME_TTS1 = 1,
    ROLENAME_TTS2 = 2,
    ROLENAME_TMC_SDS_SMS = 3,
    ROLENAME_NAVI_TMC_ONRoute = 4
};

enum TTSResultStatus {
    RESULT_OK = 0,
    RESULT_RUNNING = 1,
    RESULT_ABORTED = 2,
    RESULT_ERROR = 3,
    RESULT_ERROR_STTS = 4
};

enum TTSCallState {
    CALLSTATE_READY = 0,
    CALLSTATE_RUNNING = 1,
    CALLSTATE_ERROR = 2
};

enum TTSAudioSourceState {
    AUDIOSOURCE_STOPPED = 0,
    AUDIOSOURCE_STARTED = 1,
    AUDIOSOURCE_AUDIBLE = 2
};

enum {
    AUDIOSOURCE_TTS_FIRST = 31,
    AUDIOSOURCE_TTS_LAST = 33
};

enum {
    AUDIO_RESPONSE_START_SOURCE = 0x80000000,
    AUDIO_RESPONSE_SET_AUDIBLE_SOURCE = 0x80000001,
    AUDIO_RESPONSE_STOP_SOURCE = 0x80000003,
    AUDIO_NOTIFY_AVAILABLE = 0xc0000005
};

enum {
    TTS_RESPONSE_GET_PARAMETER = 0x80000000,
    TTS_RESPONSE_PLAY_TEXT = 0x80000002,
    TTS_RESPONSE_PLAY_SMS = 0x80000003,
    TTS_RESPONSE_SET_PARAMETER = 0x80000004,
    TTS_RESPONSE_ABORT = 0x80000005,
    TTS_RESPONSE_WAIT = 0x80000007,
    TTS_NOTIFY_DEVICE_STATE = 0xc0000000,
    TTS_NOTIFY_CALL_STATE = 0xc0000001
};

const long long TTS_LANGUAGE_KEY = 0x2063a;

enum {
    TTS_CONNECTED = 2,
    TTS_CALLSTATE_VALID = 2,
    TTS_BUSY = 1,
    TTS_NOTIFY_LANGUAGES = 0xc0000005,
    TTS_NOTIFY_VOICES = 0xc0000006,
    HDD_NOTIFY_STATE = 0xc0000000,
    SWDL_NOTIFY_STATE = 0xc0000004,
    TTS_JOB_TIMEOUT = 60000
};

struct TTSParameterName {
    int m_id;
    const char *m_name;
};

extern const TTSParameterName sParameterNames[] __asm__("d_09711d78");
extern const CHBString emptyTTSString __asm__("d_09a6b4c0");

void hbFatal(int line, const char *file, const char *text) __asm__("FUN_0807eea8");
void hbSleep(int ms) __asm__("FUN_08080784");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char ttsPresCtrlFile[] __asm__("s_0970f8b0");
extern const char parameterNamesInconsistent[] __asm__("s_0970fa44");

struct CDeviceNotificationEvent {
    const int &getId() const { return m_id; }

    int m_0[6];
    int m_result;
    int m_id;
};

class CHBMutex {
public:
    CHBMutex(int count, int shared);
    ~CHBMutex();
    void lock() __asm__("FUN_0807c6b4");
    void unlock() __asm__("FUN_0807c6cc");

private:
    int m_0[2];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const void *event) = 0;

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int delay, int count) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

struct CTTSJob {
    CTTSJob();
    CTTSJob(const CTTSJob &other);
    ~CTTSJob();

    int m_type;
    int m_direction;
    int m_state;
    int m_parameter;
    int m_valueType;
    int m_intValue;
    CHBString m_stringValue;
};

class CTTSNotificationConsumer;

class CTTSDevice {
public:
    int getParameter(CTTSNotificationConsumer *consumer, const CHBString &domain, const CHBString &parameter) __asm__("FUN_08fd2934");
    int wait(CTTSNotificationConsumer *consumer, const CHBString &domain) __asm__("FUN_08fd2a20");
    int setParameter(CTTSNotificationConsumer *consumer, const CHBString &domain, const CHBString &parameter, const CHBString &value)
        __asm__("FUN_08fd28b4");
    int playText(CTTSNotificationConsumer *consumer, const CHBString &domain, const CHBString &text) __asm__("FUN_08fd27b8");
    int playSMS(CTTSNotificationConsumer *consumer, const CHBString &domain, const CHBString &text, const int &options)
        __asm__("FUN_08fd2830");
    const int &getConnectionState() const { return m_connectionState; }
    const int &getBusyState() const { return m_busyState; }
    const int &getPlayTextResult() const { return m_playTextResult; }
    const int &getPlaySMSResult() const { return m_playSMSResult; }
    const int &getSetResult() const { return m_setResult; }
    const int &getGetResult() const { return m_getResult; }
    const int &getAbortResult() const { return m_abortResult; }
    const int &getWaitResult() const { return m_waitResult; }
    const CHBString &getValue() const { return m_value; }

    int m_0[25];
    int m_connectionState;
    int m_busyState;
    int m_connectionValidity;
    int m_callState;
    int m_valueValidity;
    int m_78;
    int m_playTextValidity;
    int m_playSMSValidity;
    int m_setResultValidity;
    int m_getResultValidity;
    int m_abortValidity;
    int m_90;
    int m_waitValidity;
    int m_98[3];
    int m_playTextResult;
    int m_playSMSResult;
    int m_setResult;
    CHBString m_value;
    int m_getResult;
    int m_abortResult;
    int m_bc;
    int m_waitResult;
};

class CTTSPresCtrl;

class CTTSNotificationConsumer {
public:
    CTTSNotificationConsumer(CTTSPresCtrl *presCtrl);
    virtual ~CTTSNotificationConsumer();
    virtual void processTTSDeviceEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089ac61c");
    CTTSDevice *getDevice() __asm__("FUN_089a7420");

private:
    static int isFinished(int result) { return result == RESULT_OK || result == RESULT_ABORTED; }
    void processError(int result, int id) __asm__("FUN_089abfc0");
    int convertResult(unsigned result) __asm__("FUN_089ac0c0");
    void processResult(const int &result, const int &validity) __asm__("FUN_089ac174");
    void processResultWait(const int &result, const int &validity) __asm__("FUN_089ac230");
    void processResultAbort(const int &result, const int &validity) __asm__("FUN_089ac2ec");
    void processResultPlayTTS(const int &result, const int &validity) __asm__("FUN_089ac3a8");
    void processResultSetParam(const int &result, const int &validity) __asm__("FUN_089ac4a0");
    void processResultGetParam(const int &result, const CHBString &value) __asm__("FUN_089ac570");

    int m_4[3];
    CTTSPresCtrl *m_presCtrl;
    CTTSDevice *m_device;
};

class CTTSRequestListener {
public:
    CTTSRequestListener();
    virtual ~CTTSRequestListener();

private:
    int m_4[4];
};

class CSwdlDeviceConsumer {
public:
    CSwdlDeviceConsumer();
    virtual ~CSwdlDeviceConsumer();
    virtual void processEvent(const CDeviceNotificationEvent *event);

private:
    int m_4[3];
};

class CHddMgrConsumer {
public:
    CHddMgrConsumer();
    virtual ~CHddMgrConsumer();
    virtual void processEvent(const CDeviceNotificationEvent *event);

private:
    int m_4[3];
};

class CTTSDeviceConsumer {
public:
    CTTSDeviceConsumer();
    virtual ~CTTSDeviceConsumer();
    virtual void processEvent(const CDeviceNotificationEvent *event);

private:
    int m_4[3];
};

class CTTSPersistenceProxy {
public:
    const int &getResult() const { return m_result; }
    const long long &getKey() const { return m_key; }
    const CTelList<char> &getValue() const { return m_value; }

    int m_0[37];
    int m_result;
    long long m_key;
    int m_a0[2];
    CTelList<char> m_value;
};

class CTTSPersistenceData {
public:
    CTTSPersistenceData(CTTSPresCtrl *presCtrl);
    virtual ~CTTSPersistenceData();
    virtual void processPersistenceEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089ab9e8");

private:
    int m_4[3];
    CTTSPresCtrl *m_presCtrl;
    CTTSPersistenceProxy *m_persistenceProxy;
};

class CTTSAudioManagement {
public:
    const int &isAvailable() const { return m_available; }
    const int &getSource() const { return m_source; }
    int getAvailable() const { return m_availableValidity == TTS_DATA_VALID ? isAvailable() : 0; }
    const int &getSourceValidity() const { return m_sourceValidity; }
    const int &getAvailableValidity() const { return m_availableValidity; }

    int m_0[25];
    int m_available;
    int m_68[33];
    int m_availableValidity;
    int m_f0[3];
    int m_sourceValidity;
    int m_100[6];
    int m_source;
};

class CTTSAudioHandler {
public:
    CTTSAudioHandler(CTTSPresCtrl *presCtrl);
    virtual ~CTTSAudioHandler();
    virtual void processAudioManagementNotificationEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089abcb8");

private:
    static int isTTSSource(int source) { return source >= AUDIOSOURCE_TTS_FIRST && source <= AUDIOSOURCE_TTS_LAST; }

    int m_4[3];
    CTTSPresCtrl *m_presCtrl;
    CTTSAudioManagement *m_audioManagement;
    int m_available;
    int m_sourceState;
};

class CHddMgr {
public:
    static CHddMgr *attach(const char *name) __asm__("FUN_0852bc30");
    void subscribe(unsigned id, CHddMgrConsumer *consumer) __asm__("FUN_0852bd30");
    const int &getState() const { return m_state; }

private:
    int m_0[26];
    int m_state;
};

class CSwdlDevice {
public:
    static CSwdlDevice *attach(const char *name) __asm__("FUN_086c2c58");
    void subscribe(unsigned id, CSwdlDeviceConsumer *consumer) __asm__("FUN_086c2d2c");
    void unsubscribe(CSwdlDeviceConsumer *consumer) __asm__("FUN_086c2d54");
    void detach() __asm__("FUN_086c2ccc");
    const int &getRunningState() const { return m_runningState; }
    int getRunningStateValidity() const { return m_runningStateValidity; }

private:
    int m_0[27];
    int m_runningState;
    int m_70[18];
    int m_runningStateValidity;
};

class CTTSDeviceCtrl {
public:
    static CTTSDeviceCtrl *attach(const char *name) __asm__("FUN_08737b20");
    void subscribe(unsigned id, CTTSDeviceConsumer *consumer) __asm__("FUN_08737bf4");
    void unsubscribe(CTTSDeviceConsumer *consumer) __asm__("FUN_08737c1c");
    void detach() __asm__("FUN_08737b94");
};

class CSpeechIoDevice {
public:
    static CSpeechIoDevice *attach(const char *name) __asm__("FUN_089c82ac");
    static int start(const char *name) __asm__("FUN_089c8290");
    void detach() __asm__("FUN_089c82d8");
};

class CTTSPresCtrlBase {
public:
    CTTSPresCtrlBase();
    virtual ~CTTSPresCtrlBase();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setLanguage(const CHBString &language);
    virtual void setVoice(const CHBString &voice);
    virtual void setVolume(int volume);
    virtual void setSpeed(int speed);
    virtual void setPitch(int pitch);
    virtual void v10();
    virtual void v11();
    virtual void setMinVolume(int volume);
    virtual void setMaxVolume(int volume);
    virtual void setMinSpeed(int speed);
    virtual void setMaxSpeed(int speed);
    virtual void setMinPitch(int pitch);
    virtual void setMaxPitch(int pitch);
    virtual void requestSetRole(const int &role) = 0;
    virtual void requestAudioTrigger(const unsigned char &source, const int &mode, const int &inputMode, const CHBString &text,
        const unsigned char &position) = 0;
    virtual void requestSetLanguage(const CHBString &language) = 0;
    virtual void requestSetVoice(const CHBString &voice) = 0;
    virtual void requestSetVolume(const unsigned &volume) = 0;
    virtual void requestSetSpeed(const unsigned &speed) = 0;
    virtual void requestSetPitch(const unsigned &pitch) = 0;
    virtual void responseSetRole(const int &result);
    virtual void responseAudioTrigger(const unsigned char &source, const int &result);
    virtual void responseSetLanguage(const int &result);
    virtual void responseSetVoice(const int &result);
    virtual void responseSetVolume(const int &result);
    virtual void responseSetSpeed(const int &result);
    virtual void responseSetPitch(const int &result);
    void setActive(int active) __asm__("FUN_089abe80");
    const unsigned char &getActiveSource() const { return m_activeSource; }
    void notifyListChanged(unsigned id) __asm__("FUN_091bc508");
    const unsigned &getMinVolume() const { return m_minVolume; }
    const unsigned &getMaxVolume() const { return m_maxVolume; }
    const unsigned &getMinSpeed() const { return m_minSpeed; }
    const unsigned &getMaxSpeed() const { return m_maxSpeed; }
    const unsigned &getMinPitch() const { return m_minPitch; }
    const unsigned &getMaxPitch() const { return m_maxPitch; }

protected:
    int m_4[26];
    unsigned char m_activeSource;
    int m_70;
    CHBString m_language;
    int m_78[4];
    CTTSStringList m_languages;
    CTTSStringList m_voices;
    unsigned m_minVolume;
    unsigned m_maxVolume;
    unsigned m_minSpeed;
    unsigned m_maxSpeed;
    unsigned m_minPitch;
    unsigned m_maxPitch;
    int m_c0;
    int m_languageValidity;
    int m_c8[4];
    int m_languagesValidity;
    int m_voicesValidity;
    int m_minVolumeValidity;
    int m_maxVolumeValidity;
    int m_minSpeedValidity;
    int m_maxSpeedValidity;
    int m_minPitchValidity;
    int m_maxPitchValidity;
};

class CTTSPresCtrl : public CTTSPresCtrlBase,
                     public CTTSRequestListener,
                     public CSwdlDeviceConsumer,
                     public CHddMgrConsumer,
                     public CTTSDeviceConsumer,
                     public CHBTimerListener {
public:
    CTTSPresCtrl();
    virtual ~CTTSPresCtrl();
    static int singleSpeakCallback() __asm__("FUN_089a7498");
    static int addJobsCallback() __asm__("FUN_089aa8e8");
    void singleSpeak(const CHBString &domain, const CHBString &text) __asm__("FUN_089a7454");
    void addJobs() __asm__("FUN_089aa854");
    void requestGetParameter() __asm__("FUN_089a7744");
    void requestSetParameter(int parameter, const CHBString &value) __asm__("FUN_089a78cc");
    void repeatBusy() __asm__("FUN_089a7a3c");
    void setParameter() __asm__("FUN_089aab74");
    void getParameter(const CHBString &value) __asm__("FUN_089aae48");
    void funcInternalGetRequest(int parameter) __asm__("FUN_089a7864");
    void funcInternalSetRequest(int parameter, CHBString value) __asm__("FUN_089a79d8");
    int checkLanguage(const CHBString &language) __asm__("FUN_089a824c");
    void finishLanguageSetting() __asm__("FUN_089a9a68");
    void setSISLanguage(const CHBString &language) __asm__("FUN_089a9b44");
    void checkSISLanguage() __asm__("FUN_089a9d34");
    void funcJobDebug(const CHBString &caller) __asm__("FUN_089a8450");
    int funcJobGet(unsigned &parameter) __asm__("FUN_089a8758");
    void funcJobRemove(int parameter) __asm__("FUN_089a8aa0");
    void funcJobProcess() __asm__("FUN_089a9640");
    void funcJobAdd(int type, int direction, int parameter, int valueType, const char *value) __asm__("FUN_089a98c8");
    void sendResponse(unsigned id, const int &result) __asm__("FUN_089a8c1c");
    void sendResponse(const int &result) __asm__("FUN_089a9dc8");
    int checkTTSRequest(int id) __asm__("FUN_089a8db4");
    int initTTSRequest(int id) __asm__("FUN_089a8f48");
    int initTTSStopRequest(int id) __asm__("FUN_089a8fa0");
    int checkTTSReady(int id) __asm__("FUN_089a9034");
    void requestSetPitchInt(const unsigned &pitch) __asm__("FUN_089a9128");
    void requestSetSpeedInt(const unsigned &speed) __asm__("FUN_089a9228");
    void requestSetVolumeInt(const unsigned &volume) __asm__("FUN_089a9328");
    void requestSetVoiceInt(const CHBString &voice) __asm__("FUN_089a9428");
    void requestSetLanguageInt(const CHBString &language) __asm__("FUN_089a9534");
    void playText(const int &inputMode, const CHBString &text, const unsigned char &position) __asm__("FUN_089a9e84");
    void abort() __asm__("FUN_089a76b4");
    void initTTS() __asm__("FUN_089aa1d4");
    int parseInt(const CHBString &text, int &value) __asm__("FUN_089a7b38");
    void parseString2List(const CHBString &text, CTTSStringList &list) __asm__("FUN_089aaa04");
    virtual void requestSetRole(const int &role) __asm__("FUN_089aa30c");
    virtual void requestAudioTrigger(const unsigned char &source, const int &mode, const int &inputMode, const CHBString &text,
        const unsigned char &position) __asm__("FUN_089a9fdc");
    virtual void requestSetLanguage(const CHBString &language) __asm__("FUN_089aa664");
    virtual void requestSetVoice(const CHBString &voice) __asm__("FUN_089aa5e8");
    virtual void requestSetVolume(const unsigned &volume) __asm__("FUN_089aa580");
    virtual void requestSetSpeed(const unsigned &speed) __asm__("FUN_089aa518");
    virtual void requestSetPitch(const unsigned &pitch) __asm__("FUN_089aa4b0");
    virtual void v32();
    virtual void v33();
    virtual void HddMgrEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089a7608");
    virtual void processTimerEvent(const void *event) __asm__("FUN_089aa998");
    virtual void processSwdlDeviceEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089aa710");
    virtual void processTTSEvent(const CDeviceNotificationEvent *event) __asm__("FUN_089a8324");

    int getState() const { return m_state; }
    int isRunning() const { return m_state == TTSSTATE_RUNNING || m_state == TTSSTATE_STOPPING; }
    void setState(int state) { m_state = state; }
    void resetState() { m_state = TTSSTATE_IDLE; }
    const CHBString &getDomain() const { return m_domain; }
    void takeActiveSource() { m_requestedSource = getActiveSource(); }

private:
    int isVoiceAvailable(const CHBString &voice) const
    {
        int available = 0;
        if (m_voicesValidity == TTS_DATA_VALID) {
            const CTTSStringList &voices = m_voices;
            for (int i = 0; i < voices.count(); i++) {
                if (voice == voices[i]) {
                    available = 1;
                    break;
                }
            }
        }
        return available;
    }

    static int isNaviRole(int role) { return role == ROLENAME_TTS2 || role == ROLENAME_NAVI_TMC_ONRoute; }

    static CTTSPresCtrl *s_instance __asm__("d_09a50470");

    CTTSJob m_newJob;
    CTTSNotificationConsumer m_consumer;
    CTTSPersistenceData m_persistence;
    CTTSAudioHandler m_audioHandler;
    CSwdlDevice *m_swdlDevice;
    CSpeechIoDevice *m_speechIoDevice;
    CHddMgr *m_hddMgr;
    CTTSDeviceCtrl *m_ttsDevice;
    int m_state;
    int m_role;
    int m_roleSet;
    CHBString m_domain;
    int m_currentParameter;
    CHBString m_value;
    CHBString m_requestedLanguage;
    CHBString m_sisLanguage;
    CHBString m_1e8;
    int m_requestId;
    unsigned char m_requestedSource;
    int m_initializing;
    int m_repeat;
    int m_hddAttached;
    CTelList<CTTSJob> m_jobs;
    CHBMutex m_jobMutex;
    CHBTimer m_jobTimer;
};

#endif
