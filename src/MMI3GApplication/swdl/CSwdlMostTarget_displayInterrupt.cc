/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CASWDLStringC1ERK9CHBString=0x08609b1c _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#define CASWDLSTRING_FROM_TEXT
#include "CASWDLString.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_interruptTrace __asm__("d_09ce5694");
extern const char s_front[] __asm__("s_095cb6e8");
extern const char s_left[] __asm__("s_095cb704");
extern const char s_right[] __asm__("s_095cb720");
extern const char s_interrupt[] __asm__("s_095cb73c");
extern const char s_deadDevice[] __asm__("s_095cb758");
extern const char s_simulatedError[] __asm__("s_095cb788");
extern const char s_noBinary[] __asm__("s_095cb7b0");

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int isDirectory(const CASWDLString &name, int mode) __asm__("FUN_086e7424");
    int m_0[50];
};

struct CSwdlMostDownload {
    void resume() __asm__("FUN_08f9f2b4");
};

struct CSwdlDisplayTimer {
    void stop() __asm__("FUN_086aa018");
    int m_0[37];
};

struct CSwdlVersionList;

struct CSwdlMostTarget {
    void displayInterrupt(const CSwdlVersionList &versions) __asm__("FUN_086d6f88");
    int isDeviceDead() __asm__("FUN_086d61c4");
    int isErrorSimulated() __asm__("FUN_086d6108");
    int versionOf(const CSwdlVersionList &versions, const CHBString &name) __asm__("FUN_086d6ed4");
    void displayFinished() __asm__("FUN_086d6e94");
    void updateFailed(int error) __asm__("FUN_086b1870");
    CHBString displayFile() __asm__("FUN_086d60e0");
    void updateDisplay() __asm__("FUN_086d6584");
    int m_0[53];
    int m_isInterrupted;
    int m_d8[2];
    unsigned char m_error;
    int m_e4[17];
    CSwdlDisplayTimer m_timer;
    int m_1bc[8];
    CSwdlMostDownload *m_download;
    int m_1e0[2];
    int m_front;
    int m_1ec;
    int m_left;
    int m_1f4;
    int m_right;
    int m_1fc;
    int m_runs;
};

void CSwdlMostTarget::displayInterrupt(const CSwdlVersionList &versions)
{
    CHBTrace trace(&s_interruptTrace);
    trace.info(s_interrupt, m_isInterrupted, m_runs, m_error);
    if (isDeviceDead()) {
        trace.error(s_deadDevice);
        return;
    }
    if (isErrorSimulated()) {
        trace.error(s_simulatedError);
        updateFailed(255);
        return;
    }
    if (!m_isInterrupted) {
        m_front = versionOf(versions, CHBString(s_front));
        m_left = versionOf(versions, CHBString(s_left));
        m_right = versionOf(versions, CHBString(s_right));
        displayFinished();
    } else {
        m_isInterrupted = 0;
        CSwdlFileOutZip file;
        int isMissing = file.isDirectory(CASWDLString(displayFile()), 0) ^ 1;
        if (isMissing) {
            trace.info(s_noBinary);
            displayFinished();
        } else if (m_runs) {
            m_download->resume();
        } else if (m_error) {
            updateFailed(m_error);
        } else {
            m_timer.stop();
            updateDisplay();
        }
    }
}
