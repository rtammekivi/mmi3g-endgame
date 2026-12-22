#ifndef CSDTPDEVCONTROLLER_H
#define CSDTPDEVCONTROLLER_H

#pragma interface

#include "CNavDeviceCtrl.h"

class CMoipDaemonStub {
public:
    CMoipDaemonStub();
    virtual ~CMoipDaemonStub();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();

private:
    int m_4[26];
};

class CSNCSDTPClient {
public:
    CSNCSDTPClient();
    virtual ~CSNCSDTPClient();
    virtual void onUpdate(const SNCUpdateEvent &event);

private:
    int m_4[3];
};

struct CSDTPRingEvent;

class CSDTPRingListener {
public:
    CSDTPRingListener();
    virtual ~CSDTPRingListener();
    virtual void onRingData(const CSDTPRingEvent &event);
    void attach() __asm__("FUN_081b5348");
    void detach() __asm__("FUN_081b5364");

private:
    int m_4[3];
};

class CHBTimer;

struct CHBTimerEvent {
    int m_0[5];
    CHBTimer *m_timer;
};

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(const CHBTimerEvent &event);

private:
    int m_4[3];
};

class CHBTimer {
public:
    CHBTimer(CHBTimerListener *listener);
    ~CHBTimer();
    int operator==(const CHBTimer &other) const __asm__("FUN_080949b0");
    void start(int milliseconds, int repeats) __asm__("FUN_08094afc");
    void stop() __asm__("FUN_08094a38");

private:
    int m_0[4];
};

class CSDTPLogger {
public:
    CSDTPLogger(const CHBString &name, int console);
    ~CSDTPLogger();
    void error(int level, const char *fmt, ...) __asm__("FUN_08df1c64");
    void warning(int level, const char *fmt, ...) __asm__("FUN_08df1db0");
    void info(int level, const char *fmt, ...) __asm__("FUN_08df1e54");
    void debug(int level, const char *fmt, ...) __asm__("FUN_08df1efc");

private:
    int m_0[3];
};

class CACRing {
public:
    int isInit() __asm__("FUN_08e45fe0");
    int isInitAndStoreIsOk(int size) __asm__("FUN_08e46048");
    int hasData() __asm__("FUN_08e460b8");
    int storeData(const void *data, int size) __asm__("FUN_08e461f8");
    int peekData(void *data, int size, int &offset) __asm__("FUN_08e462e8");
    int store(const void *data, int size) __asm__("FUN_08e46124");
    int peek(void *data, int size, int &offset) __asm__("FUN_08e4620c");
    const void *readData(int &offset, int wait) __asm__("FUN_08e463a0");
    int releaseData() __asm__("FUN_08e462fc");
    int nextSequence() __asm__("FUN_08e46434");
    void setCallback(void (*callback)()) __asm__("FUN_08e46514");
};

struct CSDTPHeader {
    int m_sequence;
    int m_id;
};

struct CSDTPFilterRequest {
    CSDTPHeader m_header;
    unsigned short m_channel;
    int m_size;
    unsigned char m_data[128];
};

class CSNCSDTPProxy {
public:
    void registerUpdate(unsigned id, CSNCSDTPClient *client) __asm__("FUN_08e4bbc0");
    void unregister(CSNCSDTPClient *client) __asm__("FUN_08e4bbd4");
    void release() __asm__("FUN_08e4bb78");
    void setFilterGeneric(unsigned short channel, const CChannelList &filter) __asm__("FUN_08e4c16c");
    void setFilterPSI(unsigned short channel, const CChannelList &filter) __asm__("FUN_08e4c1c0");

    int m_0[25];
    int m_receiving;
    int m_configured;
    int m_configuration;
    int m_112[7];
    int m_receiveState;
    int m_configurationState;
    int m_148[2];
    int m_serviceState;
    int m_filterState;
    int m_164;
    unsigned short m_dataChannel;
    unsigned short m_serviceChannel;
    CChannelList m_services;
    int m_filterResult;
};

CSNCSDTPProxy *getSDTPProxy(const char *name) __asm__("FUN_08e4bb4c");

class CSDTPDevController : public CHBObject,
                           public CMoipDaemonStub,
                           public CSNCSDTPClient,
                           public CSDTPRingListener,
                           public CHBTimerListener {
public:
    CSDTPDevController();
    virtual ~CSDTPDevController();
    virtual void onUpdate(const SNCUpdateEvent &event) __asm__("FUN_081b5f9c");
    virtual void onRingData(const CSDTPRingEvent &event) __asm__("FUN_081b5390");
    virtual void onTimer(const CHBTimerEvent &event) __asm__("FUN_081b6454");
    virtual void checkRing() __asm__("FUN_081b623c");

private:
    void storeData(const void *data, int size, const CHBString &name) __asm__("FUN_081b5410");
    void sendSetFilterRate() __asm__("FUN_081b54f8");
    void sendSetFilterPSI() __asm__("FUN_081b5574");
    void sendSetFilterGeneric() __asm__("FUN_081b55f0");
    void sendSDTPGetDataChannel() __asm__("FUN_081b566c");
    void sendConfigState() __asm__("FUN_081b56e8");
    void sendRxState() __asm__("FUN_081b576c");
    void writeRing(const void *header, int headerSize, const CHBLogdevStream &data, const CHBString &name) __asm__("FUN_081b57e4");
    void sendData() __asm__("FUN_081b58f8");
    void requestDataChannel(const void *request) __asm__("FUN_081b53a4");
    void requestServiceMapping(const void *request) __asm__("FUN_081b53c8");
    void requestSetFilterRate(const void *request) __asm__("FUN_081b53e8");
    void requestSetFilterGeneric(const CSDTPFilterRequest *request) __asm__("FUN_081b5dec");
    void requestSetFilterPSI(const CSDTPFilterRequest *request) __asm__("FUN_081b5e60");
    void sendServiceMapping() __asm__("FUN_081b5ec4");
    void continueRing() __asm__("FUN_081b61f8");

    CSNCSDTPProxy *m_proxy;
    CHBTimer m_timer;
    int m_state;
    CSDTPLogger m_logger;
};

extern CACRing sdtpRing __asm__("d_09a75e0c");

#endif
