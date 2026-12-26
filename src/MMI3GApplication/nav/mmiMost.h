#ifndef MMIMOST_H
#define MMIMOST_H

#ifdef __cplusplus
#include "CTmcTrackLocationTables.h"
#include "tmcTrace.h"
#else
typedef struct STmcPosition {
    int m_x;
    int m_y;
    int m_area;
} STmcPosition;

typedef struct CTmcTraceLevel {
    int m_0[4];
} CTmcTraceLevel;

extern const STmcPosition tmcNoPosition __asm__("d_0943586c");
void navTrace(CTmcTraceLevel *level, const char *format, ...) __asm__("FUN_08e832b0");
#endif

typedef struct SMostLocationEntry {
    char m_text[128];
    int m_kind;
    int m_value;
} SMostLocationEntry;

typedef struct SMostLocation {
    SMostLocationEntry m_entries[8];
    int m_1088;
    int m_1092;
} SMostLocation;

typedef struct SMostGuidance {
    int m_type;
    int m_amount;
    int m_values[32];
    int m_136;
    int m_serial;
} SMostGuidance;

typedef struct SMostTarget {
    SMostLocation m_location;
    SMostGuidance m_guidance;
} SMostTarget;

typedef struct SMostDestination {
    STmcPosition m_position;
    STmcPosition m_roadPosition;
    STmcPosition m_firstCorner;
    STmcPosition m_secondCorner;
    short m_48;
    short m_50;
    short m_52;
    short m_54;
    char m_56[64];
    int m_120;
    short m_124;
    short m_126;
    SMostLocation m_location;
} SMostDestination;

typedef struct SMostArea {
    int m_kind;
    char m_name[32];
    STmcPosition m_first;
    STmcPosition m_second;
    int m_radius;
    int m_id;
} SMostArea;

typedef struct SMostAreas {
    SMostArea m_areas[8];
    int m_amount;
} SMostAreas;

typedef struct SMostTripEntry {
    int m_destination;
    SMostTarget m_target;
    SMostAreas m_areas;
} SMostTripEntry;

typedef struct SMostTrip {
    int m_id;
    SMostAreas m_areas;
    SMostTripEntry m_entries[30];
    int m_amount;
    int m_serial;
    int m_54320;
} SMostTrip;

typedef struct SMostMemory {
    int m_version;
    SMostTrip m_trips[8];
    int m_tripStates[8];
    int m_434628;
    int m_state;
    int m_434636;
    int m_434640;
    int m_434644;
    int m_434648;
    int m_434652;
    short m_434656;
    int m_434660;
    int m_434664;
} SMostMemory;

typedef struct SMostGlobals {
    SMostMemory *m_memory;
    unsigned m_size;
    struct SMostOwner *m_owner;
    int m_12[6];
    int m_36;
    int m_40;
    int m_44;
} SMostGlobals;

typedef struct SMostEvent {
    short m_kind;
    char m_2[20];
    short m_size;
    int m_24[3];
    int m_state;
    int m_value;
} SMostEvent;

extern SMostGlobals mostGlobals __asm__("d_09d2e5f4");
extern CTmcTraceLevel mostError __asm__("d_09d2aa88");
extern CTmcTraceLevel mostFailure __asm__("d_09d2aa78");
extern CTmcTraceLevel mostWarning __asm__("d_09d2aa68");
extern CTmcTraceLevel mostNotice __asm__("d_09d2aa58");
extern CTmcTraceLevel mostInfo __asm__("d_09d2aa48");
extern CTmcTraceLevel mostDebug __asm__("d_09d2aa38");

void mostResetMemory(SMostMemory *memory) __asm__("FUN_08ef0d8c");
SMostMemory *mostGetMemory(unsigned *size) __asm__("FUN_08ef0e44");
void mostResetTrip(SMostTrip *trip, int hasEntries) __asm__("FUN_08ef0edc");
int mostIsSameLocation(const SMostLocation *first, const SMostLocation *second) __asm__("FUN_08ef0f44");
int mostAddDestination(SMostTrip *trip, const SMostTarget *target, int id) __asm__("FUN_08ef0ffc");
int mostIsTripComplete(const SMostTrip *trip) __asm__("FUN_08ef1408");
int mostCleanTrips(SMostTrip *trip, int *unused) __asm__("FUN_08ef1468");
int mostGetProgress(SMostTrip *trip, int *serial, int *areaSerial) __asm__("FUN_08ef157c");
int mostCountEntries(const SMostLocation *location) __asm__("FUN_08ef1708");
int mostReadScreenPosition(STmcPosition *position, const SMostLocation *location) __asm__("FUN_08ef1734");
int mostReadPosition(STmcPosition *position, const SMostLocation *location, int kind) __asm__("FUN_08ef1828");
int mostReadGeoPosition(STmcPosition *position, const SMostLocation *location) __asm__("FUN_08ef191c");
int mostReadCorners(const SMostLocation *location, int *kind, STmcPosition *first, STmcPosition *second)
    __asm__("FUN_08ef194c");
const SMostLocationEntry *mostLastEntry(const SMostLocation *location, int *kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition) __asm__("FUN_08ef1c9c");
const char *mostFindEntry(const SMostLocation *location, int kind, const SMostLocationEntry **entry,
    const SMostLocationEntry **addition) __asm__("FUN_08ef2b00");

#endif
