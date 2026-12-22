#ifndef CNAVDEVICEPOSITIONINGCTRL_H
#define CNAVDEVICEPOSITIONINGCTRL_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CSNCNavPositioningClient {
public:
    CSNCNavPositioningClient();
    virtual ~CSNCNavPositioningClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

class CNavPosition {
public:
    CNavPosition();
    virtual ~CNavPosition();

    short m_heading;
    int m_8;
    int m_longitude;
    int m_latitude;
    unsigned char m_state;
    short m_quality;
};

class CWgsPosition {
public:
    CWgsPosition();
    ~CWgsPosition();

    short m_heading;
    int m_longitude;
    int m_latitude;
    unsigned char m_state;
    short m_quality;
};

class CPositionInfo {
public:
    CPositionInfo();
    CPositionInfo(const CPositionInfo &info);
    ~CPositionInfo();
    bool operator==(const CPositionInfo &other) const __asm__("FUN_081d5b3e");

    int m_quality;
    int m_longitude;
    int m_latitude;
    short m_height;
    unsigned char m_heading;
    int m_country;
    int m_state;
    int m_city;
    int m_district;
    int m_street;
    int m_crossing;
};

struct CGpsReception {
    CGpsReception();
    bool operator==(const CGpsReception &other) const __asm__("FUN_081d5a4e");

    unsigned char m_fix;
    unsigned char m_visible;
    unsigned char m_used;
    short m_accuracy;
};

struct CGpsTime {
    CGpsTime &operator=(const CGpsTime &other) __asm__("FUN_08df096c");

    int m_0[6];
};

struct CGpsStatus {
    CGpsStatus &operator=(const CGpsStatus &other) __asm__("FUN_081d5c80");

    unsigned char m_fix;
    unsigned char m_visible;
    unsigned char m_used;
    unsigned char m_hdop;
    unsigned char m_vdop;
    unsigned char m_pdop;
    CGpsTime m_time;
};

struct CGpsInfo {
    unsigned char m_fix;
    unsigned char m_visible;
    unsigned char m_used;
    unsigned char m_hdop;
    unsigned char m_vdop;
    unsigned char m_pdop;
    int m_time;
};

class CPositionText {
public:
    int serialize(CHBLogdevStream &stream) const __asm__("FUN_081b05d4");

private:
    int m_0[25];
};

struct CPositionNames {
    CPositionNames();

    int m_longitude;
    int m_latitude;
    unsigned short m_heading;
    int m_country;
    int m_state;
    int m_city;
    int m_district;
    int m_street;
    int m_crossing;
    CNavSegmentList m_segments;
};

struct CPositionDescription {
    int m_longitude;
    int m_latitude;
    unsigned short m_heading;
    int m_country;
    int m_state;
    int m_city;
    int m_district;
    int m_street;
    int m_crossing;
    CPositionText m_text;
};

struct CSNCNavPositioningMessage;

class CSNCNavPositioningProxy : public CHBRequestProxy {
public:
    CSNCNavPositioningMessage *createMessage(int id) __asm__("FUN_081d635c");
    void registerUpdate(unsigned id, CSNCNavPositioningClient *client) __asm__("FUN_081d6330");
    void unregister(CSNCNavPositioningClient *client) __asm__("FUN_081d6344");
    void release() __asm__("FUN_081d62e8");
    void searchPosition(const CMostHandle &handle, int direction) __asm__("FUN_081d6484");
    void setPosition(const CWgsPosition &position) __asm__("FUN_081d63ac");
    const unsigned &errorId() const { return m_errorId; }
    const int &errorCode() const { return m_errorCode; }
    const int &errorInfo() const { return m_errorInfo; }

    char m_20[172];
    CPositionInfo m_position;
    char m_232[4];
    CGpsInfo m_gps;
    char m_248[36];
    CPositionDescription m_description;
    CMostHandle m_handle;
    int m_searchResult[14];
    unsigned m_errorId;
    int m_errorCode;
    int m_errorInfo;
    int m_convertedPosition;
};

CSNCNavPositioningProxy *getCSNCNavPositioningProxy(const char *name) __asm__("FUN_081d62bc");

class CNavExDevicePositioning {
public:
    CNavExDevicePositioning(int instance);
    ~CNavExDevicePositioning();
    int requestPosition(CNavPosition &position) __asm__("FUN_08e24184");
    void responsePositionSearch(const CMostHandle &handle, const int &result) __asm__("FUN_08e243ac");
    void responsePositionInfo(const CNavPosition &position) __asm__("FUN_08e24328");

private:
    int m_0;
};

class CNavDevicePositioningCtrl : public CHBObject, public CMostNotificationClient, public CMostEventClient, public CSNCNavPositioningClient {
public:
    CNavDevicePositioningCtrl(int instance);
    virtual ~CNavDevicePositioningCtrl();
    virtual void onUpdate(const SNCUpdateEvent &event);
    virtual void processEvent(const CMostEvent &event);
    int onCommand(const CMostEvent &event) __asm__("FUN_081c097c");
    void onConnected() __asm__("FUN_081c0814");
    void setPosition(const CMostHandle &handle) __asm__("FUN_081c0838");
    void setSimulation(const CMostHandle &handle) __asm__("FUN_081c08c8");
    void searchPosition(const CMostHandle &handle) __asm__("FUN_081c0900");
    void convertPosition(const CMostHandle &handle) __asm__("FUN_081c0944");
    void handlePositionSet(const SNCUpdate &update) __asm__("FUN_081c0748");
    void updatePositionInfo(const SNCUpdate &update) __asm__("FUN_081c0b18");
    void updateMapMatching(const SNCUpdate &update) __asm__("FUN_081c0b3c");
    void updateTime(const SNCUpdate &update) __asm__("FUN_081c0bcc");
    void updatePosition(const SNCUpdate &update) __asm__("FUN_081c0c0c");
    void updateSensorState(const SNCUpdate &update) __asm__("FUN_081c0ce8");
    void updateGpsInfo(const SNCUpdate &update) __asm__("FUN_081c0d24");
    void updatePositionDescription(const SNCUpdate &update) __asm__("FUN_081c0dd4");
    void updateOdometer(const SNCUpdate &update) __asm__("FUN_081c0eb0");
    void handlePositionSearch(const SNCUpdate &update) __asm__("FUN_081c0eec");
    void handlePositionConversion(const SNCUpdate &update) __asm__("FUN_081c0f40");
    void handleSendMOSTError(const SNCUpdate &update) __asm__("FUN_081c0fb0");

private:
    int m_160;
    CNavigationMostFblock *m_fblock;
    CSNCNavPositioningProxy *m_proxy;
    CNavExDevicePositioning m_device;
};

#endif
