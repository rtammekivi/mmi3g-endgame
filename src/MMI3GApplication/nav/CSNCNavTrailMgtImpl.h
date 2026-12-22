#ifndef CSNCNAVTRAILMGTIMPL_H
#define CSNCNAVTRAILMGTIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"
#include "CNavTrailId.h"

#pragma interface

enum { MAX_TRAIL_DATA = 1024 };

struct SNavCoreTrailText {
    int m_length;
    int m_count;
    int m_text[32];
};

struct STrailRecordingPayload {
    int m_state;
};

struct STrailStorePayload {
    int m_first;
    int m_second;
    int m_count;
    SNavCoreTrailText m_trail;
    SNavCoreTrailId m_id;
    int m_length;
    char m_data[MAX_TRAIL_DATA];
};

struct STrailRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_client;
    union {
        STrailRecordingPayload m_recording;
        STrailStorePayload m_store;
    };
};

struct SGrmTrailDeletePayload {
    SNavCoreTrailId m_id;
};

struct SGrmTrailVisibilityPayload {
    SNavCoreTrailId m_id;
    int m_isVisible;
};

struct SGrmTrailStorePayload {
    SNavCoreTrailId m_id;
    int m_length;
    char m_data[1];
};

struct SGrmTrailRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_client;
    int m_sequence;
    union {
        SGrmTrailDeletePayload m_delete;
        SGrmTrailVisibilityPayload m_visibility;
        SGrmTrailStorePayload m_store;
        int m_raw[42];
    };
};

class CSNCNavTrailMgtImpl;

class CNavTrailRingReader {
public:
    CNavTrailRingReader();
    virtual ~CNavTrailRingReader();
    virtual void readRingSpeicher();
};

class CNavTrailMgtFromGRM : public CNavTrailRingReader {
public:
    CNavTrailMgtFromGRM(CSNCNavTrailMgtImpl *impl);
    virtual ~CNavTrailMgtFromGRM();
    virtual void readRingSpeicher() __asm__("FUN_081f53bc");
    void requestTrailDelete(const CHBMessageAddress &client, const CNavTrailId &id) __asm__("FUN_081f55e4");
    void requestTrailVisibility(const CHBMessageAddress &client, const CNavTrailId &id, const int &isVisible) __asm__("FUN_081f56cc");
    void requestTrailStoreMetaInfo(const CHBMessageAddress &client, const CNavTrailId &id, const CNavDataObject &data) __asm__("FUN_081f57b8");

private:
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081f5094");
    void forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                        unsigned request, const CHBString &name) __asm__("FUN_081f5518");
    void readRing() __asm__("FUN_081f5268");
    void readTrailStoreMetaInfo(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f51fc");
    void readTrailVisibility(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5190");
    void readTrailDelete(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f5124");

    CSNCNavTrailMgtImpl *m_impl;
    CNavOrderVector m_auftragVector;
    int m_ringSize;
};

class CNavTrailMgtObject {
public:
    CNavTrailMgtObject();
    virtual ~CNavTrailMgtObject();

private:
    int m_4[4];
};

class CSNCNavTrailMgtStub {
public:
    CSNCNavTrailMgtStub();
    virtual ~CSNCNavTrailMgtStub();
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
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void v15();
    virtual void v16();

    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }

private:
    int m_4[26];
};

class CSNCNavTrailMgtImpl : public CNavTrailMgtObject, public CSNCNavTrailMgtStub, public CNavTrailRingReader {
public:
    CSNCNavTrailMgtImpl();
    virtual ~CSNCNavTrailMgtImpl();
    virtual void requestRecording(const CHBMessageAddress &client, const int &state) __asm__("FUN_081f4dd4");
    virtual void requestTrailStore(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count,
                                   const CHBString &trail, const CNavDataObject &data, const CNavTrailId &id) __asm__("FUN_081f4bc8");
    virtual void requestTrailStoreMetaInfo(const CHBMessageAddress &client, const CNavTrailId &id, const CNavDataObject &data) __asm__("FUN_081f445c");
    virtual void requestTrailVisibility(const CHBMessageAddress &client, const CNavTrailId &id, const int &isVisible) __asm__("FUN_081f4484");
    virtual void requestTrailDelete(const CHBMessageAddress &client, const CNavTrailId &id) __asm__("FUN_081f44ac");
    virtual void readRingSpeicher() __asm__("FUN_081f4854");

private:
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081f44e0");
    void copyText(SNavCoreTrailText *text, const CHBString &source) __asm__("FUN_081f44c8");
    void forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                        unsigned request, const CHBString &name) __asm__("FUN_081f4ae4");
    void readNext(int isRestarted) __asm__("FUN_081f48e0");
    void readRing() __asm__("FUN_081f46f8");
    void readWPError(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f45c4");
    void readWPRecording(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f4570");
    void readWPTrailStore(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081f468c");

    CNavOrderVector m_auftragVector;
    int m_ringSize;
    CNavTrailMgtFromGRM m_fromGRM;
};

extern CNavCoreRingSpeicher trailRingSpeicher __asm__("d_09a76a88");
extern CNavCoreRingSpeicher trailRingSpeicherGRM __asm__("d_09a76afc");

#endif
