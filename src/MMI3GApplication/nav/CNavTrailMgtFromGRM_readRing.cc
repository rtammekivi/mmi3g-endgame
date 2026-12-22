/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCNavTrailMgtImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a76b30");
extern const char textVectorError[] __asm__("s_09416d70");
extern const char textTrailStoreMetaInfoResult[] __asm__("s_09416dac");
extern const char textTrailVisibilityResult[] __asm__("s_09416ddc");
extern const char textTrailDeleteResult[] __asm__("s_09416e08");
extern const char textUnknown[] __asm__("s_09416e30");

enum {
    ACR_HRI_TRAILSTOREMETAINFO_RESULT = 4105,
    ACR_HRI_TRAILVISIBILITY_RESULT = 4107,
    ACR_HRI_TRAILDELETE_RESULT = 4109
};

void CNavTrailMgtFromGRM::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = trailRingSpeicherGRM.peekData(&size, 0);
    if (trailRingSpeicherGRM.isReadOk() && message) {
        int auftragsnummer = message->m_auftragsnummer;
        int auftragstyp = message->m_auftragstyp;
        CHBMessageAddress client;
        if (auftragsnummer && !m_auftragVector.take(client, auftragsnummer)) {
            trace.info(textVectorError, auftragsnummer, auftragstyp);
            return;
        }
        switch (auftragstyp) {
        case ACR_HRI_TRAILSTOREMETAINFO_RESULT:
            trace.info(textTrailStoreMetaInfoResult);
            readTrailStoreMetaInfo(message, client);
            break;
        case ACR_HRI_TRAILVISIBILITY_RESULT:
            trace.info(textTrailVisibilityResult);
            readTrailVisibility(message, client);
            break;
        case ACR_HRI_TRAILDELETE_RESULT:
            trace.info(textTrailDeleteResult);
            readTrailDelete(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp);
            break;
        }
    }
}
