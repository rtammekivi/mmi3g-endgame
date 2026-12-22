#ifndef CGMEDIALAUNCHERDEVCTRL_H
#define CGMEDIALAUNCHERDEVCTRL_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

class CHBTimer {
public:
    ~CHBTimer();
    void stop() __asm__("FUN_08094a38");
};

struct CUsbDeviceInfo {
    ~CUsbDeviceInfo();

    int m_type;
    int m_4[4];
    unsigned char m_20;
    int m_24;
    int m_speed;
    CHBString m_32;
};

struct CUsbDeviceInfoExtended {
    ~CUsbDeviceInfoExtended();

    int m_type;
    int m_4[4];
    unsigned char m_20;
    int m_24;
    int m_speed;
    unsigned char m_32;
    unsigned char m_33;
    unsigned char m_34;
    CHBString m_36;
    CHBString m_40;
    CHBString m_44;
    CHBString m_48;
    CHBString m_52;
    CHBString m_56;
};

struct CSdDeviceInfo {
    ~CSdDeviceInfo();

    int m_type;
    int m_4;
    int m_8;
    unsigned char m_12;
    int m_16;
    CHBString m_20;
};

struct CSdDeviceInfoExtended {
    ~CSdDeviceInfoExtended();

    int m_type;
    int m_4;
    int m_8;
    unsigned char m_12;
    int m_16;
    CHBString m_20;
    CHBString m_24;
    CHBString m_28;
    CHBString m_32;
    CHBString m_36;
    CHBString m_40;
};

struct CMediaLauncherQuery {
    int m_type;
    int m_4;
    unsigned char m_8;
    unsigned char m_9;
    unsigned char m_10;
    unsigned char m_11;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_28;
    int m_speed;
    char m_36[64];
    char m_100[64];
    char m_164[64];
    char m_228[64];
    char m_292[64];
    char m_356[20];
    unsigned char m_error;
    unsigned char m_request;
};

struct CMediaLauncherEvent {
    int m_0[5];
    CMediaLauncherQuery m_query;
};

class CSGMediaLauncherStub {
public:
    virtual ~CSGMediaLauncherStub();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void responseUsbDeviceInfo(const CUsbDeviceInfo &info);
    virtual void responseUsbDeviceInfoExtended(const CUsbDeviceInfoExtended &info);
    virtual void responseSdDeviceInfo(const CSdDeviceInfo &info);
    virtual void responseSdDeviceInfoExtended(const CSdDeviceInfoExtended &info);
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void processQuery(const CMediaLauncherEvent &event);
    virtual void slot18();

    void requestFailed(unsigned request, const int &reason) __asm__("FUN_085f80f8");

private:
    int m_4[38];
};

class CHBDevObj {
public:
    virtual ~CHBDevObj();

private:
    int m_4[4];
};

class CMediaLauncherTimerListener {
public:
    virtual ~CMediaLauncherTimerListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDeviceInsertedListener {
public:
    virtual ~CDeviceInsertedListener();
    virtual void slot2();

private:
    int m_4[3];
};

class CDeviceEjectedListener {
public:
    virtual ~CDeviceEjectedListener();
    virtual void slot2();

private:
    int m_4[2];
};

class CMediaRuleList {
public:
    ~CMediaRuleList();

private:
    int m_0[10];
};

class CGMediaLauncherDevCtrl : public CSGMediaLauncherStub,
                               public CHBDevObj,
                               public CMediaLauncherTimerListener,
                               public CDeviceInsertedListener,
                               public CDeviceEjectedListener {
public:
    virtual ~CGMediaLauncherDevCtrl();
    virtual void processQuery(const CMediaLauncherEvent &event) __asm__("FUN_085dcd64");

private:
    int m_220;
    int m_file;
    unsigned short m_thread;
    CMediaRuleList m_rules;
    CUsbDeviceInfo *m_usbDeviceInfo;
    CUsbDeviceInfoExtended *m_usbDeviceInfoExtended;
    CSdDeviceInfo *m_sdDeviceInfo;
    CSdDeviceInfoExtended *m_sdDeviceInfoExtended;
    int m_288;
    CHBTimer *m_timer;
};

#endif
