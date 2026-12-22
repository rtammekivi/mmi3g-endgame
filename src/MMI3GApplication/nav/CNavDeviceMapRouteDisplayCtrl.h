#ifndef CNAVDEVICEMAPROUTEDISPLAYCTRL_H
#define CNAVDEVICEMAPROUTEDISPLAYCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavMapRouteDisplayClient {
public:
    CSNCNavMapRouteDisplayClient();
    virtual ~CSNCNavMapRouteDisplayClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

struct CDisplayedSegments {
    CDisplayedSegments(const CDisplayedSegments &other);

    CHBLogdevStream m_segments;
    CMostHandle m_handle;
    CHBLogdevStream m_changes;
    int m_count;
    int m_mode;
    int m_state;
};

struct CSNCNavMapRouteDisplayMessage;

class CSNCNavMapRouteDisplayProxy : public CHBRequestProxy {
public:
    void registerUpdate(unsigned id, CSNCNavMapRouteDisplayClient *client) __asm__("FUN_081da6dc");
    void unregister(CSNCNavMapRouteDisplayClient *client) __asm__("FUN_081da6f0");
    void release() __asm__("FUN_081da694");
    CSNCNavMapRouteDisplayMessage *createMessage(int id) __asm__("FUN_081da708");
    void requestSegments(const CMostHandle &handle, const CNavSegmentList &from, int count, int mode, unsigned char reverse, const CChannelList &channels, unsigned char last, const CNavSegmentList &to) __asm__("FUN_081dab84");
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    char m_20[80];
    char m_changedSegments[60];
    CMostHandle m_handle;
    CHBLogdevStream m_segments;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
};

CSNCNavMapRouteDisplayProxy *getCSNCNavMapRouteDisplayProxy(const char *name) __asm__("FUN_081da668");

class CNavExDeviceMapRouteDisplay {
public:
    CNavExDeviceMapRouteDisplay(int instance);
    ~CNavExDeviceMapRouteDisplay();
    int requestSegments(const CMostHandle &handle, CNavSegmentList &from, int &count, int &mode, int &reverse, CChannelList &channels, int &last, CNavSegmentList &to) __asm__("FUN_08e24aec");
    void responseMRD_Segments(const CMostHandle &handle, unsigned char last, const CHBLogdevStream &segments) __asm__("FUN_08e247c8");
    void responseMRD_SegmentChanged(const CHBLogdevStream &segments) __asm__("FUN_08e24874");

private:
    int m_0;
};

class CNavDeviceMapRouteDisplayCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavMapRouteDisplayClient {
public:
    CNavDeviceMapRouteDisplayCtrl(int instance);
    virtual ~CNavDeviceMapRouteDisplayCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081c81c0");
    void onConnected() __asm__("FUN_081c7b64");
    void onDisconnected() __asm__("FUN_081c7bac");
    void getSegments(const CMostHandle &handle) __asm__("FUN_081c80e0");
    void updateSegmentChanged() __asm__("FUN_081c7af8");
    void handleSegments() __asm__("FUN_081c7bd8");
    void handleSendMOSTError() __asm__("FUN_081c7cb0");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavMapRouteDisplayProxy *m_proxy;
    CNavExDeviceMapRouteDisplay m_device;
};

#endif
