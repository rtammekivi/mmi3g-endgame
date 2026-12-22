#ifndef CTIMTUNERPRESCTRLIMPL_H
#define CTIMTUNERPRESCTRLIMPL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CInterfaceVersion {
    int m_major;
    int m_minor;
    int m_patch;
};

struct CHBNotificationEvent {
    char m_pad0[20];
    int m_reason;
    unsigned short m_24;
    unsigned short m_functionId;
    unsigned m_id;
};

class CHBTimerListener;

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    void start(int ms, int once) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");
    int isRunning() const { return m_id != 0; }

private:
    int m_0[3];
    int m_id;
};

int isTimerEvent(int id, const CHBTimer &timer) __asm__("FUN_080949b0");

enum TIMStatus {
    TIM_UNDEFINED = 0,
    TIM_STOP = 1,
    TIM_PLAY = 2,
    TIM_PAUSE = 3,
    TIM_FAST_FORWARD = 4,
    TIM_FAST_BACKWARD = 5,
    TIM_RECORD = 6
};

enum TIMPlaybackMode {
    PLAYBACK_NONE = 0,
    PLAYBACK_STOP = 1,
    PLAYBACK_PLAY = 2,
    PLAYBACK_PAUSE = 3,
    PLAYBACK_FAST_FORWARD = 4,
    PLAYBACK_FAST_BACKWARD = 5
};

enum TIMPlaybackResult {
    PLAYBACK_OK = 2,
    PLAYBACK_FAILED = 3,
    PLAYBACK_NO_DEVICE = 4
};

enum TIMDeviceState {
    DEVICE_DISCONNECTED = 1,
    DEVICE_NO_AUDIO = 2,
    DEVICE_AVAILABLE = 3
};

enum TIMRecordState {
    RECORD_UNDEFINED = 0,
    RECORD_RECORDING = 1,
    RECORD_WAIT_FOR_MESSAGE_LIST = 2,
    RECORD_WAIT_FOR_STATUS = 3
};

class CTIMDeviceListener;

class CTIMByteValue {
public:
    int get() const __asm__("FUN_0809d03c");

private:
    char m_0[24];
};

class CTIMShortValue {
public:
    unsigned short get() const __asm__("FUN_0809d2a8");

private:
    char m_0[24];
};

class CTIMBoolValue {
public:
    int get() const __asm__("FUN_0809e6ec");

private:
    char m_0[24];
};

class CTIMAttribute {
public:
    virtual ~CTIMAttribute();
    virtual void v8();
    virtual void reset();
    void addListener(CTIMDeviceListener *listener) __asm__("FUN_08c6dc20");
    void removeListener(CTIMDeviceListener *listener) __asm__("FUN_08c6e32c");
    int enableNotification() __asm__("FUN_08c5d65c");
    int disableNotification() __asm__("FUN_08c5d4d0");

private:
    char m_4[0x1ac - 4];
};

class CTIMStatusAttribute : public CTIMAttribute {
public:
    CTIMByteValue m_status;
    CTIMShortValue m_timePosition;
};

class CTIMMemoUsageAttribute : public CTIMAttribute {
public:
    CTIMByteValue m_memory;
    CTIMByteValue m_freeMessages;
};

class CTIMRecordingSettingsAttribute : public CTIMAttribute {
public:
    CTIMByteValue m_numberOfTimers;
    CTIMBoolValue m_recordAfterShutdown;
};

class CTIMRecordTimerAttribute : public CTIMAttribute {
public:
    int setHour(int id, unsigned char hour) __asm__("FUN_089a39b8");
    int setMinute(int id, unsigned char minute) __asm__("FUN_089a3a30");
    int setActive(int id, int active) __asm__("FUN_089a3aac");
    int send(int opType, int id, int field) __asm__("FUN_08c61de4");
    unsigned char getHour(int id) { return getByte(m_hours, id); }
    unsigned char getMinute(int id) { return getByte(m_minutes, id); }
    int getActive(int id) { return getByte(m_active, id); }

private:
    int getByte(const char *column, int id) __asm__("FUN_08c625b0");

    char m_1ac[12];
    char m_hours[16];
    char m_minutes[16];
    char m_active[16];
};

class CTIMDevice {
public:
    static CTIMDevice *create(int instance, CTIMDeviceListener *listener, int flags) __asm__("FUN_089a58d0");
    void removeListener(CTIMDeviceListener *listener) __asm__("FUN_08c6f068");
    CTIMStatusAttribute &getStatus() __asm__("FUN_0920cd24");
    CTIMAttribute &getMessageList() __asm__("FUN_0920cd36");
    CTIMAttribute &getPlayback() __asm__("FUN_0920cd4a");
    CTIMAttribute &getDateTime() __asm__("FUN_0920cd5e");
    CTIMRecordTimerAttribute &getRecordTimer() __asm__("FUN_0920cd72");
    CTIMMemoUsageAttribute &getMemoUsage() __asm__("FUN_0920cd86");
    CTIMAttribute &getMessageFrequencyList() __asm__("FUN_0920cd9a");
    CTIMAttribute &getLogging() __asm__("FUN_0920cdae");
    CTIMRecordingSettingsAttribute &getRecordingSettings() __asm__("FUN_0920cdc2");
    static unsigned char getFBlockId() __asm__("FUN_0920cdd6");
    int isConnected() const { return m_instance != 0x7fff; }
    unsigned char getInstanceId() const { return m_instanceId; }

private:
    char m_0[6];
    unsigned short m_instance;
    char m_8[64 - 8];
    unsigned char m_instanceId;
};

class CAudioManagementListener;
class CCarKombiListener;

class CAudioManagementProxy {
public:
    static CAudioManagementProxy *getProxy(const char *roleName) __asm__("FUN_0839075c");
    static void releaseProxy(const char *roleName) __asm__("FUN_083907e4");
    void addListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_0839085c");
    void removeListener(unsigned id, CAudioManagementListener *listener) __asm__("FUN_08390870");
    void registerSource(const int &id, unsigned char fblock, unsigned char inst, unsigned char nr) __asm__("FUN_08390948");
    const int &getAvailable() const { return m_available; }
    int getAvailableValidity() const { return m_availableValidity; }

private:
    char m_0[100];
    int m_available;
    char m_104[0xec - 104];
    int m_availableValidity;
};

struct CCarKombiTime {
    unsigned char m_second;
    unsigned char m_minute;
    unsigned char m_hour;
};

class CCarKombiProxy {
public:
    static CCarKombiProxy *getProxy(const char *roleName) __asm__("FUN_09157918");
    static void releaseProxy(const char *roleName) __asm__("FUN_09157944");
    void addListener(unsigned id, CCarKombiListener *listener) __asm__("FUN_091579a4");
    void removeListener(CCarKombiListener *listener) __asm__("FUN_091579cc");
};

struct CTIMMessage {
    CHBString m_station;
    unsigned char m_id;
    unsigned char m_lengthMinutes;
    unsigned char m_lengthSeconds;
    unsigned char m_hour;
    unsigned char m_minute;
    unsigned char m_day;
    unsigned char m_month;
    unsigned char m_year;
    unsigned short m_pi;

    const CHBString &getStation() const { return m_station; }
    unsigned char getId() const { return m_id; }
    const unsigned char &getLengthMinutes() const { return m_lengthMinutes; }
    const unsigned char &getLengthSeconds() const { return m_lengthSeconds; }
    const unsigned char &getHour() const { return m_hour; }
    const unsigned char &getMinute() const { return m_minute; }
    const unsigned char &getDay() const { return m_day; }
    const unsigned char &getMonth() const { return m_month; }
    const unsigned char &getYear() const { return m_year; }
    const unsigned short &getPi() const { return m_pi; }
};

struct CTIMRecordTimer {
    CTIMRecordTimer();
    unsigned char getId() const { return m_id; }
    void setId(unsigned char id) { m_id = id; }
    void setHour(unsigned char hour) { m_hour = hour; }
    void setMinute(unsigned char minute) { m_minute = minute; }
    void setActive(int active) { m_active = active; }
    const unsigned char &getHour() const { return m_hour; }
    const unsigned char &getMinute() const { return m_minute; }
    const int &getActive() const { return m_active; }
    unsigned char m_id;
    unsigned char m_hour;
    unsigned char m_minute;
    int m_active;
};

struct CTIMMessageFrequency {
    unsigned char m_id;
    int m_frequency;
};

struct CTIMTimeStatus {
    int m_status;
    unsigned short m_timePosition;
    const int &getStatus() const { return m_status; }
    const unsigned short &getTimePosition() const { return m_timePosition; }
};

struct CTIMMemoUsage {
    unsigned char m_memory;
    unsigned char m_freeMessages;
    void setMemory(unsigned char memory) { m_memory = memory; }
    void setFreeMessages(unsigned char freeMessages) { m_freeMessages = freeMessages; }
    const unsigned char &getMemory() const { return m_memory; }
    const unsigned char &getFreeMessages() const { return m_freeMessages; }
};

struct CTIMRecordingSettings {
    CTIMRecordingSettings();
    unsigned char m_numberOfTimers;
    int m_recordAfterShutdown;
};

class CTIMMessageList {
public:
    int count() const { return m_count; }
    const CTIMMessage &operator[](int i) const __asm__("FUN_0893dcd4");

private:
    int m_count;
    int m_capacity;
    CTIMMessage *m_items;
};

class CTIMRecordTimerList {
public:
    int count() const { return m_count; }
    const CTIMRecordTimer &operator[](int i) const __asm__("FUN_0893dd44");
    void clear() __asm__("FUN_089a6458");
    void add(const CTIMRecordTimer &timer) __asm__("FUN_089a65c0");

private:
    int m_count;
    int m_capacity;
    CTIMRecordTimer *m_items;
};

class CHBComponentBase {
public:
    CHBComponentBase();
    virtual ~CHBComponentBase();
    virtual CInterfaceVersion getInterfaceVersion() = 0;

private:
    int m_4[4];
};

class CSPHTIMTunerStub {
public:
    CSPHTIMTunerStub();
    virtual ~CSPHTIMTunerStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateStatus(const CTIMTimeStatus &status);
    virtual void updateMessageList(const CTIMMessageList &list);
    virtual void updateRecordTimer(const CTIMRecordTimerList &list);
    virtual void updateMemoUsage(const CTIMMemoUsage &usage);
    virtual void updateDeviceState(const TIMDeviceState &state);
    virtual void updateRecordingSettings(const CTIMRecordingSettings &settings);
    virtual void requestPlayback(const TIMPlaybackMode &mode, const unsigned char &id) = 0;
    virtual void requestSetTimer(const CTIMRecordTimer &timer) = 0;
    virtual void requestRecordAfterShutdown(const int &mode) = 0;
    virtual void responsePlayback(const TIMPlaybackResult &result);
    virtual void onClientAttached();
    virtual void onClientDetached();
    void notify(unsigned id) __asm__("FUN_091b858c");
    const CTIMMessageList &getMessageList() const { return m_messages; }
    CTIMTimeStatus &getTimeStatus() { return m_timeStatus; }
    CTIMMemoUsage &getMemoUsage() { return m_memoUsage; }
    CTIMRecordTimerList &getTimers() { return m_timers; }
    const CTIMRecordingSettings &getRecordingSettings() const { return m_settings; }

protected:
    int m_4[26];
    CTIMMessageList m_messages;
    int m_120[4];
    CTIMRecordTimerList m_timers;
    int m_148[2];
    CTIMTimeStatus m_timeStatus;
    CTIMMemoUsage m_memoUsage;
    int m_168;
    CTIMRecordingSettings m_settings;
    int m_180[6];
};

class CSPHTIMTunerEngineeringStub {
public:
    CSPHTIMTunerEngineeringStub();
    virtual ~CSPHTIMTunerEngineeringStub();
    virtual void processEvent(const CHBNotificationEvent &event);
    virtual CInterfaceVersion getInterfaceVersion() = 0;
    virtual void updateMessageFrequencyList(const void *list);
    virtual void updateMessageFrequencyActive(int active);
    virtual void requestMessageFrequencyActive(const int &active) = 0;
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2) = 0;
    virtual void onClientAttached();
    virtual void onClientDetached();

protected:
    int m_4[34];
};

class CTIMDeviceListener {
public:
    CTIMDeviceListener();
    virtual ~CTIMDeviceListener();
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void processTimerEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CAudioManagementListener {
public:
    CAudioManagementListener();
    virtual ~CAudioManagementListener();
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CCarKombiListener {
public:
    CCarKombiListener();
    virtual ~CCarKombiListener();
    virtual void processCSPHCarKombiNotificationEvent(const CHBNotificationEvent &event) = 0;

private:
    int m_4[3];
};

class CTIMTunerPresCtrl : public CHBComponentBase,
                          public CSPHTIMTunerStub,
                          public CSPHTIMTunerEngineeringStub,
                          public CTIMDeviceListener,
                          public CHBTimerListener,
                          public CAudioManagementListener,
                          public CCarKombiListener {
public:
    CTIMTunerPresCtrl();
    virtual ~CTIMTunerPresCtrl();
    virtual CInterfaceVersion getInterfaceVersion() __asm__("FUN_089a3b9c");
    virtual void processLogDevInfoEvent(const CHBNotificationEvent &event) __asm__("FUN_089a6da0");
    virtual void processTimerEvent(const CHBNotificationEvent &event) __asm__("FUN_089a4314");
    virtual void processAudioManagementNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089a4b38");
    virtual void processCSPHCarKombiNotificationEvent(const CHBNotificationEvent &event) __asm__("FUN_089a463c");
    virtual void requestPlayback(const TIMPlaybackMode &mode, const unsigned char &id) __asm__("FUN_089a54b4");
    virtual void requestSetTimer(const CTIMRecordTimer &timer) __asm__("FUN_089a562c");
    virtual void requestRecordAfterShutdown(const int &mode) __asm__("FUN_089a3c78");
    virtual void requestMessageFrequencyActive(const int &active) __asm__("FUN_089a3d34");
    virtual void requestTriggerDebugCommand(const int &command, const int &param1, const int &param2)
        __asm__("FUN_089a5140");

private:
    void printDebugHelp() __asm__("FUN_089a3da4");
    void sendRecordCommand(int command) __asm__("FUN_089a3e7c");
    void printMessageList() __asm__("FUN_089a505c");
    void registerAudioSources() __asm__("FUN_089a4968");
    void updateStatus() __asm__("FUN_089a4074");
    void updateDateTime() __asm__("FUN_089a446c");
    void sendPlayback(int mode, unsigned char id) __asm__("FUN_089a46a4");
    void fastBackwardMessage() __asm__("FUN_089a4718");
    void fastForwardMessage() __asm__("FUN_089a47a8");
    void pauseMessage() __asm__("FUN_089a4844");
    void stopMessage() __asm__("FUN_089a48dc");
    void playMessage(unsigned char id) __asm__("FUN_089a5348");
    int hasMessage(const unsigned char &id) __asm__("FUN_089a52f8");
    int hasRecordTimer(const unsigned char &id) __asm__("FUN_089a55d0");
    void processDeviceConnected() __asm__("FUN_089a4a84");
    void processDeviceDisconnected() __asm__("FUN_089a3ee0");
    void processStatus(const CHBNotificationEvent &event) __asm__("FUN_089a6cf4");
    void processProcessingTIMPlayback() __asm__("FUN_089a4030");
    void processResultTIMPlayback(int error) __asm__("FUN_089a3bc0");
    void processStatusTIMStatus() __asm__("FUN_089a4178");
    void processStatusTIMMemoUsage() __asm__("FUN_089a43b0");
    void processStatusTIMRecordTimer() __asm__("FUN_089a65dc");
    void processStatusTIMRecordingSettings() __asm__("FUN_089a673c");
    void processStatusTIMMessageList() __asm__("FUN_089a6004");
    void processStatusTIMMessageFrequencyList() __asm__("FUN_089a6b78");

    CTIMDevice *m_device;
    CAudioManagementProxy *m_audioManagement;
    CCarKombiProxy *m_carKombi;
    int m_deviceConnected;
    int m_audioAvailable;
    int m_dateTimePending;
    int m_recordPending;
    int m_messageFrequencyActive;
    int m_settingsReceived;
    int m_recordTimerPending;
    unsigned char m_second;
    unsigned char m_minute;
    unsigned char m_hour;
    unsigned char m_day;
    unsigned char m_month;
    unsigned char m_year;
    int m_status;
    int m_playbackPending;
    CHBTimer m_playbackTimer;
    unsigned char m_currentMessage;
    TIMPlaybackMode m_nextMode;
    unsigned char m_nextMessage;
    CHBTimer m_statusTimer;
    int m_recordState;
    int m_pendingRecordAfterShutdown;
    const CTIMRecordTimer *m_pendingTimer;
};

extern const char s_stop[] __asm__("s_0970e800");
extern const char s_play[] __asm__("s_0970e808");
extern const char s_pause[] __asm__("s_0970e810");
extern const char s_fastForward[] __asm__("s_0970e818");
extern const char s_fastBackward[] __asm__("s_0970e828");
extern const char s_record[] __asm__("s_0970e838");
extern const char s_undefined[] __asm__("s_0970e840");

inline const char *statusName(int status)
{
    return status == TIM_STOP            ? s_stop
           : status == TIM_PLAY          ? s_play
           : status == TIM_PAUSE         ? s_pause
           : status == TIM_FAST_FORWARD  ? s_fastForward
           : status == TIM_FAST_BACKWARD ? s_fastBackward
           : status == TIM_RECORD        ? s_record
                                         : s_undefined;
}

extern const char emptyText[] __asm__("s_0970eb04");
extern const char notText[] __asm__("s_0970eafc");
extern const char notCapitalText[] __asm__("s_0970ebe4");
extern const unsigned char invalidMessageId __asm__("d_0970e424");

#endif
