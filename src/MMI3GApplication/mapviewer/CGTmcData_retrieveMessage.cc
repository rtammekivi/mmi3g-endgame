/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN20CGTmcStoragePositionC1Ev=0x080d4288 */
#include "CGTmcData.h"
#include "CHBString.h"
#include "CHBTrace.h"

enum CGTmcDirection {
    eEntryBefore = 1,
    ePointBefore = 2,
    ePointAfter = 4,
    eToNext = 8,
    eToPrevious = 16,
    eExitBefore = 32,
    eEntryAfter = 64,
    eExitAfter = 128
};

extern const CHBTraceInfo traceRetrieveMessage __asm__("d_09d8ad04");
extern const char s_onRoute[] __asm__("s_09a138fc");
extern const char s_offRoute[] __asm__("s_09a13904");
extern const char s_bothDirections[] __asm__("s_09a13910");
extern const char s_oneDirection[] __asm__("s_09a1391c");
extern const char s_storage[] __asm__("s_09a13924");
extern const char s_location[] __asm__("s_09a13954");
extern const char s_asPExit[] __asm__("s_09a13964");
extern const char s_pointP[] __asm__("s_09a13974");
extern const char s_pointN[] __asm__("s_09a13980");
extern const char s_toNext[] __asm__("s_09a1398c");
extern const char s_toPrevious[] __asm__("s_09a13998");
extern const char s_asPEntry[] __asm__("s_09a139a4");
extern const char s_asNExit[] __asm__("s_09a139b4");
extern const char s_asNEntry[] __asm__("s_09a139c4");
extern const char s_position[] __asm__("s_09a139d4");
extern const char s_eventCode[] __asm__("s_09a139e4");
extern const char s_client[] __asm__("s_09a139f4");

static inline int isEntryBefore(unsigned char details)
{
    return (details & eEntryBefore) != 0;
}

static inline int isPointBefore(unsigned char details)
{
    return (details & ePointBefore) != 0;
}

static inline int isPointAfter(unsigned char details)
{
    return (details & ePointAfter) != 0;
}

static inline int isToNext(unsigned char details)
{
    return (details & eToNext) != 0;
}

static inline int isToPrevious(unsigned char details)
{
    return (details & eToPrevious) != 0;
}

static inline int isExitBefore(unsigned char details)
{
    return (details & eExitBefore) != 0;
}

static inline int isEntryAfter(unsigned char details)
{
    return (details & eEntryAfter) != 0;
}

static inline int isExitAfter(unsigned char details)
{
    return (details & eExitAfter) != 0;
}

static inline int directionsOf(unsigned char details)
{
    int hasPointAfter = isPointAfter(details);
    int directions = (!isPointBefore(details) ? 0 : ePointBefore) | (!hasPointAfter ? 0 : ePointAfter) |
                     (!isToNext(details) ? 0 : eToNext) | (!isToPrevious(details) ? 0 : eToPrevious);
    int hasEntryBefore = isEntryBefore(details);
    int hasExitBefore = isExitBefore(details);
    directions |= hasEntryBefore;
    if (hasExitBefore)
        directions |= eExitBefore;
    return (unsigned char)(directions | (!isExitAfter(details) ? 0 : eExitAfter) |
                           (isEntryAfter(details) ? eEntryAfter : 0));
}

void CGTmcData::retrieveMessage(CGTmcChange change, CGTmcEvent &event) const
{
    CHBTrace trace(&traceRetrieveMessage);
    unsigned offset = change.m_storage;
    event.m_id = change.m_id;
    unsigned short country;
    unsigned short table;
    m_storage->readLocationTable(offset, country);
    m_storage->readKind(offset, table);
    m_storage->readOnRoute(offset, event.m_isOnRoute);
    m_storage->readOppositeDirection(offset, event.m_isBothDirections);
    unsigned short codes[32];
    unsigned char details[32];
    int count = m_storage->readQuantifiers(offset, 32, codes, details);
    event.m_locations.reserve(count);
    if (trace.isEnabled(64))
        trace.debug(s_storage, event.m_id, offset, country, table, event.m_isOnRoute ? s_onRoute : s_offRoute,
                    event.m_isBothDirections ? s_bothDirections : s_oneDirection);
    for (int i = 0; i < count; i++) {
        CGTmcEventLocation location;
        location.m_subType = 0;
        location.m_table = table;
        location.m_country = country;
        location.m_location = codes[i];
        trace.info(s_location, location.m_location);
        int directions = directionsOf(details[i]);
        for (int bit = 0; bit < 8; bit++) {
            if ((directions >> bit) & 1) {
                location.m_subType = 1 << bit;
                event.m_locations.append(location);
                if (trace.isEnabled(8)) {
                    switch (bit) {
                    case 0:
                        trace.info(s_asPExit);
                        break;
                    case 1:
                        trace.info(s_pointP);
                        break;
                    case 2:
                        trace.info(s_pointN);
                        break;
                    case 3:
                        trace.info(s_toNext);
                        break;
                    case 4:
                        trace.info(s_toPrevious);
                        break;
                    case 5:
                        trace.info(s_asPEntry);
                        break;
                    case 6:
                        trace.info(s_asNExit);
                        break;
                    case 7:
                        trace.info(s_asNEntry);
                        break;
                    }
                }
            }
        }
    }
    event.m_points.reserve(2);
    for (int i = 0; i < 2; i++) {
        CGTmcStoragePosition position;
        m_storage->readPosition(offset, i, position);
        event.m_points.append(CGTmcEventPoint(position.m_x, position.m_y));
        trace.info(s_position, position.m_x, position.m_y);
    }
    unsigned short events[4] = { 0, 0, 0, 0 };
    event.m_codes.reserve(4);
    if (m_storage->readUnmappedCodes(offset, events, 4)) {
        for (unsigned i = 0; i < 4; i++) {
            if (events[i]) {
                event.m_codes.append(events[i]);
                trace.info(s_eventCode, events[i]);
            }
        }
    }
    m_storage->release(offset, CHBString(s_client));
}
