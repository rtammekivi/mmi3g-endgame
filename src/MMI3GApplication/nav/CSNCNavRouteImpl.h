#ifndef CSNCNAVROUTEIMPL_H
#define CSNCNAVROUTEIMPL_H

#include "CHBMessageAddress.h"
#include "CHBString.h"
#include "CHBTrace.h"
#include "CNavCoreRingSpeicher.h"
#include "CNavDataBuffer.h"
#include "CNavTrailId.h"

#pragma interface

enum {
    MAX_SEGMENT_TYPES = 40,
    MAX_OPTION_TYPES = 32,
    MAX_OPTION_AREAS = 8,
    MAX_OPTION_TEXT = 128
};

struct SRouteGuidanceRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_handle;
    int m_raw[401];
};

struct SRouteSegmentsPayload {
    int m_handle;
    int m_typeCount;
    int m_types[MAX_SEGMENT_TYPES];
};

struct SRouteSegmentsRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_address;
    int m_sequence;
    SRouteSegmentsPayload m_segments;
};

struct SRouteArea {
    int m_first;
    int m_second;
};

struct SRouteOptionsPayload {
    int m_address;
    int m_sequence;
    int m_handle;
    int m_mode;
    char m_text[MAX_OPTION_TEXT];
    int m_typeCount;
    int m_types[MAX_OPTION_TYPES];
    int m_areaCount;
    SRouteArea m_areas[MAX_OPTION_AREAS];
};

struct SRouteOptionsRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SRouteOptionsPayload m_options;
        int m_raw[322];
    };
};

struct SRouteErrorResult : public SNavCoreMessage {
    int m_error;
    int m_failedTyp;
    char m_text[1];
};

struct SRouteNewTripResult : public SNavCoreMessage {
    int m_handle;
};

class CNavRouteTypeList {
public:
    const unsigned char &operator[](int i) const __asm__("FUN_08085ec0");
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    unsigned char *m_data;
};

struct SNavRouteArea {
    int m_0;
    int m_first;
    int m_second;
};

class CNavRouteAreaList {
public:
    unsigned count() const __asm__("FUN_08e3cf6c");
    const SNavRouteArea &at(int i) const __asm__("FUN_08e3cf8e");
};

struct SNavTripDestination {
    SNavTripDestination();
    ~SNavTripDestination();

    unsigned char m_0;
    int m_4;
    unsigned char m_8;
    int m_12;
};

struct SNavTripInfo {
    SNavTripInfo();
    ~SNavTripInfo();

    int m_0[8];
};

class CNavTripStationList {
public:
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[275];
};

struct SNavTripStation {
    const CNavLocationObject *location() const { return &m_location; }
    int type(unsigned i) const
    {
        if (i > 255)
            i = 0;
        return m_types[i];
    }

    int m_0;
    CNavLocationObject m_location;
    int m_16[11];
    int m_kind;
    int m_typeCount;
    int m_types[256];
};

class CNavTripStations {
public:
    const SNavTripStation &at(int i) const __asm__("FUN_08e32594");
    CNavTripStations(int capacity);
    ~CNavTripStations();
    CNavTripStations &operator=(const CNavTripStations &other) __asm__("FUN_081d3a68");
    int count() const { return m_stations.count(); }

private:
    int m_0[274];
    CNavTripStationList m_stations;
};

class CNavTripDescription {
public:
    CNavTripDescription();
    ~CNavTripDescription();
    CNavTripDescription &operator=(const CNavTripDescription &other) __asm__("FUN_08e3abb0");
    int length() const { return m_length; }
    int write(CNavDataBuffer &buffer) const __asm__("FUN_08e3ad40");
    int statFlag() const { return m_statFlag; }

private:
    int m_0;
    int m_length;
    int m_statFlag;
    int m_12[11];
};

struct SRouteResult : public SNavCoreMessage {
    int m_error;
    int m_address;
    int m_sequence;
};

struct SRouteHandleResult : public SRouteResult {
    int m_handle;
};

struct SRouteInfoResult : public SRouteHandleResult {
    int m_size;
    char m_data[1];
};

struct SRouteDeleteResult : public SRouteResult {
    int m_size;
    char m_data[1];
};

struct SRouteImportResult : public SNavCoreMessage {
    int m_error;
    int m_id;
    char m_path[1];
};

struct SRouteDataRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_address;
    int m_sequence;
    int m_size;
    char m_data[1];
};

struct SRouteVisibilityPayload {
    SNavCoreTrailId m_id;
    int m_isVisible;
};

struct SRouteQueueRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    int m_address;
    int m_sequence;
    union {
        SRouteVisibilityPayload m_visibility;
        int m_raw[42];
    };
};

struct SRouteClient {
    int m_address;
    int m_sequence;
};

typedef int (*RouteDataCallback)(const SRouteClient *client, const void *data, int size);

struct SRouteHandlePayload {
    SRouteClient m_client;
    int m_handle;
};

struct SRouteCalculatePayload {
    SRouteClient m_client;
    int m_handle;
    int m_target;
};

struct SRouteNextSectionsPayload {
    SRouteClient m_client;
    int m_handle;
    int m_first;
    int m_last;
};

struct SRouteReorderPayload {
    RouteDataCallback m_callback;
    SRouteClient m_client;
    int m_handle;
    int m_mode;
    int m_useTraffic;
    int m_useTolls;
    int m_useFerries;
    int m_isRoundTrip;
    int m_count;
};

struct SRouteSectionsPayload {
    RouteDataCallback m_callback;
    SRouteClient m_client;
    int m_handle;
    int m_section;
    int m_direction;
    int m_mode;
    SNavCoreTrailId m_first;
    int m_types[MAX_SEGMENT_TYPES];
    int m_typeCount;
    SNavCoreTrailId m_last;
};

struct SRouteImportPayload {
    int m_mode;
};

struct SRouteGRMRequest {
    int m_auftragsnummer;
    int m_auftragstyp;
    union {
        SRouteHandlePayload m_handle;
        SRouteCalculatePayload m_calculate;
        SRouteNextSectionsPayload m_nextSections;
        SRouteReorderPayload m_reorder;
        SRouteSectionsPayload m_sections;
        SRouteImportPayload m_import;
        int m_raw[278];
    };
};

enum { MESSAGE_HEADER_SIZE = 8 };

struct SRouteMessage {
    SRouteMessage();
    SRouteMessage(const SRouteMessage &other);
    ~SRouteMessage();

    unsigned short m_funcId;
    CHBMessageAddress m_client;
    CNavDataBuffer m_data;
};

struct SRouteEvent {
    int m_0[5];
    SRouteMessage m_message;
};

class CNavShortList {
public:
    void append(const unsigned short &id) __asm__("FUN_08064768");

private:
    int m_0[4];
};

class CNavTripOrderBase {
public:
    virtual ~CNavTripOrderBase();
};

class CNavTripOrder : public CNavTripOrderBase {
public:
    CNavTripOrder();
    CNavTripOrder(int capacity);
    ~CNavTripOrder();

    CNavShortList m_ids;
};

class CRouteRingReader {
public:
    CRouteRingReader();
    virtual ~CRouteRingReader();
    virtual void readRingSpeicher();
};

class CSNCNavRouteImpl;

class CSNCNavRoute_NewTrip : public CRouteRingReader {
public:
    CSNCNavRoute_NewTrip(CSNCNavRouteImpl *impl);
    virtual ~CSNCNavRoute_NewTrip();
    virtual void readRingSpeicher();
    void requestRoute_NewTrip(const CHBMessageAddress &client, const CNavTripStations &stations, const int &flags,
                              const CNavTripDescription &description) __asm__("FUN_081eaf40");
    void requestRoute_TripInfo(const CHBMessageAddress &client, const unsigned short &handle) __asm__("FUN_081ea718");

private:
    void setNotification(int isStopped) __asm__("FUN_081ea790");
    void readRing() __asm__("FUN_081eae14");
    void readRoute_NewTrip(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081ead14");
    void readErrorRoute_NewTrip(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081ea660");
    void writeRoute_NewTrip() __asm__("FUN_081ea9d0");

    CSNCNavRouteImpl *m_impl;
    int m_statFlag;
    unsigned short m_handle;
    CHBMessageAddress m_client;
    CNavTripStations m_stations;
    int m_flags;
    CNavTripDescription m_description;
    int m_auftragsnummer;
    CNavOrderVector m_auftragVector;
    int m_channel;
    CNavDataBuffer m_data;
};

class CNavDeviationPlace {
public:
    CNavDeviationPlace();
    virtual ~CNavDeviationPlace();
    unsigned short m_kind;
    unsigned short m_type;
    int m_longitude;
    int m_latitude;
    CHBString m_name;
};

class CNavDeviationParameter {
public:
    CNavDeviationParameter(const CNavPayload &data);
    ~CNavDeviationParameter();
    int readKind(int *kind) __asm__("FUN_08e3e50c");
    int readDistance(int *distance) __asm__("FUN_08e3e56c");
    int readPlace(CNavDeviationPlace *place) __asm__("FUN_08e3e610");
    int readSegment(int *isForward, int *length, CNavTrailId *first) __asm__("FUN_08e3e678");
    int readSection(int *isForward, int *length, CNavTrailId *first, CNavTrailId *last) __asm__("FUN_08e3e71c");
    int readTrail(int *length, CNavTrailId *trail, int first, int last) __asm__("FUN_08e3e7d8");

private:
    int m_0[2];
};

class CNavDeviationList {
public:
    int count() const __asm__("FUN_08e3e0ac");
    const CNavPayload &at(int i) const __asm__("FUN_08e3e1f0");
};

class CNavRouteDeviation {
public:
    CNavRouteDeviation(CSNCNavRouteImpl *impl);
    void readRP_DeviationCalculate(const SRouteHandleResult *result, const CHBMessageAddress &client) __asm__("FUN_081ed908");
    void requestRP_DeviationCalculate(const CHBMessageAddress &client, const unsigned short &handle,
                                      const CNavDeviationList &parameters) __asm__("FUN_081ed9a8");

private:
    int m_0;
    CSNCNavRouteImpl *m_impl;
};

class CNavRouteGRMQueue : public CRouteRingReader {
public:
    CNavRouteGRMQueue(CSNCNavRouteImpl *impl);
    virtual ~CNavRouteGRMQueue();
    void requestGDT_Visibility(const CHBMessageAddress &client, const CNavTrailId &id, const int &isVisible) __asm__("FUN_081eb8e8");
    void requestGDT_Delete(const CHBMessageAddress &client, const CNavDataBuffer &data) __asm__("FUN_081eb9d0");

private:
    int storeDataInRingspeicher(const void *data, unsigned size) __asm__("FUN_081eb198");
    void forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                        unsigned request, const CHBString &name) __asm__("FUN_081eb818");
    void readRing() __asm__("FUN_081eb590");
    void readError(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081eb228");
    void readRI_GetRouteInfo(const SNavCoreMessage *message, const CHBMessageAddress &order) __asm__("FUN_081eb2d4");
    void readGDT_Visibility(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081eb408");
    void readGDT_Delete(const SNavCoreMessage *message, const CHBMessageAddress &order) __asm__("FUN_081eb478");

    CSNCNavRouteImpl *m_impl;
};

class CNavRouteFromICB : public CRouteRingReader {
public:
    CNavRouteFromICB(CSNCNavRouteImpl *impl);
    virtual ~CNavRouteFromICB();
    void requestRG_GuidanceMode(const unsigned char &mode) __asm__("FUN_081ebd80");

private:
    void readRing() __asm__("FUN_081ebea0");
    void readRG_GuidanceMode(const SNavCoreMessage *message) __asm__("FUN_081ebe10");
    void setNotification(int isStopped) __asm__("FUN_081ebfa4");

    CSNCNavRouteImpl *m_impl;
    int m_channel;
};

class CRouteEventReceiver {
public:
    CRouteEventReceiver();
    virtual ~CRouteEventReceiver();
    virtual void processEvent(SRouteEvent *event);
    void traceStart() __asm__("FUN_081ec10c");

private:
    int m_4[3];
};

class CNavRouteFromGRM : public CRouteRingReader, public CRouteEventReceiver {
public:
    CNavRouteFromGRM(CSNCNavRouteImpl *impl);
    virtual ~CNavRouteFromGRM();
    virtual void readRingSpeicher() __asm__("FUN_081ecc48");
    virtual void processEvent(SRouteEvent *event) __asm__("FUN_081ed110");
    void requestRI_NewRouteSectionEntered(const CHBMessageAddress &client, const unsigned short &handle) __asm__("FUN_081ec144");
    void requestRI_NextRouteSections(const CHBMessageAddress &client, const unsigned short &handle) __asm__("FUN_081ec1d0");
    void requestRP_ReorderTripDefinition(const CHBMessageAddress &client, const unsigned short &handle, const int &mode,
                                         const unsigned char &useTraffic, const unsigned char &useTolls,
                                         const unsigned char &useFerries, const unsigned char &isRoundTrip,
                                         const int &count) __asm__("FUN_081ec25c");
    void requestRP_RouteCalculate(const CHBMessageAddress &client, const unsigned short &handle,
                                  const unsigned short &target) __asm__("FUN_081ec32c");
    void requestRI_GetRouteSections(const CHBMessageAddress &client, const unsigned short &handle, const unsigned short &section,
                                    const unsigned char &direction, const CNavRouteTypeList &types, const CNavTrailId &first,
                                    const unsigned char &mode, const CNavTrailId &last) __asm__("FUN_081ecea0");
    void requestGDT_Import(const CHBMessageAddress &client) __asm__("FUN_081ed1a8");

private:
    void setNotification(int isStopped) __asm__("FUN_081eccec");
    void readRing() __asm__("FUN_081ec9f0");
    void handleRouteSections(SRouteEvent *event) __asm__("FUN_081ec420");
    void handleReorderTripDefinition(SRouteEvent *event) __asm__("FUN_081ecff4");
    void readRI_GetRouteSections(const SNavCoreMessage *message) __asm__("FUN_081ec504");
    void readRI_NewRouteSectionEntered(const SNavCoreMessage *message) __asm__("FUN_081ec5a4");
    void readRP_RouteCalculate(const SNavCoreMessage *message) __asm__("FUN_081ec60c");
    void readRI_RouteInfoChanged(const SNavCoreMessage *message) __asm__("FUN_081ec6c8");
    void readRI_RouteSectionChanged(const SNavCoreMessage *message) __asm__("FUN_081ec718");
    void readRP_DeviationCalculate(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081ec7b0");
    void readRP_DistanceTimeInfo(const SNavCoreMessage *message) __asm__("FUN_081ec7cc");
    void readRP_ReorderTripDefinition(const SNavCoreMessage *message) __asm__("FUN_081ec838");
    void readGDT_Import(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081ec91c");

    CSNCNavRouteImpl *m_impl;
};

class CNavRouteObject {
public:
    CNavRouteObject();
    virtual ~CNavRouteObject();

private:
    int m_4[4];
};

class CSNCNavRouteStub {
public:
    CSNCNavRouteStub();
    virtual ~CSNCNavRouteStub();
    virtual void v2();
    virtual void v3();
    virtual void setTripDestination(const SNavTripDestination &destination) __asm__("FUN_08e53990");
    virtual void setRouteStatus(unsigned char status) __asm__("FUN_08e53958");
    virtual void setTripInfo(const SNavTripInfo &info) __asm__("FUN_08e53928");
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
    virtual void newTripResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void deleteTripResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void startGuidanceResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void stopGuidanceResult(const CHBMessageAddress &client);
    virtual void tripInfoResult(const CHBMessageAddress &client, const unsigned short &handle, const CNavTripStations &stations,
                                const int &flags, const CNavTripDescription &description);
    virtual void deviationCalculateResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void getRouteSectionsResult(const CHBMessageAddress &client, const unsigned short &handle, const unsigned char &isLast,
                                        const CNavDataBuffer &data);
    virtual void v32();
    virtual void v33();
    virtual void reorderTripDefinitionResult(const CHBMessageAddress &client, const int &error, const CNavTripOrder &order);
    virtual void sendError(const CHBMessageAddress &client, const unsigned &request, const int &code, const int &detail);
    virtual void routeCalculateResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void v37();
    virtual void getRouteInfoResult(const CHBMessageAddress &client, const unsigned short &handle, const CNavDataBuffer &data);
    virtual void changeRouteOptionsResult(const CHBMessageAddress &client, const unsigned short &handle);
    virtual void importResult(const CHBMessageAddress &client, const int &id, const CNavText &path);
    virtual void deleteResult(const CHBMessageAddress &client, const CNavDataBuffer &data);
    virtual void v42();
    virtual void v43();
    virtual void v44();

    void reportError(const CHBMessageAddress &client, unsigned request, int code, int detail)
    {
        sendError(client, request, code, detail);
    }
    unsigned char routeStatus() const { return m_routeStatus; }

private:
    int m_4[30];
    unsigned char m_routeStatus;
    int m_128[11];
};

class CSNCNavRouteImpl : public CNavRouteObject, public CSNCNavRouteStub, public CRouteRingReader {
public:
    CSNCNavRouteImpl();
    virtual ~CSNCNavRouteImpl();
    virtual void requestRoute_NewTrip() __asm__("FUN_081e9240");
    virtual void requestRoute_DeleteTrip(const CHBMessageAddress &client, const unsigned short &handle) __asm__("FUN_081e94ec");
    virtual void requestRG_StartGuidance(const CHBMessageAddress &client, const unsigned short &handle) __asm__("FUN_081ea2a4");
    virtual void requestRG_StopGuidance(const CHBMessageAddress &client) __asm__("FUN_081ea1a0");
    virtual void r6();
    virtual void r7();
    virtual void r8();
    virtual void r9();
    virtual void r10();
    virtual void r11();
    virtual void r12();
    virtual void r13();
    virtual void r14();
    virtual void requestRoute_GetSegments(const CHBMessageAddress &client, const unsigned short &handle,
                                          const CNavRouteTypeList &types) __asm__("FUN_081e9a64");
    virtual void requestRoute_ChangeRouteOptions(const CHBMessageAddress &client, const unsigned short &handle,
                                                 const unsigned char &mode, const CHBString &text, const CNavRouteTypeList &types,
                                                 const CNavRouteAreaList &areas) __asm__("FUN_081e9fb8");
    virtual void r17();
    virtual void r18();
    virtual void r19();
    virtual void readRingSpeicher() __asm__("FUN_081e9a44");
    static int nextAuftragsnummer() __asm__("FUN_081e943c");
    int storeData(const void *message, unsigned size) __asm__("FUN_081e95b8");
    void convertId(SNavCoreTrailId *target, const CNavTrailId &id) __asm__("FUN_081e957c");
    int takeOrder(CHBMessageAddress &client, int auftragsnummer) { return m_auftragVector.take(client, auftragsnummer); }
    void appendOrder(const SNavOrder &order) { m_auftragVector.append(order); }

private:
    void setNotification(int isStopped) __asm__("FUN_081e9c28");
    void setRingNotification(int isStopped) __asm__("FUN_081e9b64");
    int sendDeleteTrip(unsigned short handle) __asm__("FUN_081e9458");
    void readRing() __asm__("FUN_081e9800");
    void readStartGuidance(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e9634");
    void readStopGuidance(const CHBMessageAddress &client) __asm__("FUN_081e9658");
    void readTripDestinationInfo(const SNavCoreMessage *message) __asm__("FUN_081e9670");
    void readChangeRouteOptions(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e96c4");
    void readError(const SNavCoreMessage *message, const CHBMessageAddress &client) __asm__("FUN_081e96e8");

    CNavOrderVector m_auftragVector;
    CSNCNavRoute_NewTrip m_newTrip;
    CNavRouteDeviation m_guidance;
    int m_channelSegments;
    int m_channelGuidance;
    int m_channelTrip;
    CNavRouteFromGRM m_fromGRM;
    CNavRouteFromICB m_fromICB;
    CNavRouteGRMQueue m_grmQueue;
};

extern CNavCoreRingSpeicher routeRingSpeicher __asm__("d_09a76690");
extern CNavCoreRingSpeicher routeRingSpeicherLitLim __asm__("d_09a76660");
extern CNavCoreRingSpeicher routeRingSpeicherSegments __asm__("d_09a76670");
extern CNavCoreRingSpeicher routeRingSpeicherICB __asm__("d_09a76680");
extern CNavCoreRingSpeicher routeRingSpeicherTrip __asm__("d_09a76650");
extern CNavCoreRingSpeicher routeRingSpeicherNewTrip __asm__("d_09a76700");

extern unsigned short routeThreadId __asm__("d_09a32988");

int hbThreadId() __asm__("FUN_08083014");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int currentNavTextEncoding() __asm__("FUN_081b089c");
void copyNavText(char *target, const CHBString &source, int size) __asm__("FUN_08e46550");

#endif
