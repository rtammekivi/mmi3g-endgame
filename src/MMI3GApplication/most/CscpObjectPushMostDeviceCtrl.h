#ifndef CSCPOBJECTPUSHMOSTDEVICECTRL_H
#define CSCPOBJECTPUSHMOSTDEVICECTRL_H

#pragma interface

#include "CMostProperty.h"

extern const CHBTraceInfo objectPushTrace __asm__("d_09d08db4");

class CObjectPushStatusProperty : public CMostProperty {
public:
    int setStatus(int status) __asm__("FUN_09006c8c");
};

class CObjectPushDataProperty : public CMostProperty {
public:
    int setPosition(int position) __asm__("FUN_09006fa0");
};

class CObjectPushGetDataProperty : public CMostProperty {
public:
    int size() __asm__("FUN_090076dc");
    int setSize(int size) __asm__("FUN_090076f8");
    int setData(const CMostPayload &data) __asm__("FUN_09007750");
    void setError(int error) { CMostProperty::setData(error); }
};

class CObjectPushAcceptProperty : public CMostProperty {
public:
    int accept() __asm__("FUN_090079b8");
};

class CObjectPushReceiveProperty : public CMostProperty {
public:
    int setStatus(int status) __asm__("FUN_09007c38");
    int setType(int type) __asm__("FUN_09007c94");
    int setSize(int size) __asm__("FUN_09007cf0");
    int setName(const CHBString &name) __asm__("FUN_09007d48");
};

class CObjectPushFblock {
public:
    char m_0[184];
    CMostProperty sendAbort;
    char m_272[268];
    CObjectPushStatusProperty sendStatus;
    char m_628[268];
    CObjectPushDataProperty sendData;
    char m_984[380];
    CMostProperty createObject;
    char m_1452[432];
    CMostProperty receiveAbort;
    char m_1972[268];
    CObjectPushGetDataProperty receiveGetData;
    char m_2328[380];
    CObjectPushAcceptProperty receiveAccept;
    char m_2796[288];
    CObjectPushReceiveProperty receiveStatus;
};

class CscpobjectpushserviceProxy {
public:
    int SendAbort(const CtemicMostHandle &handle) __asm__("FUN_0922f024");
    int SendData(const CtemicMostHandle &handle) __asm__("FUN_0922f054");
    int CreateObject(const CtemicMostHandle &handle) __asm__("FUN_0922f084");
    int ReceiveAbort(const CtemicMostHandle &handle) __asm__("FUN_0922f0b4");
    int ReceiveGetData(const CtemicMostHandle &handle, int size) __asm__("FUN_0922f18c");
    int ReceiveAccept(const CtemicMostHandle &handle, int accept) __asm__("FUN_0922f2a0");
};

class CscpObjectPushMostDeviceCtrl {
public:
    int onActivate() __asm__("FUN_089d9014");
    int onCommand(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d97dc");
    void onReceiveStatus(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d9150");
    void onSendStatus(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d91d8");
    void onSendAbort(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d92a0");
    void onSendData(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d9378");
    void onSendCreateObject(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d945c");
    void onReceiveAbort(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d9534");
    void onReceiveGetData(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d960c");
    void onReceiveAccept(CscpobjectpushserviceProxy *api, const CMostMessage &msg) __asm__("FUN_089d96f4");
    int RespReceiveAbort(int result, CHBDeviceInfoData *info) __asm__("FUN_089d99fc");
    int RespReceiveGetData(int result, CHBDeviceInfoData *info, const void *data, int size, int remaining) __asm__("FUN_089d9a94");
    int RespReceiveAccept(int result, CHBDeviceInfoData *info) __asm__("FUN_089d9b74");
    int EvntReceiveStatus(int result, int info, int status, int type, int size, CHBString &name) __asm__("FUN_089d9c48");

private:
    char m_0[36];
    CObjectPushFblock *m_fblock;
};

#endif
