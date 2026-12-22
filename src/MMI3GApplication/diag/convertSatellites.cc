/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c memcpy=0x08049910 _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c  */
#include "CHBTrace.h"

#pragma interface

extern const CHBTraceInfo s_convertTrace __asm__("d_09cf5ca4");
extern const char s_called[] __asm__("s_095d294c");
extern const char s_satellite[] __asm__("s_095d296c");
extern const char s_firstMissing[] __asm__("s_095d2994");
extern const char s_first[] __asm__("s_095d29c0");
extern const char s_secondMissing[] __asm__("s_095d29f8");
extern const char s_second[] __asm__("s_095d2a24");
extern const char s_thirdMissing[] __asm__("s_095d2a5c");
extern const char s_third[] __asm__("s_095d2a88");
extern const char s_fourthMissing[] __asm__("s_095d2ac0");
extern const char s_fourth[] __asm__("s_095d2aec");
extern const char s_wrongAnswer[] __asm__("s_095d2b24");

struct CSatelliteTable {
    short m_ids[16];
    int m_20[20];
    short m_levels[16];
    int m_90[16];
};

struct CSatellite {
    short m_id;
    short m_level;
};

struct CDiagTelegram {
    int size() __asm__("FUN_08fd6558");
    void copyTo(void *data) __asm__("FUN_08fd64e8");
    void appendByte(int value) __asm__("FUN_08fd70c4");
};

CDiagTelegram *createTelegram(const void *data, int size) __asm__("FUN_08fd6fa4");

int convertSatellites(int, int kind, CDiagTelegram *request, CDiagTelegram **answer) __asm__("FUN_086f8a80");

int convertSatellites(int, int kind, CDiagTelegram *request, CDiagTelegram **answer)
{
    int result = 2;
    CHBTrace trace(&s_convertTrace);
    if (!kind) {
        trace.info(s_called);
        *answer = createTelegram(0, 0);
        int isReady = *answer && request;
        if (isReady) {
            if (request->size() == sizeof(CSatelliteTable)) {
                CSatelliteTable *table = new CSatelliteTable;
                if (table) {
                    request->copyTo(table);
                    CSatellite best[4];
                    best[0].m_id = 0;
                    best[0].m_level = 0;
                    best[1].m_id = 0;
                    best[1].m_level = 0;
                    best[2].m_id = 0;
                    best[2].m_level = 0;
                    best[3].m_id = 0;
                    best[3].m_level = 0;
                    for (unsigned char i = 0; i < 16; i++) {
                        do {
                            trace.info(s_satellite, i, table->m_ids[i], table->m_levels[i]);
                        } while (0);
                        if (!table->m_levels[i])
                            continue;
                        if (best[0].m_level <= table->m_levels[i]) {
                            best[3] = best[2];
                            best[2] = best[1];
                            best[1] = best[0];
                            best[0].m_id = table->m_ids[i];
                            best[0].m_level = table->m_levels[i];
                        } else if (best[1].m_level <= table->m_levels[i]) {
                            best[3] = best[2];
                            best[2] = best[1];
                            best[1].m_id = table->m_ids[i];
                            best[1].m_level = table->m_levels[i];
                        } else if (best[2].m_level <= table->m_levels[i]) {
                            best[3] = best[2];
                            best[2].m_id = table->m_ids[i];
                            best[2].m_level = table->m_levels[i];
                        } else if (best[3].m_level <= table->m_levels[i]) {
                            best[3].m_id = table->m_ids[i];
                            best[3].m_level = table->m_levels[i];
                        }
                    }
                    operator delete(table);
                    if (!best[0].m_level) {
                        trace.info(s_firstMissing);
                        (*answer)->appendByte(37);
                        (*answer)->appendByte(5);
                        (*answer)->appendByte(126);
                    } else {
                        trace.info(s_first, best[0].m_level, best[0].m_id);
                        (*answer)->appendByte(107);
                        (*answer)->appendByte((unsigned char)best[0].m_id);
                        (*answer)->appendByte((unsigned char)best[0].m_level);
                    }
                    if (!best[1].m_level) {
                        trace.info(s_secondMissing);
                        (*answer)->appendByte(37);
                        (*answer)->appendByte(5);
                        (*answer)->appendByte(126);
                    } else {
                        trace.info(s_second, best[1].m_level, best[1].m_id);
                        (*answer)->appendByte(107);
                        (*answer)->appendByte((unsigned char)best[1].m_id);
                        (*answer)->appendByte((unsigned char)best[1].m_level);
                    }
                    if (!best[2].m_level) {
                        trace.info(s_thirdMissing);
                        (*answer)->appendByte(37);
                        (*answer)->appendByte(5);
                        (*answer)->appendByte(126);
                    } else {
                        trace.info(s_third, best[2].m_level, best[2].m_id);
                        (*answer)->appendByte(107);
                        (*answer)->appendByte((unsigned char)best[2].m_id);
                        (*answer)->appendByte((unsigned char)best[2].m_level);
                    }
                    if (!best[3].m_level) {
                        trace.info(s_fourthMissing);
                        (*answer)->appendByte(37);
                        (*answer)->appendByte(5);
                        (*answer)->appendByte(126);
                    } else {
                        trace.info(s_fourth, best[3].m_level, best[3].m_id);
                        (*answer)->appendByte(107);
                        (*answer)->appendByte((unsigned char)best[3].m_id);
                        (*answer)->appendByte((unsigned char)best[3].m_level);
                    }
                    result = 0;
                }
            } else {
                trace.error(s_wrongAnswer);
                (*answer)->appendByte(107);
                (*answer)->appendByte(0);
                (*answer)->appendByte(0);
                (*answer)->appendByte(107);
                (*answer)->appendByte(0);
                (*answer)->appendByte(0);
                (*answer)->appendByte(107);
                (*answer)->appendByte(0);
                (*answer)->appendByte(0);
                (*answer)->appendByte(107);
                (*answer)->appendByte(0);
                (*answer)->appendByte(0);
                result = 0;
            }
        }
    }
    return result;
}
