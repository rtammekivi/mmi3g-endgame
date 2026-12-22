/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 */
#include "CSISAccessPresCtrl.h"

extern const CHBTraceInfo traceStatus __asm__("d_09d03140");
extern const char textError[] __asm__("s_096b96cc");
extern const char textCommand[] __asm__("s_096b971c");

void reportError(CSPHPersistenceStub *stub) __asm__("FUN_0919bb5c");

void CSISAccessPresCtrl::responseStatus(const CSISStatus &status)
{
    CHBTrace trace(&traceStatus);
    int id = status.id();
    if (status.command() == 6 || status.command() == 0) {
        switch (status.value().type()) {
        case 1:
            m_stub->responseReadInt(7, id, status.boolValue(), 0);
            break;
        case 2:
            m_stub->responseReadInt(7, id, status.byteValue(), 0);
            break;
        case 3:
            m_stub->responseReadInt(7, id, status.charValue(), 0);
            break;
        case 4:
            m_stub->responseReadInt(7, id, status.shortValue(), 0);
            break;
        case 5:
            m_stub->responseReadInt(7, id, status.wordValue(), 0);
            break;
        case 6:
            m_stub->responseReadInt(7, id, status.longValue(), 0);
            break;
        case 7:
            m_stub->responseReadInt(7, id, status.dwordValue(), 0);
            break;
        case 9:
            responseArray(status);
            break;
        case 10: {
            CPersistenceData data;
            const unsigned char *bytes = (const unsigned char *)status.value().data();
            for (unsigned i = 0; i < unsigned(status.value().size()); i++)
                data.append(char(bytes[i]));
            m_stub->responseReadBuffer(7, id, data, 0);
            break;
        }
        default:
            trace.error(textError, status.value().type());
            reportError(m_stub);
            break;
        }
    } else {
        trace.error(textCommand, status.command());
        reportError(m_stub);
    }
}
