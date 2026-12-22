/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN8CFscsKeyC1ERKS_=0x08085a24 _ZN8CFscsKeyD1Ev=0x0808588c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiFscsProcessEvent __asm__("d_09d042c4");
extern const char sKeyNotValid[] __asm__("s_096cfdb8");
extern const char sValid[] __asm__("s_096cfdd4");
extern const char sNoData[] __asm__("s_096cfddc");
extern const char sSingleFsc[] __asm__("s_096cfdf4");
extern const char sGotStatus[] __asm__("s_096cfe20");
extern const char sDataInvalid[] __asm__("s_096cfe58");
extern const char sUnexpectedEvent[] __asm__("s_096cfe68");

void CEngineeringAccessFscs::processClient(const SEngineeringEvent &event)
{
    CHBTrace trace(&tiFscsProcessEvent);
    switch (event.m_code) {
    case 0x8000000c: {
        CPersistenceData data;
        data.resize(0, 0);
        int status = m_client->m_keyStatus;
        int valid = m_client->m_keyValid;
        if (status == 2) {
            if (valid == 1) {
                CFscsKey key(m_client->m_key);
                unsigned char count = key.size();
                for (unsigned char i = 0; i < count; i++)
                    data.append(key.at(i));
                m_stub->responseReadBuffer(1, 0x1c0005, data, 0);
            } else {
                data.appendText(sKeyNotValid);
                data.appendText(sValid);
                m_stub->responseReadBuffer(1, 0x1c0005, data, 0);
            }
        } else {
            data.appendText(sNoData);
            m_stub->responseReadBuffer(1, 0x1c0005, data, 4);
        }
        break;
    }
    case 0x8000000e: {
        trace.info(sSingleFsc);
        int status = m_client->m_entryStatus;
        unsigned state = m_client->m_entryState;
        if (status == 2) {
            trace.info(sGotStatus, state);
            m_stub->responseReadInt(1, 0x1c0004, state, 0);
        } else {
            trace.info(sDataInvalid);
            m_stub->responseReadInt(1, 0x1c0004, 0xff, 4);
        }
        break;
    }
    default:
        if (trace.isEnabled(64))
            trace.debug(sUnexpectedEvent, event.m_code);
        return;
    }
}
