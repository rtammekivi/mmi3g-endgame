/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCWPNavigationImpl.h"

enum {
    ACR_WP_TRACKPOINTDATAGET = 4000,
    ACR_WP_WAYPOINTCREATE = 4002,
    ACR_WP_TRACKPOINTDATACLEAN = 4004,
    ACR_WP_TRACKPOINTNAVIGATIONDATAGET = 4006,
    ACR_WP_TRACKPOINTSETOPERATINGMODE = 4034,
    ACR_WP_TRACKPOINTMEMORYUTILIZATION = 4036,
    ACR_WP_WAYPOINTCLEANATTRIBUTE = 4042
};

enum {
    REQUEST_TRACKPOINT_DATA_GET = 0x80000000,
    REQUEST_WAY_POINT_CREATE = 0x80000001,
    REQUEST_TRACKPOINT_DATA_CLEAN = 0x80000002,
    REQUEST_TRACKPOINT_SET_OPERATING_MODE = 0x80000003,
    REQUEST_TRACKPOINT_MEMORY_UTILIZATION = 0x80000004,
    REQUEST_WAY_POINT_CLEAN_ATTRIBUTE = 0x80000005,
    REQUEST_TRACKPOINT_NAVIGATION_DATA_GET = 0x80000006
};

extern const CHBTraceInfo traceTrackpointMemoryUtilization __asm__("d_09a76c54");
extern const char textTrackpointMemoryUtilization[] __asm__("s_09417798");

void CSNCWPNavigationImpl::requestTrackpointMemoryUtilization(const CHBMessageAddress &client, const int &first)
{
    CHBTrace trace(&traceTrackpointMemoryUtilization);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_TRACKPOINTMEMORYUTILIZATION;
    message.m_client = client.m_address;
    message.m_simple.m_first = first;
    unsigned size = messageSize(&message, message.m_simple);
    CHBString name(textTrackpointMemoryUtilization);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRACKPOINT_MEMORY_UTILIZATION, name);
}

extern const CHBTraceInfo traceTrackpointNavigationDataGet __asm__("d_09a76c48");
extern const char textTrackpointNavigationDataGet[] __asm__("s_0941775c");

void CSNCWPNavigationImpl::requestTrackpointNavigationDataGet(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const int &kind, const CHBString &trail)
{
    CHBTrace trace(&traceTrackpointNavigationDataGet);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_TRACKPOINTNAVIGATIONDATAGET;
    message.m_client = client.m_address;
    message.m_navigationData.m_first = first;
    message.m_navigationData.m_second = second;
    message.m_navigationData.m_count = count;
    message.m_navigationData.m_kind = kind;
    copyText(&message.m_navigationData.m_trail, trail);
    unsigned size = messageSize(&message, message.m_navigationData);
    CHBString name(textTrackpointNavigationDataGet);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRACKPOINT_NAVIGATION_DATA_GET, name);
}

extern const CHBTraceInfo traceWayPointCleanAttribute __asm__("d_09a76c60");
extern const char textWayPointCleanAttribute[] __asm__("s_0941777c");

void CSNCWPNavigationImpl::requestWayPointCleanAttribute(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &attribute)
{
    CHBTrace trace(&traceWayPointCleanAttribute);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_WAYPOINTCLEANATTRIBUTE;
    message.m_client = client.m_address;
    message.m_mode.m_first = first;
    message.m_mode.m_second = second;
    message.m_mode.m_mode = attribute;
    unsigned size = messageSize(&message, message.m_mode);
    CHBString name(textWayPointCleanAttribute);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_WAY_POINT_CLEAN_ATTRIBUTE, name);
}

extern const CHBTraceInfo traceTrackpointSetOperatingMode __asm__("d_09a76c6c");
extern const char textTrackpointSetOperatingMode[] __asm__("s_094177b8");

void CSNCWPNavigationImpl::requestTrackpointSetOperatingMode(const CHBMessageAddress &client, const int &first, const int &second, const int &mode)
{
    CHBTrace trace(&traceTrackpointSetOperatingMode);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_TRACKPOINTSETOPERATINGMODE;
    message.m_client = client.m_address;
    message.m_mode.m_first = first;
    message.m_mode.m_second = second;
    message.m_mode.m_mode = mode;
    unsigned size = messageSize(&message, message.m_mode);
    CHBString name(textTrackpointSetOperatingMode);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRACKPOINT_SET_OPERATING_MODE, name);
}

extern const CHBTraceInfo traceTrackpointDataClean __asm__("d_09a76c78");
extern const char textTrackpointDataClean[] __asm__("s_094177d8");

void CSNCWPNavigationImpl::requestTrackpointDataClean(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const CHBString &trail)
{
    CHBTrace trace(&traceTrackpointDataClean);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_TRACKPOINTDATACLEAN;
    message.m_client = client.m_address;
    message.m_data.m_first = first;
    message.m_data.m_second = second;
    message.m_data.m_count = count;
    copyText(&message.m_data.m_trail, trail);
    unsigned size = messageSize(&message, message.m_data);
    CHBString name(textTrackpointDataClean);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRACKPOINT_DATA_CLEAN, name);
}

extern const CHBTraceInfo traceTrackpointDataGet __asm__("d_09a76c90");
extern const char textTrackpointDataGet[] __asm__("s_09417804");

void CSNCWPNavigationImpl::requestTrackpointDataGet(const CHBMessageAddress &client, const int &first, const int &second, const unsigned short &count, const CHBString &trail)
{
    CHBTrace trace(&traceTrackpointDataGet);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_TRACKPOINTDATAGET;
    message.m_client = client.m_address;
    message.m_data.m_first = first;
    message.m_data.m_second = second;
    message.m_data.m_count = count;
    copyText(&message.m_data.m_trail, trail);
    unsigned size = messageSize(&message, message.m_data);
    CHBString name(textTrackpointDataGet);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRACKPOINT_DATA_GET, name);
}

extern const CHBTraceInfo traceWayPointCreate __asm__("d_09a76c84");
extern const char textWayPointCreate[] __asm__("s_094177f0");

void CSNCWPNavigationImpl::requestWayPointCreate(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceWayPointCreate);
    SWPRequest message;
    int auftragsnummer = ringSpeicher.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_WAYPOINTCREATE;
    message.m_client = client.m_address;
    message.m_simple.m_first = 0;
    unsigned size = messageSize(&message, message.m_simple);
    CHBString name(textWayPointCreate);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_WAY_POINT_CREATE, name);
}
