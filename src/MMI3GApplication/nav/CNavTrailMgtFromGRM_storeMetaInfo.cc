/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN11CNavTrailIdC1ERKS_=0x08e59574 _ZN11CNavTrailIdD1Ev=0x08e59598 */
#include "CNavDataQueue.h"
#include "CSNCNavTrailMgtImpl.h"

extern const CHBTraceInfo traceTrailStoreMetaInfo __asm__("d_09a76b6c");
extern const char textFull[] __asm__("s_09416e6c");
extern const char textTrailStoreMetaInfo[] __asm__("s_09416eac");

enum { ACR_HRI_TRAILSTOREMETAINFO = 4104 };
enum { REQUEST_TRAILSTOREMETAINFO = 0x80000002 };
enum { ERROR_BUSY = 6 };

void CNavTrailMgtFromGRM::requestTrailStoreMetaInfo(const CHBMessageAddress &client, const CNavTrailId &id, const CNavDataObject &data)
{
    CHBTrace trace(&traceTrailStoreMetaInfo);
    SGrmTrailRequest message;
    int auftragsnummer = trailRingSpeicherGRM.nextAuftragsnummer();
    int dataSize = data.size() + 2;
    unsigned size = message.m_store.m_data + dataSize - (char *)&message;
    CNavDataBuffer buffer(dataSize);
    int isOk = data.write(buffer);
    if (isOk) {
        SGrmTrailRequest *target = (SGrmTrailRequest *)toGRMQueue()->reserve(size);
        if (target) {
            target->m_auftragsnummer = auftragsnummer;
            target->m_auftragstyp = ACR_HRI_TRAILSTOREMETAINFO;
            target->m_client = client.m_address;
            target->m_sequence = client.m_sequence;
            CNavTrailId trailId(id);
            trailId.convert(&target->m_store.m_id);
            target->m_store.m_length = dataSize;
            int length = 0;
            isOk = buffer.read(target->m_store.m_data, dataSize, &length, 0);
            unsigned stored = 0;
            if (length != dataSize)
                isOk = 0;
            else
                stored = size;
            toGRMQueue()->commit(stored);
        }
    }
    if (isOk) {
        SNavOrder order(auftragsnummer, client);
        m_auftragVector.append(order);
    } else {
        CHBString name(textTrailStoreMetaInfo);
        trace.info(textFull, name.c_str());
        const unsigned request = REQUEST_TRAILSTOREMETAINFO;
        const int code = ERROR_BUSY;
        const int detail = 2;
        m_impl->sendError(client, request, code, detail);
    }
}
