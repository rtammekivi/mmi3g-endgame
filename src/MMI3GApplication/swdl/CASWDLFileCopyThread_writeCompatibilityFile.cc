/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-omit-frame-pointer -fno-optimize-sibling-calls  */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI9CHBStringEixEi=0x080643b4 */
#include "CASWDLFileCopyThread.h"

extern const CHBTraceInfo traceFileCopyThread __asm__("d_09ce3610");
extern const char sCompatibilityFile[] __asm__("s_095b013c");
extern const char sWriteCompatibilityFile[] __asm__("s_095b0154");
extern const char sOpenCompatibilityFileFailed[] __asm__("s_095b0168");
extern const char sInstalled[] __asm__("s_095b0194");
extern const char sInstalledVersion[] __asm__("s_095b01a0");
extern const char sRequiredComponent[] __asm__("s_095b01b4");
extern const char sRequiredVersion[] __asm__("s_095b01c8");
extern const char sCrc[] __asm__("s_095b01dc");
extern const char sCloseCompatibilityFileFailed[] __asm__("s_095b01e4");

static inline CSwdlString toSwdlString(const CHBString &s)
{
    return CSwdlString(s);
}

int CASWDLFileCopyThread::writeCompatibilityFile(CASWDLFileCopyInfo &info)
{
    CHBTrace trace(&traceFileCopyThread);
    CSwdlString path = m_targetRoot + CSwdlString(sCompatibilityFile);
    if (trace.isEnabled(64))
        trace.debug(sWriteCompatibilityFile, path.c_str());
    CSwdlTextCrc crc(1);
    CAWriteFFSDataTarget file;
    if (!file.open(path, 1)) {
        trace.error(sOpenCompatibilityFileFailed, path.c_str());
        return 0;
    }
    CSwdlString line;
    int i;
    for (i = 0; i < info.m_installed.count(); i++) {
        int isFailed = !writeLine(CSwdlString(sInstalled), toSwdlString(info.m_installed[i]), crc, file) || !writeLine(CSwdlString(sInstalledVersion), toSwdlString(info.m_installedVersions[i]), crc, file);
        if (isFailed)
            return 0;
    }
    for (i = 0; i < info.m_100.count(); i++) {
        int isFailed = !writeLine(CSwdlString(sRequiredComponent), toSwdlString(info.m_requiredComponents[i]), crc, file) || !writeLine(CSwdlString(sRequiredVersion), toSwdlString(info.m_requiredVersions[i]), crc, file);
        if (isFailed)
            return 0;
    }
    CSwdlString crcLine(sCrc);
    crcLine.setDecimal(0) += crc.value();
    if (!file.write(crcLine) || !file.close()) {
        trace.error(sCloseCompatibilityFileFailed);
        return 0;
    }
    return 1;
}
