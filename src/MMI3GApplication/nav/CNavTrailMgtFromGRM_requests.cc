/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN11CNavTrailIdC1ERKS_=0x08e59574 _ZN11CNavTrailIdD1Ev=0x08e59598 */
#include "CSNCNavTrailMgtImpl.h"

extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76b3c");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76b48");
extern const CHBTraceInfo traceTrailDelete __asm__("d_09a76b54");
extern const CHBTraceInfo traceTrailVisibility __asm__("d_09a76b60");
extern const char textProgrammingError[] __asm__("s_09416d30");
extern const char textFile[] __asm__("s_09416d18");
extern const char textFull[] __asm__("s_09416e6c");
extern const char textTrailDelete[] __asm__("s_09416e88");
extern const char textTrailVisibility[] __asm__("s_09416e98");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum {
    ACR_HRI_TRAILVISIBILITY = 4106,
    ACR_HRI_TRAILDELETE = 4108
};

enum {
    REQUEST_TRAILVISIBILITY = 0x80000003,
    REQUEST_TRAILDELETE = 0x80000004
};

enum { ERROR_BUSY = 6 };

int CNavTrailMgtFromGRM::storeDataInRingspeicher(const void *data, unsigned size)
{
    int isStored = 0;
    if (trailRingSpeicherGRM.isInitAndStoreIsOk(0)) {
        if (trailRingSpeicherGRM.storeData(data, size)) {
            CHBTrace trace(&traceStoreDataInRingspeicher);
            trace.info(textProgrammingError);
            hbAssertFailed(199, textFile);
        } else {
            isStored = 1;
        }
    }
    return isStored;
}

void CNavTrailMgtFromGRM::forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                                         unsigned request, const CHBString &name)
{
    if (name.size() != -1) {
        if (storeDataInRingspeicher(message, size)) {
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
        } else {
            CHBTrace trace(&traceForwardRequest);
            trace.info(textFull, name.c_str());
            m_impl->reportError(client, request, ERROR_BUSY, 1);
        }
    }
}

void CNavTrailMgtFromGRM::requestTrailDelete(const CHBMessageAddress &client, const CNavTrailId &id)
{
    CHBTrace trace(&traceTrailDelete);
    SGrmTrailRequest message;
    int auftragsnummer = trailRingSpeicherGRM.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_HRI_TRAILDELETE;
    message.m_client = client.m_address;
    message.m_sequence = client.m_sequence;
    CNavTrailId trailId(id);
    trailId.convert(&message.m_delete.m_id);
    unsigned size = messageSize(&message, message.m_delete);
    CHBString name(textTrailDelete);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRAILDELETE, name);
}

void CNavTrailMgtFromGRM::requestTrailVisibility(const CHBMessageAddress &client, const CNavTrailId &id, const int &isVisible)
{
    CHBTrace trace(&traceTrailVisibility);
    SGrmTrailRequest message;
    int auftragsnummer = trailRingSpeicherGRM.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_HRI_TRAILVISIBILITY;
    message.m_client = client.m_address;
    message.m_sequence = client.m_sequence;
    CNavTrailId trailId(id);
    trailId.convert(&message.m_visibility.m_id);
    message.m_visibility.m_isVisible = isVisible;
    unsigned size = messageSize(&message, message.m_visibility);
    CHBString name(textTrailVisibility);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_TRAILVISIBILITY, name);
}
