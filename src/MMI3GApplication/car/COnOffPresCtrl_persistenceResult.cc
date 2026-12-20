/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN19CSPHPersistenceDataC1ERKS_=0x084442e8 _ZN19CSPHPersistenceDataD1Ev=0x0835cd58 */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiPersistenceResult __asm__("d_09d01dac");
extern const char sResultBusy[] __asm__("s_096a9114");
extern const char sResultError[] __asm__("s_096a916c");
extern const char sResultInvalid[] __asm__("s_096a91c4");
extern const char sResultUnknown[] __asm__("s_096a9218");

extern const CHBTraceInfo tiResponseWritten __asm__("d_09d01da0");
extern const char sProductionModeWritten[] __asm__("s_096a85d0");
extern const char sUptimeWritten[] __asm__("s_096a8600");
extern const char sResetCountWritten[] __asm__("s_096a8628");
extern const char sUptimeRead[] __asm__("s_096a8654");

void COnOffPresCtrl::responseWritten(int result, int id)
{
    CHBTrace t(&tiResponseWritten);
    if (broker->pending() == 0) {
        switch (result) {
        case (int)0x80000000:
            if (id == 0x2044d)
                t.info(sProductionModeWritten);
            break;
        case (int)0x80000002:
            if (id == 0x2044a) {
                t.info(sUptimeWritten);
                handlePersistenceDone(1);
            }
            break;
        case (int)0x80000001:
            if (id == 0x20645) {
                int count = broker->intValue() + 1;
                t.info(sResetCountWritten, count);
                broker->requestWriteInt(0, 0x20645, count);
            }
            break;
        case (int)0x80000003:
            if (id == 0x2044a) {
                CSPHPersistenceData data(broker->data);
                lastUptime.fromData(data);
                CListener *l = &static_cast<CListener &>(*this);
                l->uptimeRead(&lastUptime);
                t.info(sUptimeRead);
            }
            break;
        }
    }
}

void COnOffPresCtrl::processPersistenceResult(const SOnOffEvent *e)
{
    CHBTrace t(&tiPersistenceResult);
    int key = broker->key();
    int id = e->id;
    switch (e->type) {
    case 0x205:
        t.info(sResultBusy, id, key);
        break;
    case 0x204:
        t.info(sResultError, id, key);
        break;
    case 0x201:
        t.info(sResultInvalid, id, key);
        break;
    case 0x200: {
        int state = broker->m_state;
        int type = broker->type();
        if (state == 2) {
            switch (type) {
            case 0:
                responseWritten(id, key);
                break;
            case 3:
                response3(id, key);
                break;
            case 4:
                response4(id, key);
                break;
            case 1:
                responseRead(id, key);
                break;
            case 7:
                responseWrite(id, key);
                break;
            }
        }
        break;
    }
    default:
        t.info(sResultUnknown, id);
        break;
    }
}
