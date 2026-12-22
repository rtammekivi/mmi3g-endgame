/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN16IASWDLDeviceInfoC2EP16CASWDLDeviceInfo=0x086c4e2c _ZN17CSwdlStringVectorC1Eii=0x0860f394 _ZN23CASWDLDeviceInfoSummaryC1EP16CASWDLDeviceInfo=0x0865191c _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN7CHBListIhE6appendERKh=0x08066ae0 _ZN7CHBListIhEC1Ev=0x08085636 _ZN7CHBListIhED1Ev=0x0808588c _ZN7CHBListIiE6appendERKi=0x0806dfe8 _ZN7CHBListIiEC1Ev=0x08099b5c _ZN7CHBListIiED1Ev=0x080728e0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV23CASWDLDeviceInfoSummary=0x095b227c */
#include "CASWDLDeviceInfoSummary.h"

extern const CHBTraceInfo traceSummary __asm__("d_09ce369c");
void unused(const CSwdlString &) __asm__("FUN_08651420");
int scanText(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");
extern const char sText[] __asm__("s_095b22e4");
extern const char sText2[] __asm__("s_095b22e8");
extern const char sText3[] __asm__("s_095b22ec");
extern const char sCASWDLDeviceInfoSummaryCpp[] __asm__("s_095b22c8");
extern const char sIncompleteMappingMappedToUserCancelled[] __asm__("s_095b22f0");
extern const char sIncompleteMappingMappedToSkippedNoDLMode[] __asm__("s_095b2320");
extern const char sIncompleteMappingMappedToUnknown[] __asm__("s_095b2354");
extern const char sIncompleteMappingWillBeIgnored[] __asm__("s_095b2380");
extern const char sText4[] __asm__("s_095b23a8");
extern const char sText5[] __asm__("s_095b23dc");
extern const char s0[] __asm__("s_095b23e0");

CASWDLDeviceInfoSummary::CASWDLDeviceInfoSummary(CASWDLDeviceInfo *info) : IASWDLDeviceInfo(info), m_devices(1, 1), m_modules(1, 1), m_files(1, 1)
{
}

void CASWDLDeviceInfoSummary::splitDevice(const CSwdlString &entry, CSwdlString &device, int &index)
{
    CSwdlString open(sText);
    unused(open);
    CSwdlString close(sText2);
    unused(close);
    int from = entry.lastIndexOf(open);
    int to = entry.lastIndexOf(close);
    device = entry.substr(0, from);
    scanText(entry.substr(from + 1, to).c_str(), sText3, &index);
}

int CASWDLDeviceInfoSummary::fileResult(const CASWDLFileCopyInfo &info)
{
    if (!info.m_138 && !info.m_13c)
        hbAssertFailed(1269, sCASWDLDeviceInfoSummaryCpp);
    if (info.m_144 == info.m_148 && info.m_14c == info.m_18)
        return info.m_130 == 0 ? 11 : 10;
    if (info.m_144 == info.m_130 && info.m_14c == info.m_134)
        return 7;
    return info.m_148 == 0 ? 6 : info.m_144 == info.m_148 && !(info.m_14c != info.m_18) ? 15 : info.m_144 == 0 ? 13 : info.m_138 ? 8 : 14;
}

static inline int isEither(int value, int a, int b)
{
    return value == a || value == b;
}

CASWDLSummaryError summaryErrorOf(int error)
{
    CHBTrace trace(&traceSummary);
    if (error <= 255)
        return CASWDLErrorGeneral;
    if (error >= 256 && error <= 258) {
        trace.warning(sIncompleteMappingMappedToUserCancelled, error);
        return CASWDLErrorCancelled;
    }
    if (isEither(error, 288, 290)) {
        trace.warning(sIncompleteMappingMappedToSkippedNoDLMode, error);
        return CASWDLErrorNoDownloadMode;
    }
    if (error >= 259 && error <= 273) {
        trace.warning(sIncompleteMappingMappedToUnknown, error);
        return CASWDLErrorUnknown;
    }
    if (error == 294)
        return CASWDLErrorTimeout;
    if (error >= 318 && error <= 331) {
        trace.warning(sIncompleteMappingMappedToUnknown, error);
        return CASWDLErrorInternal;
    }
    trace.warning(sIncompleteMappingWillBeIgnored, error);
    return CASWDLErrorNone;
}

void CASWDLDeviceInfoSummary::requestSetDevice(const unsigned char &index)
{
    if (index < m_devices.count()) {
        CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
        container->setSummaryDeviceIndex(index);
        const CSwdlString &entry = m_devices[index];
        CSwdlString device;
        int number;
        splitDevice(entry, device, number);
        container->setSummaryDevice(device);
        container->setSummaryDeviceNumber(number);
        m_device = sText4;
    } else {
        m_device = m_copyDevices[index - m_devices.count()];
    }
    dataContainer->fileCopyManager()->setCurrentDevice(m_device);
}

void CASWDLDeviceInfoSummary::requestGetErrors()
{
    CHBList<int> errors;
    CHBList<unsigned char> codes;
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlString device;
    if (m_device.isEmpty()) {
        device = container->summaryDevice();
        device << CSwdlString(sText5) << container->summaryDeviceNumber();
    } else {
        device = CSwdlString(m_device + CHBString(s0));
    }
    const CASWDLErrorInfoVector &infos = container->errors();
    for (int i = 0; i < infos.count(); i++) {
        if (infos[i].isValid() && infos[i]->m_device.startsWith(device)) {
            int code = infos[i]->m_error;
            CASWDLSummaryError error = summaryErrorOf(code);
            if (error) {
                errors.append(error);
                codes.append(code);
            }
        }
    }
    m_info->m_stub.responseGetErrors(errors, codes);
}
