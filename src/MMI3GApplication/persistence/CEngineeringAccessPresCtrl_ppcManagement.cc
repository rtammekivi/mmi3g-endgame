/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

void hbCheckFailed(int line, const char *file) __asm__("FUN_08084d14");

extern const CHBTraceInfo tiPpcManagement __asm__("d_09d031b8");
extern const char sManagement[] __asm__("s_096b9cd4");
extern const char sSourceFile[] __asm__("s_096b9d0c");
extern const char *unknownKeyText __asm__("d_09a5032c");
extern const char writeIntRequest __asm__("d_09a50329");
extern const char writeStringRequest __asm__("d_09a50328");

void CEngineeringAccessPresCtrl::ppcManagement(const long long &key, const char &request)
{
    CHBTrace trace(&tiPpcManagement);
    trace.info(sManagement, key);
    int result = 0;
    if (key == 0x7fff0000) {
        for (int i = 0; i <= 32; i++) {
            switch (i) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
            case 21:
            case 22:
            case 25:
            case 26:
            case 28:
            case 29:
            case 30:
            case 31:
                if (!access(i) && !m_access[i])
                    hbCheckFailed(386, sSourceFile);
                break;
            default:
                break;
            }
        }
    } else if (key == 0x7fffffff) {
        for (int i = 0; i <= 32; i++) {
            if (m_access[i]) {
                delete m_access[i];
                m_access[i] = 0;
            }
        }
    } else {
        trace.warning(unknownKeyText);
        result = 2;
    }
    if (writeIntRequest == request)
        m_stub->responseWriteInt(1, key, result);
    else if (writeStringRequest == request)
        m_stub->responseWriteString(1, key, result);
}
