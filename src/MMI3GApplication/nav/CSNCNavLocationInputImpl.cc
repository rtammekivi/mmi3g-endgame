/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN24CSNCNavLocationInputImplC1Ev=0x081e1fac _ZTV24CSNCNavLocationInputImpl=0x0940fd28 _ZN20CLocationInputObjectC2Ev=0x08075388 _ZN24CSNCNavLocationInputStubC2Ev=0x08e54e18 _ZN24CLocationInputRingReaderC2Ev=0x08e45ecc _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN16SValueListStatusC1Ev=0x081d7c70 _ZN16SValueListStatusD1Ev=0x081d7c58 */
#include "CNavDataQueue.h"
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceStoreData __asm__("d_09a76418");
extern const char textStoreError[] __asm__("s_0940fe38");
extern const char textStored[] __asm__("s_094102b4");
extern const char textParamError[] __asm__("s_094102d8");

enum {
    MAX_ORDERS = 8,
    DATA_SIZE = 1024
};

enum { ERROR_BUSY = 6 };

CSNCNavLocationInputImpl::CSNCNavLocationInputImpl()
    : m_auftragVector(MAX_ORDERS), m_channel(locationInputRingSpeicher.openNewTripChannel()), m_data(DATA_SIZE)
{
    setNotification(0);
    setStatus(0);
    {
        SValueListStatus status;
        setValueListStatus(status);
    }
    resetData();
}

int CSNCNavLocationInputImpl::storeData(int *length, int size, const CHBString &name)
{
    int isStored = 0;
    CHBTrace trace(&traceStoreData);
    if (name.size() != -1) {
        int total = m_data.length();
        *length = total;
        int count = 0;
        if (m_data.read(length + 1, total, &count, 0) && total == count)
            isStored = 1;
        int committed = size;
        if (!isStored) {
            trace.info(textStoreError, name.c_str());
            committed = 0;
        }
        toNavCoreQueue()->commit(committed);
    }
    return isStored;
}

void CSNCNavLocationInputImpl::finishRequest(const CHBMessageAddress &client, int auftragsnummer, int statFlag, unsigned request,
                                             const CHBString &name)
{
    CHBTrace trace(&traceStoreData);
    if (name.size() != -1) {
        if (statFlag > 0) {
            trace.info(textStored, name.c_str(), auftragsnummer);
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
        } else {
            trace.info(textParamError, name.c_str(), statFlag);
            reportError(client, request, ERROR_BUSY, 1);
        }
    }
}
