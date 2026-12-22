#ifndef CSDARSTMCEVENTBROKER_H
#define CSDARSTMCEVENTBROKER_H

#pragma interface

#include "CHBTrace.h"
#include "CTMCTunerEventBroker.h"

class CChannelList {
public:
    CChannelList(int capacity);
    ~CChannelList();
    int size() const { return m_count; }
    void insert(int index, int count, const unsigned char *values) __asm__("FUN_080669f4");
    const unsigned char &at(int index) const __asm__("FUN_08085ec0");

private:
    int m_count;
    int m_4[3];
};

const unsigned char *streamData(const CHBMessageStream &stream) __asm__("FUN_0807d964");

struct CSdarsNotification {
    unsigned m_reason;
    unsigned short m_address;
    unsigned short m_functionId;
    int m_8[2];
    int m_handle;
};

class CSdarsEvent {
public:
    int m_0[5];
    CSdarsNotification m_notification;
};

class CSdarsNumberParameter {
public:
    int value() const __asm__("FUN_0809d03c");
};

class CSdarsDataFunction : public CHBLogFuncProperty {
public:
    CSdarsDataFunction(CHBLogFuncConfig *config);

    CTmcStreamParameter m_data;
};

class CSdarsQualityFunction : public CHBLogFuncProperty {
public:
    CSdarsQualityFunction(CHBLogFuncConfig *config);

    int m_424[7];
    CSdarsNumberParameter m_quality;
};

class CSdarsConfigFunction : public CHBLogFuncProperty {
public:
    CSdarsConfigFunction(CHBLogFuncConfig *config);
    int selectAll() __asm__("FUN_081f8ddc");
    int send(unsigned opType) __asm__("FUN_08c5b6ac");
};

class CSdarsMethod {
public:
    int errorCode() __asm__("FUN_080b40c0");
    int selectResultParams(int session) __asm__("FUN_08c67a48");
    int sendAck(int session) __asm__("FUN_08c68130");
    int createSession() __asm__("FUN_08c68b04");
    void removeSession(int session) __asm__("FUN_08c68c40");
};

class CSdarsServiceMappingMethod : public CSdarsMethod {
public:
    int setSink(int session, unsigned short sink) __asm__("FUN_081f9ed0");
    int setUsi(int session, unsigned short usi) __asm__("FUN_081f9f48");
    unsigned short usi(int session) __asm__("FUN_081f9fc0");
    const CHBMessageStream &services(int session) __asm__("FUN_081fa008");
};

class CSdarsFilterPSIMethod : public CSdarsMethod {
public:
    int setSink(int session, int sink) __asm__("FUN_081f97c8");
    int setFilter(int session, const CHBMessageStream &filter) __asm__("FUN_081f9840");
};

class CSdarsFilterRateMethod : public CSdarsMethod {
public:
    int setSink(int session, int sink) __asm__("FUN_081f9260");
    int setFilter(int session, int filter) __asm__("FUN_081f92d8");
    int setRate(int session, int rate) __asm__("FUN_081f9350");
};

class CSdarsDataChannels {
public:
    int openView() __asm__("FUN_08c63c10");
    CSdarsDataFunction *function(unsigned short view) __asm__("FUN_08c643d0");
    void closeView(unsigned short view) __asm__("FUN_08c6441c");
};

class CSdarsChannelTable {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual int size();
    unsigned short tagAt(int index) __asm__("FUN_08c5dd90");
    int sinkHandle(int tag) __asm__("FUN_08c6bccc");
    int motherDataChannel(int tag) __asm__("FUN_08c6bd00");
    int isActive(int tag) __asm__("FUN_08c6bd34");
    int deviceId(int tag) __asm__("FUN_08c6bd68");
    int setActive(int tag, int active) __asm__("FUN_08c6bf90");
    int startNotificationCheck() __asm__("FUN_08c6d43a");
};

class CSDARSTunerFblock : public CHBLogDevBase {
public:
    CSDARSTunerFblock(unsigned char instanceId, CHBEventHandler *handler);
    CSdarsConfigFunction *configFunction() __asm__("FUN_081fac68");
    CSdarsFilterRateMethod *filterRateMethod() __asm__("FUN_081fac7a");
    CSdarsFilterPSIMethod *filterPSIMethod() __asm__("FUN_081fac8e");
    CSdarsServiceMappingMethod *serviceMappingMethod() __asm__("FUN_081facb6");
    CSdarsQualityFunction *qualityFunction() __asm__("FUN_081facca");
    CSdarsDataChannels *dataChannels() __asm__("FUN_081facde");

    int m_84[1855];
    CSdarsChannelTable m_channels;
};

class CSdtpData {
public:
    CSdtpData();
    ~CSdtpData();

    unsigned short m_channel;
    CHBMessageStream m_data;
};

class CSNCSDTPStub {
public:
    CSNCSDTPStub();
    virtual ~CSNCSDTPStub();
    virtual void v2();
    virtual void v3();
    virtual void updateReceiving(const int &receiving);
    virtual void updateConfiguration(const void *configuration);
    virtual void updateData(const CSdtpData &data);
    virtual void requestGetDataChannel(const int &request);
    virtual void requestServiceMapping(const unsigned short &usi);
    virtual void requestSetFilterPSI(const unsigned short &channel, const CChannelList &filter);
    virtual void requestSetFilterGeneric(const unsigned short &channel, const CChannelList &filter);
    virtual void requestSetFilterRate(const unsigned short &channel, const unsigned short &rate, const unsigned short &filter);
    virtual void responseGetDataChannel(const unsigned short &channel);
    virtual void responseServiceMapping(const unsigned short &usi, const CChannelList &services);
    virtual void responseSetFilterPSI(const int &error);
    virtual void responseSetFilterGeneric(const int &error);
    virtual void responseSetFilterRate(const int &error);
    virtual void v17();
    virtual void v18();

private:
    int m_4[39];
};

class CSDARSTmcEventBroker : public CSNCSDTPStub {
public:
    CSDARSTmcEventBroker(CSDARSTunerFblock *tuner);
    virtual ~CSDARSTmcEventBroker();
    virtual void requestGetDataChannel(const int &request) __asm__("FUN_081b7fd0");
    virtual void requestServiceMapping(const unsigned short &usi) __asm__("FUN_081b7efc");
    virtual void requestSetFilterPSI(const unsigned short &channel, const CChannelList &filter) __asm__("FUN_081b8468");
    virtual void requestSetFilterRate(const unsigned short &channel, const unsigned short &rate, const unsigned short &filter)
        __asm__("FUN_081b7d64");
    void processMotherDataChannelEvent(const CSdarsEvent &event, CHBEventHandler *handler) __asm__("FUN_081b7204");
    void activate(CSDARSTunerFblock *tuner) __asm__("FUN_081b73f0");
    void deleteNotifications() __asm__("FUN_081b7b5c");
    void setNotifications() __asm__("FUN_081b7c10");
    void processEvent(const CSdarsEvent &event) __asm__("FUN_081b837c");

private:
    int isDataFunction(unsigned short functionId) __asm__("FUN_081b73d4");
    void processServiceProvider() __asm__("FUN_081b7378");
    unsigned short findTag() __asm__("FUN_081b7434");
    void processDataChannelList() __asm__("FUN_081b7500");
    void processConfigState() __asm__("FUN_081b76e4");
    void processSignalQuality() __asm__("FUN_081b7758");
    void processFilterPSI(unsigned short session, int error) __asm__("FUN_081b77ac");
    void processFilterRate(unsigned short session, int error) __asm__("FUN_081b7824");
    void processData(unsigned short functionId) __asm__("FUN_081b789c");
    void processStatusEvent(unsigned short functionId) __asm__("FUN_081b7960");
    void openView(CSDARSTunerFblock *tuner) __asm__("FUN_081b7a90");
    void closeView(CSDARSTunerFblock *tuner) __asm__("FUN_081b7adc");
    void activateRequests() __asm__("FUN_081b7d0c");
    void processServiceMapping(unsigned short session, int error) __asm__("FUN_081b8080");
    void processErrorEvent(unsigned short functionId, unsigned short session) __asm__("FUN_081b8150");
    void processResultEvent(unsigned short functionId, unsigned short session) __asm__("FUN_081b825c");

    CHBLogger m_logger;
    CSDARSTunerFblock *m_tuner;
    int m_active;
    short m_view;
    int m_184;
    unsigned short m_sinkHandle;
    unsigned short m_tag;
    unsigned short m_lastSinkHandle;
};

#endif
