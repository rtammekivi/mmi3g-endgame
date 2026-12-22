/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CPersistenceDataC1Ev=0x0835cd10 _ZN16CPersistenceDataD1Ev=0x0835cd58 _ZN9CHBStringD1Ev=0x08077774 _ZN13CMostRegistryC1ERKS_=0x08063318 _ZN13CMostRegistryD1Ev=0x0806318c */
#include "CEngineeringAccess.h"

extern const CHBTraceInfo tiMostReadBuffer __asm__("d_09d044bc");
extern const char sReadBuffer[] __asm__("s_096d4f30");
extern const char sNumber[] __asm__("s_096d4f6c");
extern const char sDefaultAddress[] __asm__("s_096d4f70");
extern const char sAddress[] __asm__("s_096d4f78");
extern const char sByte[] __asm__("s_096d4f80");
extern const char sNotAvailable[] __asm__("s_096d4f88");
extern const char sAvailable[] __asm__("s_096d4ff4");
extern const char sInvalidKey[] __asm__("s_096d504c");

void CEngineeringAccessMost::requestReadBuffer(const long long &key)
{
    CHBTrace trace(&tiMostReadBuffer);
    trace.info(sReadBuffer, key);
    CPersistenceData data;
    m_value = 0;
    m_result = 2;
    switch (key) {
    case 0x130001: {
        m_value = m_registryClient->status();
        CMostRegistry registry(m_registryClient->m_registry);
        if (m_value == 2) {
            CHBString text;
            int number = 0;
            for (int i = 0; i < registry.size(); i++) {
                if (i <= 35) {
                    const SMostRegistryEntry &entry = registry.at(i);
                    if (((entry.m_block >> 8) & 0xf0) != 0xf0) {
                        number++;
                        text.format(sNumber, number);
                        data.appendString(text);
                        if (entry.m_address == 0)
                            text.format(sDefaultAddress);
                        else
                            text.format(sAddress, entry.m_address);
                        data.appendString(text);
                        text.format(sByte, entry.m_block >> 8);
                        data.appendString(text);
                        text.format(sByte, entry.m_block & 0xff);
                        data.appendString(text);
                    }
                }
            }
            m_result = 0;
        } else {
            m_result = 4;
        }
        break;
    }
    }
    switch (m_result) {
    case 4:
        trace.info(sNotAvailable, key);
        break;
    case 0:
        trace.info(sAvailable, key);
        break;
    default:
        trace.info(sInvalidKey, key);
        break;
    }
    m_stub->responseReadBuffer(1, key, data, m_result);
}
