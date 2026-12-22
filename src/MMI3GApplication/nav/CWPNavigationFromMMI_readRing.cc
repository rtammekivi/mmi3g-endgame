/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76cf0");
extern const char textVectorError[] __asm__("s_09418488");
extern const char textDistanceTimeToWaypointResult[] __asm__("s_094184c4");
extern const char textCapabilitiesResult[] __asm__("s_094184f8");
extern const char textUnknown[] __asm__("s_09418524");

enum {
    ACR_WP_DISTANCETIMETOWAYPOINT_RESULT = 4025,
    ACR_WP_GETCAPABILITIES_RESULT = 4029
};

void CWPNavigationFromMMI::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = ringSpeicherMMI.peekData(&size, 0);
    if (ringSpeicherMMI.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            trace.info(textVectorError, auftragsnummer, auftragstyp);
            return;
        }
        switch (auftragstyp) {
        case ACR_WP_DISTANCETIMETOWAYPOINT_RESULT:
            trace.info(textDistanceTimeToWaypointResult);
            readWPDistanceTimeToWaypoint(message, client);
            break;
        case ACR_WP_GETCAPABILITIES_RESULT:
            trace.info(textCapabilitiesResult);
            readWPCapabilities(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp);
            break;
        }
    }
}
