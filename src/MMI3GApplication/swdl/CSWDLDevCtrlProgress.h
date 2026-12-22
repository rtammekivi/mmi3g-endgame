#ifndef CSWDLDEVCTRLPROGRESS_H
#define CSWDLDEVCTRLPROGRESS_H

#pragma interface

#include "CSPHSwdlSelectionClientBase.h"
#include "CSPSwdlDevCtrlClientBase.h"
#include "CSWDLDevCtrlBase.h"
#include "CSwdlEventClients.h"
#include "CSwdlFlashEvent.h"
#include "CSwdlTimer.h"

class CSwdlConnectionInfo {
public:
    CSwdlConnectionInfo();
    ~CSwdlConnectionInfo();
    int operator!=(const CSwdlConnectionInfo &info) const __asm__("FUN_087254ac");

    unsigned char m_connection;
    unsigned char m_valid;
    unsigned char m_diagnosis;
    unsigned char m_network;
    unsigned char m_locked;
    unsigned char m_session;
    unsigned char m_online;
};

struct CSwdlModuleState {
    CSwdlModuleState();

    CHBString m_device;
    unsigned char m_state;
};

class CSwdlModuleStateList {
public:
    CSwdlModuleStateList();
    ~CSwdlModuleStateList();
    void append(const CSwdlModuleState &state) __asm__("FUN_0861f128");
    int operator==(const CSwdlModuleStateList &list) const __asm__("FUN_0861f290");
    CSwdlModuleStateList &operator=(const CSwdlModuleStateList &list) __asm__("FUN_0861f1d8");

private:
    int m_count;
    int m_capacity;
    CSwdlModuleState *m_data;
    CSwdlModuleState m_default;
};

struct CSwdlDownloadProgress {
    CSwdlDownloadProgress();
    CSwdlDownloadProgress &operator=(const CSwdlDownloadProgress &progress) __asm__("FUN_0861cb7c");
    int operator==(const CSwdlDownloadProgress &progress) const __asm__("FUN_0861c974");
    int operator!=(const CSwdlDownloadProgress &progress) const __asm__("FUN_0861c9c0");

    int m_device;
    int m_module;
    unsigned char m_remaining;
    CHBString m_name;
};

struct CSwdlFlashState {
    CSwdlFlashState();
    CSwdlFlashState &operator=(const CSwdlFlashState &state) __asm__("FUN_0861cbb4");
    int operator!=(const CSwdlFlashState &state) const __asm__("FUN_0861ca1c");

    int m_state;
    unsigned char m_module;
    CHBString m_text;
};

class CSwdlTimerMap {
public:
    CSwdlTimerMap();
    ~CSwdlTimerMap();
    int count() const { return m_count; }
    int indexOf(const CHBString &name) const __asm__("FUN_0861f828");
    CSwdlTimer *&at(int i) __asm__("FUN_0861e1fc");
    void insert(const CHBString &name, CSwdlTimer *const &timer) __asm__("FUN_086208cc");
    void remove(int first, int last) __asm__("FUN_0861f91c");

private:
    int m_count;
    int m_4[6];
};

class CSwdlCounterMap {
public:
    CSwdlCounterMap();
    ~CSwdlCounterMap();
    int indexOf(const CHBString &name) const __asm__("FUN_0861eab8");
    int &at(int i) __asm__("FUN_0861e1ac");
    void insert(const CHBString &name, const int &count) __asm__("FUN_08620b88");

private:
    int m_0[7];
};

class CSPHSwdlProgressStub {
public:
    CSPHSwdlProgressStub();
    virtual ~CSPHSwdlProgressStub();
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

    const CSwdlConnectionInfo &connectionInfo() const { return m_connectionInfo; }
    const CSwdlStringList &missingDevices() const { return m_missingDevices; }
    CSwdlStringList &missingDevices() { return m_missingDevices; }
    void setDownloadState(const int &state) __asm__("FUN_0862e748");
    void setConnectionInfo(const CSwdlConnectionInfo &info) __asm__("FUN_0862e834");
    void setProgress(const int &device, const int &module, const unsigned char &remaining, const CHBString &name)
        __asm__("FUN_0862ebf0");
    void setFlashState(const int &state, const unsigned char &module, const CHBString &text) __asm__("FUN_0862ec84");
    void setError(const int &error, const CHBString &text) __asm__("FUN_0862ef34");
    void requestUserInput(const int &id, const CHBString &text, int timeout, int button, int count,
                          const CHBString &buttons) __asm__("FUN_0862efc8");
    void setCurrentDevices(const CSwdlStringList &devices) __asm__("FUN_0862f098");
    void setPendingDevices(const CSwdlStringList &devices) __asm__("FUN_0862f1c8");
    void setModuleStates(const CSwdlModuleStateList &states) __asm__("FUN_0862f330");

protected:
    int m_4[26];
    CSwdlConnectionInfo m_connectionInfo;
    int m_74[6];
    CSwdlStringList m_missingDevices;
    int m_9c[11];
    CHBString m_updateTarget;
};

class CSWDLDevCtrlProgress : public CSWDLDevCtrlBase,
                             public CSPHSwdlProgressStub,
                             public CSwdlPopupEventClient,
                             public CSPHSwdlSelectionClientBase,
                             public CSPSwdlDevCtrlClientBase,
                             public CSwdlVersionEventClient,
                             public CSwdlFlashEventClient,
                             public CSwdlTimerListener {
public:
    CSWDLDevCtrlProgress();
    virtual ~CSWDLDevCtrlProgress();
    virtual void v3();
    virtual void v10();
    virtual void v11();
    virtual void onPopupEvent(const CSwdlPopupEvent &event);
    virtual void onVersionEvent(const CSwdlVersionEvent &event);
    virtual void onTimer(int timer);
    virtual void onPresCtrlAttribute();
    virtual void onSelectionAttribute();
    virtual void onFlashEvent(const CSwdlFlashEvent &event);

    CHBString timerName(int file) __asm__("FUN_0861d03c");

private:
    void onUserInput(const int &request, const CHBString &text, const int &answer) __asm__("FUN_0861fe80");
    int button(int i) { return m_buttons.at(i); }
    int buttonOfError(const int &error) __asm__("FUN_0861cbe4");
    void clearFlashTimers() __asm__("FUN_0861e550");
    void stopFlashTimer(const CHBString &text) __asm__("FUN_0861e518");
    void continueFlashing() __asm__("FUN_0861e494");
    void clearPendingDevices(const CHBString &device) __asm__("FUN_0861e2e4");
    void clearRequestedDevices(const CHBString &device) __asm__("FUN_0861e374");
    void clearReconnectingDevices(const CHBString &device) __asm__("FUN_0861e404");
    void updateConnectionInfo() __asm__("FUN_0861cc1c");
    int taskOfModule(const CHBString &text) __asm__("FUN_0861cd0c");
    int taskOfDevice(const CHBString &text) __asm__("FUN_0861cea0");
    void startFeedbackTimer() __asm__("FUN_0861d06c");
    void requestUserInput(const int &id, const CHBString &text, int timeout, int button, int count,
                          const CHBString &buttons) __asm__("FUN_0861d0e0");
    void onUserFeedback() __asm__("FUN_0861d1a0");
    void formatDisk(const CHBString &device) __asm__("FUN_0861d484");
    int errorOfFile(int file) __asm__("FUN_0861f86c");

    CSwdlModuleStateList m_moduleStates;
    CSwdlDownloadProgress m_progress;
    CSwdlFlashState m_flashState;
    CSwdlStringList m_buttonDevices;
    CSwdlStringList m_buttonTexts;
    CSwdlByteList m_buttons;
    CSwdlMediumList m_media;
    CSwdlMediumList m_onSdCard;
    CSwdlStringList m_reconnecting;
    CSwdlTimer m_reconnectTimer;
    CSwdlTimerMap m_flashTimers;
    CSwdlCounterMap m_timeouts;
    CSwdlTimer m_feedbackTimer;
    int m_feedbackExpired;
    int m_rebooting;
    CSwdlStringList m_requestedDevices;
    CSwdlStringList m_258;
    CHBString m_currentDevice;
    CHBString m_26c;
};

#endif
