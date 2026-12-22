/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEaSERKS1_=0x080b1208 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"
#include "CSwdlTextCrc.h"

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sSWDLCompatibilityTxt[] __asm__("s_095b1104");
extern const char sNotFound[] __asm__("s_095b111c");
extern const char sReading[] __asm__("s_095b112c");
extern const char sInstalled[] __asm__("s_095b1138");
extern const char sInstalledVersion[] __asm__("s_095b1144");
extern const char sRequiredComponent[] __asm__("s_095b1158");
extern const char sBackslash[] __asm__("s_095b0b70");
extern const char sRequiredVersion[] __asm__("s_095b116c");
extern const char sCRC[] __asm__("s_095b1180");
extern const char sCompatibiltiyIllegalLine[] __asm__("s_095b1188");
extern const char sSourceFile[] __asm__("s_095b09e4");
extern const char sCompatibility[] __asm__("s_095b11a8");
extern const char sInconsistentInstalled[] __asm__("s_095b11bc");
extern const char sInconsistentRequired[] __asm__("s_095b11e0");
extern const char sText[] __asm__("s_095b0af8");
extern const char sCrcLine[] __asm__("s_095b1200");
extern const char sIgnoredCrc0x0x[] __asm__("s_095b1210");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

#define TRACE_ERROR(...)            \
    do {                            \
        trace.error(__VA_ARGS__);   \
    } while (0)

void CASWDLFileCopyManager::readCompatibilityFile(const CHBString &path, CASWDLFileCopyInfo &info)
{
    CHBTrace trace(&traceFileCopyManager);
    CAGetFFSDataTarget source;
    CHBList<CHBString> installed;
    CHBList<CHBString> installedVersions;
    CHBList<CHBString> requiring;
    CHBList<CHBString> components;
    CHBList<CHBString> versions;
    CSwdlTextCrc crc(1);
    CSwdlString name(path + CHBString(sSWDLCompatibilityTxt));
    if (!source.open(name, 1, 1)) {
        TRACE_ERROR(sNotFound, name.c_str());
        return;
    }
    if (trace.isEnabled(64))
        trace.debug(sReading, name.c_str());
    CSwdlString line;
    CSwdlString crcLine;
    while (source.readLine(line)) {
        int isData = 1;
        if (line.startsWith(CSwdlString(sInstalled))) {
            installed.append(line.toHBString());
        } else if (line.startsWith(CSwdlString(sInstalledVersion))) {
            installedVersions.append(line.toHBString());
        } else if (line.startsWith(CSwdlString(sRequiredComponent))) {
            components.append(line.toHBString());
            requiring.append(info.m_device + CHBString(sBackslash) + info.m_module);
        } else if (line.startsWith(CSwdlString(sRequiredVersion))) {
            versions.append(line.toHBString());
        } else if (line.startsWith(CSwdlString(sCRC))) {
            crcLine = line;
            isData = 0;
        } else {
            trace.error(sCompatibiltiyIllegalLine, line.c_str());
            hbAssertFailed(1823, sSourceFile);
        }
        if (isData)
            crc.update(line);
        if (trace.isEnabled(64))
            trace.debug(sCompatibility, line.c_str());
    }
    if (installed.count() != installedVersions.count()) {
        hbAssertFailed(1834, sSourceFile);
        TRACE_ERROR(sInconsistentInstalled, name.c_str(), installed.count(), installedVersions.count());
        return;
    }
    if (components.count() != versions.count()) {
        hbAssertFailed(1843, sSourceFile);
        TRACE_ERROR(sInconsistentRequired, name.c_str(), components.count(), versions.count());
        return;
    }
    unsigned expected = 0;
    if (scanText(crcLine.substr(4).c_str(), sText, &expected) != 1) {
        hbAssertFailed(1853, sSourceFile);
        TRACE_ERROR(sCrcLine, name.c_str(), crcLine.c_str());
        return;
    }
    if (crc.value() != expected) {
        TRACE_ERROR(sIgnoredCrc0x0x, name.c_str(), expected, crc.value());
        hbAssertFailed(1865, sSourceFile);
        return;
    }
    info.m_a0 = installed;
    info.m_90 = installedVersions;
    info.m_b0 = requiring;
    info.m_c0 = components;
    info.m_d0 = versions;
}
