#ifndef CPMAPAPPTMCCONFIG_H
#define CPMAPAPPTMCCONFIG_H

#pragma interface
#include "CHBString.h"

struct CTmcCoordinates {
    int m_longitude;
    int m_latitude;
};

class CTmcPosition {
public:
    CTmcPosition(const int &longitude, const int &latitude);
    CTmcPosition();
    CTmcPosition(const CTmcPosition &other);
    ~CTmcPosition();
    CTmcPosition &operator=(const CTmcPosition &other) __asm__("FUN_08340678");
    int operator==(const CTmcPosition &other) const __asm__("FUN_08340448");
    CHBString toString() const __asm__("FUN_08340560");

private:
    int m_longitude;
    int m_latitude;
};

class CTmcCoordinatesList {
public:
    CTmcCoordinatesList();
    ~CTmcCoordinatesList();
    CTmcCoordinatesList &operator=(const CTmcCoordinatesList &other) __asm__("FUN_080d6b68");
    const int &count() const { return m_count; }
    CTmcCoordinates &operator[](int index) __asm__("FUN_0856cea4");

private:
    int m_count;
    int m_4[5];
};

class CTmcMessage {
public:
    CTmcMessage();
    ~CTmcMessage();
    CTmcMessage &operator=(const CTmcMessage &other) __asm__("FUN_080d76f4");
    int id() const __asm__("FUN_080f6980");
    int version() const __asm__("FUN_080f6990");
    const CTmcCoordinatesList &positions() const __asm__("FUN_080f6b7a");

private:
    int m_0[38];
};

class CTmcMessageList {
public:
    CTmcMessageList();
    ~CTmcMessageList();
    CTmcMessageList &operator=(const CTmcMessageList &other) __asm__("FUN_0810e09c");
    const int &count() const { return m_count; }
    CTmcMessage &operator[](int index) __asm__("FUN_0856ce68");

private:
    int m_count;
    int m_4[40];
};

struct CTmcMessageState {
    int m_id;
    int m_4;
    int m_version;
    int m_12;
};

class CTmcMessageStateList {
public:
    CTmcMessageStateList();
    CTmcMessageStateList(const CTmcMessageStateList &other);
    ~CTmcMessageStateList();
    const int &count() const { return m_count; }
    CTmcMessageState &operator[](int index) __asm__("FUN_0856ce30");
    void append(const CTmcMessageState &state) __asm__("FUN_080d86d8");

private:
    int m_count;
    int m_4[6];
};

class CTmcResponseListener {
private:
    int m_0[4];
};

class CTmcDevCtrl {
public:
    int requestMessages(CTmcResponseListener *listener, const CTmcMessageStateList &messages) __asm__("FUN_08da4a74");

    int m_0[26];
    CTmcMessageStateList m_states;
    int m_132[14];
    int m_responseStatus;
    int m_192;
    CTmcMessageList m_messages;
};

class CNavPersistenceNotifier {
public:
    void notify(int id) __asm__("FUN_0811e570");

private:
    int m_0[5];
};

class CGMapTrafficArea {
public:
    CGMapTrafficArea();
    CGMapTrafficArea(int id, CTmcPosition position, int version);
    CGMapTrafficArea(int id, CTmcPosition first, CTmcPosition second, int version);
    ~CGMapTrafficArea();
    CGMapTrafficArea &operator=(const CGMapTrafficArea &other) __asm__("FUN_08d65c50");

    int m_0;
    int m_id;
    int m_8[4];
    int m_version;
};

class CTrafficAreaList {
public:
    const int &count() const { return m_count; }
    CGMapTrafficArea &operator[](int index) __asm__("FUN_0856cd44");
    void append(const CGMapTrafficArea &area) __asm__("FUN_0856d21c");
    void remove(int first, int last) __asm__("FUN_0856cedc");

private:
    int m_count;
    int m_4[9];
};

class CPMapAppTMCConfig {
public:
    void selectMessage(const int &id) __asm__("FUN_0856cd88");
    void requestChangedMessages() __asm__("FUN_0856cf54");
    void responseGetMessages() __asm__("FUN_0856d238");

private:
    int m_0[5];
    CNavPersistenceNotifier m_notifier;
    CTmcResponseListener m_responseListener;
    CTmcDevCtrl *m_devCtrl;
    int m_60[17];
    CTrafficAreaList m_areas;
    CGMapTrafficArea m_selectedArea;
};

#endif
