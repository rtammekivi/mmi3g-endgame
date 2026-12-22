/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceNYI __asm__("d_09a76c3c");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76c30");
extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76c24");
extern const char textBusy[] __asm__("s_09417284");
extern const char textAddWaypoint[] __asm__("s_09417294");
extern const char textKillTripSegment[] __asm__("s_094172a4");
extern const char textProgrammingError[] __asm__("s_094172b8");
extern const char textFile[] __asm__("s_09417268");
extern const char textFull[] __asm__("s_09417740");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum {
    REQUEST_ADD_WAYPOINT = 0x80000009,
    REQUEST_KILL_TRIP_SEGMENT = 0x8000000a
};

enum {
    ERROR_BUSY = 6,
    ERROR_NOT_IMPLEMENTED = 65
};

void CSNCWPNavigationImpl::requestNextDistance(const unsigned short &distance)
{
    updateDistance(distance);
}

void CSNCWPNavigationImpl::requestFinalDistance(const unsigned short &distance)
{
    updateFinalDistance(distance);
}

void CSNCWPNavigationImpl::requestAddWaypoint(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceNYI);
    trace.info(textBusy, textAddWaypoint);
    reportError(client, REQUEST_ADD_WAYPOINT, ERROR_NOT_IMPLEMENTED, 0);
}

void CSNCWPNavigationImpl::requestKillTripSegment(const CHBMessageAddress &client)
{
    CHBTrace trace(&traceNYI);
    trace.info(textBusy, textKillTripSegment);
    reportError(client, REQUEST_KILL_TRIP_SEGMENT, ERROR_NOT_IMPLEMENTED, 0);
}

int CSNCWPNavigationImpl::storeDataInRingspeicher(const void *data, unsigned size)
{
    int isStored = 0;
    if (ringSpeicher.isInitAndStoreIsOk(0)) {
        CHBTrace trace(&traceStoreDataInRingspeicher);
        if (ringSpeicher.storeData(data, size)) {
            trace.info(textProgrammingError);
            hbAssertFailed(370, textFile);
        } else {
            isStored = 1;
        }
    }
    return isStored;
}

void CSNCWPNavigationImpl::forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                                          unsigned request, const CHBString &name)
{
    CHBTrace trace(&traceForwardRequest);
    if (name.size() != -1) {
        if (storeDataInRingspeicher(message, size)) {
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
        } else {
            trace.info(textFull, name.c_str());
            reportError(client, request, ERROR_BUSY, 1);
        }
    }
}
