#ifndef CSNCNAVMAPROUTEDISPLAYIMPL_H
#define CSNCNAVMAPROUTEDISPLAYIMPL_H

#include "CHBMessageAddress.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"

#pragma interface

enum {
    NO_THREAD = 32767,
    MAX_SEGMENT_TYPES = 40
};

struct SMrdClient {
    int m_address;
    int m_sequence;
};

typedef int (*MrdSegmentsCallback)(const SMrdClient *client, const void *data, int size);

struct SNavCorePosition {
    int m_values[4];
};

class CNavMapArea;

class CNavPositionConverter {
public:
    CNavPositionConverter(const CNavMapArea &area);
    ~CNavPositionConverter();
    void write(SNavCorePosition *position) __asm__("FUN_08e595e4");

private:
    int m_0[5];
};

class CNavSegmentTypeList {
public:
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
};

struct SMrdSegmentsPayload {
    MrdSegmentsCallback m_callback;
    SMrdClient m_client;
    SNavCorePosition m_first;
    int m_scale;
    int m_level;
    int m_mode;
    int m_types[MAX_SEGMENT_TYPES];
    int m_typeCount;
    int m_isDetailed;
    SNavCorePosition m_second;
};

struct SMrdRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SMrdSegmentsPayload m_segments;
        int m_raw[278];
    };
};

struct SMrdSegmentChangedResult : public SNavCoreMessage {
    int m_8[8];
    int m_size;
    char m_data[1];
};

struct SMrdSegmentsMessage {
    SMrdSegmentsMessage();
    SMrdSegmentsMessage(const SMrdSegmentsMessage &other);
    ~SMrdSegmentsMessage();

    unsigned short m_funcId;
    CHBMessageAddress m_client;
    CNavDataBuffer m_data;
};

struct CMrdEvent {
    int m_0[5];
    SMrdSegmentsMessage m_message;
};

class CMrdObject {
public:
    CMrdObject();
    virtual ~CMrdObject();

private:
    int m_4[4];
};

class CSNCNavMapRouteDisplayStub {
public:
    CSNCNavMapRouteDisplayStub();
    virtual ~CSNCNavMapRouteDisplayStub();
    virtual void v2();
    virtual void v3();
    virtual void segmentChanged(const CNavDataBuffer &data) __asm__("FUN_08e5644c");
    virtual void v5();
    virtual void getSegmentsResult(const CHBMessageAddress &client, const CNavDataBuffer &data);
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void v8();
    virtual void v9();

    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

private:
    int m_4[36];
};

class CMrdRingReader {
public:
    CMrdRingReader();
    virtual ~CMrdRingReader();
    virtual void readRingSpeicher();
};

class CMrdEventReceiver {
public:
    CMrdEventReceiver();
    virtual ~CMrdEventReceiver();
    virtual void processEvent(const CMrdEvent &event);

private:
    int m_4[3];
};

class CSNCNavMapRouteDisplayImpl : public CMrdObject,
                                   public CSNCNavMapRouteDisplayStub,
                                   public CMrdRingReader,
                                   public CMrdEventReceiver {
public:
    CSNCNavMapRouteDisplayImpl();
    virtual ~CSNCNavMapRouteDisplayImpl();
    virtual void requestGetSegments(const CHBMessageAddress &client, const CNavMapArea &first, const int &scale, const int &level,
                                    const unsigned char &mode, const CNavSegmentTypeList &types, const unsigned char &isDetailed,
                                    const CNavMapArea &second) __asm__("FUN_081e6434");
    virtual void processEvent(const CMrdEvent &event) __asm__("FUN_081e5e40");
    virtual void readRingSpeicher() __asm__("FUN_081e60c0");

private:
    void setNotification(int isStopped) __asm__("FUN_081e6164");
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081e5d6c");
    void processGetSegments(const CMrdEvent &event) __asm__("FUN_081e5dfc");
    void processSegmentChanged(const CMrdEvent &event) __asm__("FUN_081e5e18");
    void readRing() __asm__("FUN_081e5fec");
    void readGetSegments(const SNavCoreMessage *message) __asm__("FUN_081e5edc");
    void readSegmentChanged(const SNavCoreMessage *message) __asm__("FUN_081e5f7c");

    int m_channel;
};

extern CNavCoreRingSpeicher mrdRingSpeicher __asm__("d_09a76518");
extern unsigned short mrdThreadId __asm__("d_09a3297c");

void registerMrdReceiver(CMrdEventReceiver *receiver) __asm__("FUN_081e5d34");
void unregisterMrdReceiver(CMrdEventReceiver *receiver) __asm__("FUN_081e5d50");
int hbThreadId() __asm__("FUN_08083014");

#endif
