#ifndef CNAVDEVICENAVTRAILMGTCTRL_H
#define CNAVDEVICENAVTRAILMGTCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavNavTrailMgtClient {
public:
    CSNCNavNavTrailMgtClient();
    virtual ~CSNCNavNavTrailMgtClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CTrailName {
public:
    CTrailName();
    ~CTrailName();
    CTrailName &operator=(const CTrailName &other);

private:
    int m_0[2];
};

struct CTrailResult {
    CTrailResult(const CTrailResult &other);

    CMostHandle m_handle;
    int m_position;
    CNavSegmentList m_trail;
    int m_count;
    int m_total;
    int m_state;
};

struct CSNCNavNavTrailMgtMessage;

class CSNCNavNavTrailMgtProxy : public CHBRequestProxy {
public:
    void registerUpdate(unsigned id, CSNCNavNavTrailMgtClient *client) __asm__("FUN_081dd0ac");
    void unregister(CSNCNavNavTrailMgtClient *client) __asm__("FUN_081dd0c0");
    void release() __asm__("FUN_081dd064");
    CSNCNavNavTrailMgtMessage *createMessage(int id) __asm__("FUN_081dd0d8");
    void trailRecording(const CMostHandle &handle, const int &mode) __asm__("FUN_081dd12c");
    void trailList(const CMostHandle &handle, int position, int count, unsigned short fields, const CWaypointFilter &filter, const CTrailName &name, const CNavSegmentList &trail) __asm__("FUN_081dd178");
    void trailDelete(const CMostHandle &handle, const CNavSegmentList &trail, const CTrailName &name) __asm__("FUN_081dd20c");
    void trailRename(const CMostHandle &handle, const CNavSegmentList &trail, const int &mode) __asm__("FUN_081dd284");
    const int &recording() const { return m_recording; }
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    int m_20[26];
    CMostHandle m_handle;
    int m_recording;
    int m_140[5];
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
};

CSNCNavNavTrailMgtProxy *getCSNCNavNavTrailMgtProxy(const char *name) __asm__("FUN_081dd038");

class CNavExDeviceNavTrailMgt {
public:
    CNavExDeviceNavTrailMgt(int instance);
    ~CNavExDeviceNavTrailMgt();
    int requestTrailList(const CMostHandle &handle, int &position, int &count, unsigned short &fields, CWaypointFilter &filter, CTrailName &name, CNavSegmentList &trail) __asm__("FUN_08e2096c");
    int requestTrailDelete(const CMostHandle &handle, CNavSegmentList &trail, CTrailName &name) __asm__("FUN_08e20a74");
    int requestTrailRename(const CMostHandle &handle, CNavSegmentList &trail, int &mode) __asm__("FUN_08e20b40");

private:
    int m_0;
};

class CNavDeviceNavTrailMgtCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavNavTrailMgtClient {
public:
    CNavDeviceNavTrailMgtCtrl(int instance);
    virtual ~CNavDeviceNavTrailMgtCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081c5648");
    void onConnected() __asm__("FUN_081c4f04");
    void onDisconnected() __asm__("FUN_081c4f28");
    int sendResponse(CNavFblockProperty &property, const CMostHandle &handle) __asm__("FUN_081c5040");
    void sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info) __asm__("FUN_081c50f8");
    void sendMOSTParamError(const CMostHandle &handle, unsigned id) __asm__("FUN_081c5348");
    void requestWP_Recording(const CMostHandle &handle) __asm__("FUN_081c4f4c");
    void requestTrailExport(const CMostHandle &handle) __asm__("FUN_081c53b8");
    void requestTrailRename(const CMostHandle &handle) __asm__("FUN_081c542c");
    void requestTrailDelete(const CMostHandle &handle) __asm__("FUN_081c54ac");
    void requestTrailList(const CMostHandle &handle) __asm__("FUN_081c5540");
    void handleTrailList(const SNCUpdate &update) __asm__("FUN_081c4f90");
    void handleTrailDelete(const SNCUpdate &update) __asm__("FUN_081c4fbc");
    void handleTrailRename(const SNCUpdate &update) __asm__("FUN_081c4fe8");
    void handleTrailExport(const SNCUpdate &update) __asm__("FUN_081c5014");
    void handleWP_Recording(const SNCUpdate &update) __asm__("FUN_081c5074");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081c51c0");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavNavTrailMgtProxy *m_proxy;
    CNavExDeviceNavTrailMgt m_device;
};

#endif
