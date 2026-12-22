/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CNavTrackpointC1Ev=0x08e310a8 _ZN14CNavTrackpointD1Ev=0x08e310dc _ZN18CNavTrackpointTextC1Ev=0x08e3a9fc _ZN18CNavTrackpointTextD1Ev=0x08e3aab0 _ZN18CNavTrackpointListC1Ei=0x08e301c4 _ZN18CNavTrackpointListD1Ev=0x08e30654 */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceWPError __asm__("d_09a76b88");
extern const CHBTraceInfo traceWPTrackpointNavigationDataGet __asm__("d_09a76c00");
extern const CHBTraceInfo traceWPTrackpointDataGet __asm__("d_09a76c0c");
extern const CHBTraceInfo traceWPTrackpointLatest __asm__("d_09a76ba0");
extern const CHBTraceInfo traceWPWayPointCreate __asm__("d_09a76bf4");

enum { MAX_TRACKPOINTS = 32 };

void CSNCWPNavigationImpl::readWPTrackpointNavigationDataGet(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceWPTrackpointNavigationDataGet);
    const SWPTrackpointListResult *result = (const SWPTrackpointListResult *)message;
    int state = result->m_state;
    int count = result->m_count;
    if (count > MAX_TRACKPOINTS)
        count = MAX_TRACKPOINTS;
    CNavTrackpointList trackpoints(count);
    for (int i = 0; i < count; ++i) {
        const SWPTrackpoint &source = result->m_trackpoints[i];
        int id = source.m_id;
        int longitude = source.m_longitude;
        int latitude = source.m_latitude;
        int altitude = source.m_altitude;
        int time = source.m_time;
        unsigned short kind = source.m_kind;
        int flags = source.m_flags;
        trackpoints[i].set(id, longitude, latitude, altitude, time, kind, flags);
    }
    trackpointNavigationDataGetResult(client, state, trackpoints);
}

void CSNCWPNavigationImpl::readWPTrackpointDataGet(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceWPTrackpointDataGet);
    const SWPTrackpointListResult *result = (const SWPTrackpointListResult *)message;
    unsigned char state = result->m_state;
    int count = result->m_count;
    if (count > MAX_TRACKPOINTS)
        count = MAX_TRACKPOINTS;
    CNavTrackpointList trackpoints(count);
    for (int i = 0; i < count; ++i) {
        const SWPTrackpoint &source = result->m_trackpoints[i];
        int id = source.m_id;
        int longitude = source.m_longitude;
        int latitude = source.m_latitude;
        int altitude = source.m_altitude;
        int time = source.m_time;
        unsigned short kind = source.m_kind;
        int flags = source.m_flags;
        trackpoints[i].set(id, longitude, latitude, altitude, time, kind, flags);
    }
    trackpointDataGetResult(client, state, trackpoints);
}

void CSNCWPNavigationImpl::readWPTrackpointLatest(const SNavCoreMessage *message)
{
    CHBTrace trace(&traceWPTrackpointLatest);
    const SWPTrackpointResult *result = (const SWPTrackpointResult *)message;
    CNavTrackpoint trackpoint;
    const SWPTrackpoint &source = result->m_trackpoint;
    int id = source.m_id;
    int longitude = source.m_longitude;
    int latitude = source.m_latitude;
    int altitude = source.m_altitude;
    int time = source.m_time;
    unsigned short kind = source.m_kind;
    int flags = source.m_flags;
    trackpoint.set(id, longitude, latitude, altitude, time, kind, flags);
    CNavTrackpointText text;
    trackpoint.convert(text);
    setTrackpointLatest(text);
}

void CSNCWPNavigationImpl::readWPWayPointCreate(const SNavCoreMessage *message, const CHBMessageAddress &client)
{
    CHBTrace trace(&traceWPWayPointCreate);
    const SWPTrackpointResult *result = (const SWPTrackpointResult *)message;
    CNavTrackpoint trackpoint;
    const SWPTrackpoint &source = result->m_trackpoint;
    int id = source.m_id;
    int longitude = source.m_longitude;
    int latitude = source.m_latitude;
    int altitude = source.m_altitude;
    int time = source.m_time;
    unsigned short kind = source.m_kind;
    int flags = source.m_flags;
    trackpoint.set(id, longitude, latitude, altitude, time, kind, flags);
    CNavTrackpointText text;
    trackpoint.convert(text);
    wayPointCreateResult(client, text);
}
