#ifndef CENGINEERINGACCESSPRESCTRL_H
#define CENGINEERINGACCESSPRESCTRL_H

#pragma interface

#include "CHBList.h"
#include "CHBString.h"
#include "CHBTrace.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void hbBufferResize(CHBList<char> *buffer, int n, const char &fill) __asm__("FUN_0837d72c");
void hbBufferAppend(CHBList<char> *buffer, const char *text) __asm__("FUN_090790dc");
void hbBufferAppend(CHBList<char> *buffer, const char &c) __asm__("FUN_09079034");
void hbBufferAppend(CHBList<char> *buffer, const signed char &value) __asm__("FUN_0907909c");
void hbBufferAppend(CHBList<char> *buffer, const int &value) __asm__("FUN_09078fa0");
void hbBufferAppend(CHBList<char> *buffer, const CHBString &text) __asm__("FUN_09079160");
void hbBufferTerminate(CHBList<char> *buffer) __asm__("FUN_09078e58");

template <> CHBList<char>::CHBList();
template <> CHBList<char>::~CHBList();
template <> const char &CHBList<char>::operator[](int index) const __asm__("FUN_0832be04");
template <> CHBList<char> &CHBList<char>::operator=(const CHBList<char> &other) __asm__("FUN_08444368");
template <> char &CHBList<char>::operator[](int index) __asm__("FUN_0835cd80");
template <> void CHBList<char>::append(const char &value) __asm__("FUN_0832bf24");

typedef long long EngKey;

enum {
    ENG_OK = 0,
    ENG_INVALID_KEY = 2,
    ENG_TRANSACTION_FAILED = 4,
    ENG_BUSY = 9,
    ENG_NOT_AVAILABLE_YET = 10
};

enum {
    ENG_READ_INT = 0,
    ENG_WRITE_INT = 1,
    ENG_READ_BUFFER = 2,
    ENG_WRITE_BUFFER = 3,
    ENG_READ_STRING = 4,
    ENG_WRITE_STRING = 5
};

struct EngRequest {
    EngKey key;
    int type;
};

class CEngineeringAccessListener {
public:
    virtual void l0();
    virtual void l1();
    virtual void l2();
    virtual void l3();
    virtual void l4();
    virtual void l5();
    virtual void l6();
    virtual void l7();
    virtual void l8();
    virtual void l9();
    virtual void l10();
    virtual void l11();
    virtual void l12();
    virtual void l13();
    virtual void l14();
    virtual void l15();
    virtual void l16();
    virtual void l17();
    virtual void l18();
    virtual void l19();
    virtual void l20();
    virtual void l21();
    virtual void responseWriteInt(const int &count, const EngKey &key, const int &status);
    virtual void responseReadInt(const int &count, const EngKey &key, const int &value, const int &status);
    virtual void responseWriteBuffer(const int &count, const EngKey &key, const int &status);
    virtual void responseReadBuffer(const int &count, const EngKey &key, const CHBList<char> &value, const int &status);
    virtual void responseWriteString(const int &count, const EngKey &key, const int &status);
    virtual void responseReadString(const int &count, const EngKey &key, const CHBString &value, const int &status);
    virtual void responseAddNotification(const int &count, const EngKey &key, const int &status);
};

class CEngineeringPendingRequests {
public:
    CEngineeringPendingRequests();
    ~CEngineeringPendingRequests();
    void insert(const EngKey &event, const EngRequest &request) __asm__("FUN_08921e70");
    int find(const EngKey &event) __asm__("FUN_08921b6c");
    EngRequest &at(signed char index) __asm__("FUN_089219bc");
    void remove(signed char index) __asm__("FUN_089256b0");

private:
    int m_data[10];
};

class CEngineeringAccessPresCtrlBase {
public:
    CEngineeringAccessPresCtrlBase(CEngineeringAccessListener *listener);
    virtual ~CEngineeringAccessPresCtrlBase();
    virtual void unregisterNotifications();
    virtual void requestWriteInt(const EngKey &key, const int &value);
    virtual void requestReadInt(const EngKey &key);
    virtual void requestWriteBuffer(const EngKey &key, const CHBList<char> &value);
    virtual void requestReadBuffer(const EngKey &key);
    virtual void requestWriteString(const EngKey &key, const CHBString &value);
    virtual void requestReadString(const EngKey &key);
    virtual void addNotification(const EngKey &key);
    virtual void removeNotification(const EngKey &key);

protected:
    void sendInt(const EngKey &key, int &value, const int &status) __asm__("FUN_0895336c");
    void sendString(const EngKey &key, CHBString &value, const int &status) __asm__("FUN_0895346c");
    void sendInt(const EngKey &key) __asm__("FUN_089535f0");
    void sendString(const EngKey &key) __asm__("FUN_089536f4");
    void sendBuffer(const EngKey &key) __asm__("FUN_08953b5c");
    void sendBuffer(const EngKey &key, CHBList<char> &value, const int &status) __asm__("FUN_08953c94");
    void abortRequest(EngRequest request, int result) __asm__("FUN_08953db8");
    void abortBusy(const EngKey event) __asm__("FUN_08953f58");
    void abortFailed(const EngKey event) __asm__("FUN_08953fe0");
    void abortInvalidAttribute(const EngKey event) __asm__("FUN_08954068");
    void abortInvalidRequest(const EngKey event) __asm__("FUN_0895407c");

    CEngineeringAccessListener *m_listener;
    CEngineeringPendingRequests m_pending;
    EngRequest m_request;
    int m_60;
    int m_status;
    EngKey m_event;
    int m_int;
    CHBString m_string;
    CHBList<char> m_buffer;
};

#endif
