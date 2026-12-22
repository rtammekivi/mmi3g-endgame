#ifndef CMAPPRESCTRLHELPER_H
#define CMAPPRESCTRLHELPER_H

#pragma interface

#include "CHBString.h"
#include "CSGMapAppClientBase.h"
#include "MapPresCtrlConv.h"

class CMapPosition {
public:
    CMapPosition();
    CMapPosition &operator=(const CMapPosition &other) __asm__("FUN_08d66378");

private:
    int m_longitude;
    int m_latitude;
};

struct CCenterRequest {
    CCenterRequest &operator=(const CCenterRequest &other) __asm__("FUN_0855db40");

    int m_token;
    int m_zoomType;
    CMapPosition m_position;
    unsigned char m_animated;
};

class CCenterRequestList {
public:
    CCenterRequestList();
    ~CCenterRequestList();
    int count() const { return m_count; }
    CCenterRequest &at(int i) __asm__("FUN_0855cf78");
    CCenterRequest &first() { return at(0); }
    void append(const CCenterRequest &request) __asm__("FUN_0855de74");

private:
    int m_count;
    int m_capacity;
    CCenterRequest *m_data;
    CCenterRequest m_default;
};

struct CDestinationRequest {
    CDestinationRequest(int token, int command, const CDestinationFlagList &flags, int destinationType);
    CDestinationRequest &operator=(const CDestinationRequest &other) __asm__("FUN_0855d23c");

    int m_token;
    int m_command;
    CDestinationFlagList m_flags;
    int m_destinationType;
};

class CDestinationRequestList {
public:
    CDestinationRequestList();
    ~CDestinationRequestList();
    int count() const { return m_count; }
    CDestinationRequest &at(int i) __asm__("FUN_0855cf40");
    CDestinationRequest &first() { return at(0); }
    void insert(int position, int count, const CDestinationRequest &request) __asm__("FUN_0855d2ec");
    void append(const CDestinationRequest &request) __asm__("FUN_0855d874");
    void erase(int first, int last) __asm__("FUN_0855d958");

private:
    int m_count;
    int m_capacity;
    CDestinationRequest *m_data;
    int m_default[11];
};

class CHBObject {
public:
    CHBObject();
    virtual ~CHBObject();

private:
    int m_data[4];
};

class CSGMapAppClient : public CSGMapAppClientBase {
public:
    CSGMapAppClient(const char *name);
    virtual ~CSGMapAppClient();
    int centerMap(const CMapPosition &position, unsigned char animated, int zoom, int context) __asm__("FUN_0855cb80");
    int configureFlags(const int &command, const CDestinationFlagList &flags) __asm__("FUN_0855cbcc");
};

class CMapPresCtrlHelperStub {
public:
    CMapPresCtrlHelperStub();
    virtual ~CMapPresCtrlHelperStub();
    virtual void onMessage();
    virtual void onDisconnect();
    virtual void requestCenterMap(const CMapPosition &position, const unsigned char &animated, const int &zoomType) = 0;
    virtual void requestConfigurePersonalDestinations(const int &command, const CDestinationFlagList &flags, const int &destinationType) = 0;
    virtual void responseCenterMap();
    virtual void responseConfigurePersonalDestinations(const CIntList &handles, const int &destinationType);
    int createToken() __asm__("FUN_0806fb00");
    void selectToken(int token) __asm__("FUN_0806f7f0");

private:
    int m_data[26];
};

class CMapPresCtrlHelper : public CMapPresCtrlHelperStub, public CHBObject, public CSGMapAppClient {
public:
    CMapPresCtrlHelper();
    virtual ~CMapPresCtrlHelper();
    virtual void onDisconnect();
    virtual void requestCenterMap(const CMapPosition &position, const unsigned char &animated, const int &zoomType);
    virtual void requestConfigurePersonalDestinations(const int &command, const CDestinationFlagList &flags, const int &destinationType);
    virtual void onConnect();
    virtual void onConnectionLost();
    virtual void responseMapCenter();
    virtual void responseMapConfigurePersonalDestinations(const CIntList &handles);

private:
    void startRequestCenterMap() __asm__("FUN_0855cfb0");
    void startRequestConfigurePersonalDestinations() __asm__("FUN_0855d45c");

    CCenterRequestList m_centerRequests;
    CDestinationRequestList m_destinationRequests;
    CDestinationFlagList m_flags;
};

#endif
