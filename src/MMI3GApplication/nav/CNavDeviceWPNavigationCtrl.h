#ifndef CNAVDEVICEWPNAVIGATIONCTRL_H
#define CNAVDEVICEWPNAVIGATIONCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavWPNavigationClient {
public:
    CSNCNavWPNavigationClient();
    virtual ~CSNCNavWPNavigationClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CWaypointImport {
public:
    CWaypointImport(const CWaypointImport &import);
    ~CWaypointImport();

    unsigned short m_session;
    short m_imported;
    short m_rejected;
    short m_total;
    unsigned char m_state;
};

class CWaypointDescription {
public:
    CWaypointDescription();
    ~CWaypointDescription();

private:
    int m_0[13];
};

class CWaypointPosition {
public:
    virtual ~CWaypointPosition();
    CWaypointPosition &operator=(const CWaypointPosition &other)
    {
        m_longitude = other.m_longitude;
        m_latitude = other.m_latitude;
        m_altitude = other.m_altitude;
        m_course = other.m_course;
        m_speed = other.m_speed;
        m_date = other.m_date;
        m_time = other.m_time;
        return *this;
    }

private:
    int m_longitude;
    int m_latitude;
    int m_altitude;
    int m_course;
    int m_speed;
    unsigned short m_date;
    int m_time;
};

struct CWaypointEntry {
    CWaypointEntry &operator=(const CWaypointEntry &other) __asm__("FUN_081de790");

    CHBString m_name;
    CWaypointPosition m_position;
};

struct CWaypointGuidance {
    CWaypointGuidance();

    unsigned short m_distance;
    unsigned short m_direction;
    unsigned short m_time;
    unsigned short m_speed;
    unsigned char m_state;
};

void copyWaypoints(CWaypointPosition *destination, const CWaypointPosition *source, int count) __asm__("FUN_081df71c");

struct CSNCNavWPNavigationMessage;

class CSNCNavWPNavigationProxy : public CHBRequestProxy {
public:
    void registerUpdate(unsigned id, CSNCNavWPNavigationClient *client) __asm__("FUN_081decfc");
    void unregister(CSNCNavWPNavigationClient *client) __asm__("FUN_081ded10");
    void release() __asm__("FUN_081decb4");
    CSNCNavWPNavigationMessage *createMessage(int id) __asm__("FUN_081ded28");
    void waypointDetail(const CMostHandle &handle, const unsigned &type, int id, int index) __asm__("FUN_081dee98");
    void waypointDelete(const CMostHandle &handle, int id) __asm__("FUN_081deef8");
    void waypointRename(const CMostHandle &handle, int position, int count, unsigned short fields) __asm__("FUN_081def48");
    void guidanceStatus(unsigned short status) __asm__("FUN_081df020");
    void guidanceTrack(unsigned short track) __asm__("FUN_081df058");
    void waypointImport(const CMostHandle &handle, unsigned short session, int source) __asm__("FUN_081df090");
    void waypointImportCancel(const CMostHandle &handle, unsigned short session) __asm__("FUN_081df0ec");
    void waypointExport(const CMostHandle &handle, unsigned short session, unsigned short count) __asm__("FUN_081df1a8");
    void waypointList(const CMostHandle &handle, int position, int count, unsigned short fields, const CWaypointFilter &filter) __asm__("FUN_081ded7c");
    void waypointSearch(const CMostHandle &handle, int position, int count, unsigned short fields, const CWaypointFilter &filter) __asm__("FUN_081dee28");
    void waypointStore(const CMostHandle &handle, int position, int id, unsigned short fields, const unsigned &type, const CWaypointFilter &filter) __asm__("FUN_081defa4");
    void destination(const CMostHandle &handle, unsigned short session, const CSelectionCriteria &criteria) __asm__("FUN_081df13c");
    const int &searchResult() const { return m_searchResult; }
    const int &detailIndex() const { return m_detailIndex; }
    const int &detailId() const { return m_detailId; }
    const unsigned char &detailType() const { return m_detailType; }
    const unsigned short &detailDistance() const { return m_detailDistance; }
    const unsigned short &detailDirection() const { return m_detailDirection; }
    const unsigned short &detailTime() const { return m_detailTime; }
    const unsigned short &exportSession() const { return m_exportSession; }
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    int m_20[114];
    CMostHandle m_handle;
    unsigned char m_listState;
    int m_list[291];
    int m_searchResult;
    int m_1660;
    int m_detailIndex;
    int m_detailId;
    unsigned char m_detailType;
    unsigned short m_detailDistance;
    unsigned short m_detailDirection;
    unsigned short m_detailTime;
    int m_1680[287];
    CWaypointImport m_import;
    int m_2840;
    unsigned short m_2844;
    unsigned short m_exportSession;
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
};

CSNCNavWPNavigationProxy *getCSNCNavWPNavigationProxy(const char *name) __asm__("FUN_081dec88");

class CNavExDeviceWPNavigation {
public:
    CNavExDeviceWPNavigation(int instance);
    ~CNavExDeviceWPNavigation();
    int requestWaypointStore(const CMostHandle &handle, int &position, int &id, unsigned short &fields, int &type, CWaypointFilter &filter) __asm__("FUN_08e1fb10");
    int requestDestination(const CMostHandle &handle, unsigned short &session, CSelectionCriteria &criteria) __asm__("FUN_08e1fdc8");
    void responseWaypointList(const CMostHandle &handle, unsigned char state, const int &list) __asm__("FUN_08e1fe94");
    void updateDestination(const CMostHandle &handle, const CSelectionCriteria &destination) __asm__("FUN_08e20218");
    void updateDescription(const CMostHandle &handle, const CHBString &name, const CWaypointDescription &description) __asm__("FUN_08e2037c");

private:
    int m_0;
};

class CNavDeviceWPNavigationCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavWPNavigationClient {
public:
    CNavDeviceWPNavigationCtrl(int instance);
    virtual ~CNavDeviceWPNavigationCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    void onCommand(const CMostEvent &event) __asm__("FUN_081c71f0");
    void onConnected() __asm__("FUN_081c5d98");
    void onDisconnected() __asm__("FUN_081c5dbc");
    void sendResponse(CNavFblockProperty &property, const CMostHandle &handle) __asm__("FUN_081c663c");
    void sendMOSTError(const CMostHandle &handle, unsigned id, int code, int info) __asm__("FUN_081c69f4");
    void sendMOSTParamError(const CMostHandle &handle, unsigned id) __asm__("FUN_081c6e9c");
    void requestWaypointCount(const CMostHandle &handle) __asm__("FUN_081c5de0");
    void requestWaypointImportCancel(const CMostHandle &handle) __asm__("FUN_081c5df8");
    void requestWaypointExport(const CMostHandle &handle) __asm__("FUN_081c5e60");
    void requestWaypointExportCancel(const CMostHandle &handle) __asm__("FUN_081c5e9c");
    void requestWaypointGuidance(const CMostHandle &handle) __asm__("FUN_081c5f04");
    void requestWaypointImport(const CMostHandle &handle) __asm__("FUN_081c5f58");
    void requestWaypointRename(const CMostHandle &handle) __asm__("FUN_081c5f94");
    void setWaypointTrack(const CMostHandle &handle) __asm__("FUN_081c5fe8");
    void setWaypointPosition(const CMostHandle &handle) __asm__("FUN_081c601c");
    void requestDestination(const CMostHandle &handle) __asm__("FUN_081c6f0c");
    void requestWaypointStore(const CMostHandle &handle) __asm__("FUN_081c6f90");
    void requestWaypointSearch(const CMostHandle &handle) __asm__("FUN_081c7060");
    void requestWaypointList(const CMostHandle &handle) __asm__("FUN_081c7128");
    void updateDestination(const SNCUpdate &update) __asm__("FUN_081c5be0");
    void updateWaypointPosition(const SNCUpdate &update) __asm__("FUN_081c6050");
    void updateWaypointTrack(const SNCUpdate &update) __asm__("FUN_081c60f0");
    void handleWaypointList(const SNCUpdate &update) __asm__("FUN_081c6190");
    void handleWaypointRename(const SNCUpdate &update) __asm__("FUN_081c61c8");
    void handleWaypointCount(const SNCUpdate &update) __asm__("FUN_081c6200");
    void updateWaypointGuidance(const SNCUpdate &update) __asm__("FUN_081c6230");
    void updateWaypointStatus(const SNCUpdate &update) __asm__("FUN_081c62a0");
    void updateNextWaypoint(const SNCUpdate &update) __asm__("FUN_081c6304");
    void updateWaypointCompass(const SNCUpdate &update) __asm__("FUN_081c6384");
    void updateWaypointArrival(const SNCUpdate &update) __asm__("FUN_081c6404");
    void updateWaypointSpeed(const SNCUpdate &update) __asm__("FUN_081c647c");
    void updateWaypointAltitude(const SNCUpdate &update) __asm__("FUN_081c64f4");
    void updateWaypointDescription(const SNCUpdate &update) __asm__("FUN_081c6564");
    void updateWaypointFlags(const SNCUpdate &update) __asm__("FUN_081c65d0");
    void handleWaypointDelete(const SNCUpdate &update) __asm__("FUN_081c6678");
    void handleWaypointStore(const SNCUpdate &update) __asm__("FUN_081c66a4");
    void handleWaypointDetail(const SNCUpdate &update) __asm__("FUN_081c66f8");
    void handleWaypointSearch(const SNCUpdate &update) __asm__("FUN_081c67b4");
    void handleWaypointExportCancel(const SNCUpdate &update) __asm__("FUN_081c6808");
    void handleWaypointImportCancel(const SNCUpdate &update) __asm__("FUN_081c6834");
    void handleWaypointImport(const SNCUpdate &update) __asm__("FUN_081c68c4");
    void handleWaypointExport(const SNCUpdate &update) __asm__("FUN_081c699c");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081c6b0c");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavWPNavigationProxy *m_proxy;
    CNavExDeviceWPNavigation m_device;
};

#endif
