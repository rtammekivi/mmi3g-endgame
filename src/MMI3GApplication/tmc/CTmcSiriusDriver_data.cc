/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CTmcTraceStreamC1EPvPcj=0x08269228 _ZN15CTmcTraceStream5writeEPK15CTmcTraceRecord=0x08f339e8 _ZN14CTmcSdtpRecordC1EiiPKcj=0x08f34e74 _ZN14CTmcSdtpRecordD1Ev=0x08269934 */
#pragma interface
#include "CTmcSiriusDriver.h"
#include "CTmcTraceStream.h"
#include "tmcTrace.h"

class CTmcSiriusStore {
public:
    int commit() __asm__("FUN_0826f1c0");
};

extern const char textDump[] __asm__("s_09430688");
extern const char textDecodeFailed[] __asm__("s_094306ac");
extern const char textOtherFid[] __asm__("s_094306d4");

int navPrint(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
CTmcSiriusStore *tmcSiriusStore() __asm__("FUN_0826f088");

void CTmcSiriusDriver::data(const STmcSdtpMessage *const message)
{
    if (message->m_data.m_fid == m_fid) {
        char title[50];
        navPrint(title, sizeof title, textDump, message->m_data.m_psi, message->m_data.m_size);
        tmcTraceHex(title, 1, message->m_data.m_bytes, message->m_data.m_size);
        char buffer[2056];
        CTmcTraceStream stream(tmcTraceContext, buffer, sizeof buffer);
        CTmcSdtpRecord record(1, message->m_data.m_psi, message->m_data.m_bytes, message->m_data.m_size);
        stream.write(&record);
        int result = decode(message->m_data.m_psi, message->m_data.m_bytes, message->m_data.m_size);
        if (result < 0)
            navTrace(&tmcWarning, textDecodeFailed, result);
        else
            tmcSiriusStore()->commit();
    } else {
        navTrace(&tmcInfo, textOtherFid, message->m_data.m_fid);
    }
}
