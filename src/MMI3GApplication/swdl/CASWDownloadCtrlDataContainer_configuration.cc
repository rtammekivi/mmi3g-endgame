/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 _ZdaPv=0x0807e79c */
#include "CACtrlSoftwareDownload.h"
#include "CASWDLFileCopyManager.h"

extern const CHBTraceInfo traceRelease __asm__("d_09ce4598");
extern const CHBTraceInfo traceDecompression __asm__("d_09ce3e48");
extern const CHBTraceInfo traceReboot __asm__("d_09ce4184");
extern const CHBTraceInfo traceFlashTimeout __asm__("d_09ce3ca4");
extern const CHBTraceInfo traceDeleteCache __asm__("d_09ce3e24");
extern const CHBTraceInfo tracePhase __asm__("d_09ce46dc");
extern const char sCommon[] __asm__("s_095b79d4");
extern const char sMaxMediumNumber[] __asm__("s_095b8218");
extern const char sHex[] __asm__("s_095b8228");
extern const char sAssemblyID[] __asm__("s_095b822c");
extern const char sMediumNumber[] __asm__("s_095b8238");
extern const char sText[] __asm__("s_095b798c");
extern const char sRelease[] __asm__("s_095b7aac");
extern const char sTrue[] __asm__("s_095b79cc");
extern const char sTransparentDecompression[] __asm__("s_095b7a7c");
extern const char sRepeatUpdate[] __asm__("s_095b7a18");
extern const char sSetFlashTimeoutFor0x[] __asm__("s_095b8344");
extern const char sSWDLDataContainer[] __asm__("s_095b7af0");
extern const char sEmpty[] __asm__("s_095b7830");

int scanValue(const char *text, const char *format, int *value) __asm__("FUN_0804b4d8");

signed char CASWDownloadCtrlDataContainer::maxMediumNumber() const
{
    CSwdlLock lock(&containerMutex);
    CSwdlString text = metaInfo()->value(CSwdlString(sCommon), CSwdlString(sMaxMediumNumber));
    int value;
    if (text.isEmpty())
        return 1;
    value = 0;
    scanValue(text.c_str(), sHex, &value);
    return value;
}

int CASWDownloadCtrlDataContainer::assemblyId() const
{
    CSwdlLock lock(&containerMutex);
    CSwdlString text = metaInfo()->value(CSwdlString(sCommon), CSwdlString(sAssemblyID));
    int value;
    if (text.isEmpty())
        return 0;
    value = 0;
    scanValue(text.c_str(), sHex, &value);
    return value;
}

signed char CASWDownloadCtrlDataContainer::mediumNumber() const
{
    CSwdlLock lock(&containerMutex);
    CSwdlString text = metaInfo()->value(CSwdlString(sCommon), CSwdlString(sMediumNumber));
    if (text.isEmpty())
        return 1;
    int value = 1;
    scanValue(text.c_str(), sText, &value);
    return value;
}

CSwdlString CASWDownloadCtrlDataContainer::release() const
{
    CHBTrace trace(&traceRelease);
    CSwdlLock lock(&containerMutex);
    return metaInfo()->value(CSwdlString(sCommon), CSwdlString(sRelease));
}

int CASWDownloadCtrlDataContainer::isTransparentDecompression() const
{
    CHBTrace trace(&traceDecompression);
    CSwdlLock lock(&containerMutex);
    CSwdlString enabled(sTrue);
    CSwdlString value = metaInfo()->value(CSwdlString(sCommon), CSwdlString(sTransparentDecompression));
    return enabled.compare(value, 1) == 0;
}

bool CASWDownloadCtrlDataContainer::isMmiRebootRequired() const
{
    CHBTrace trace(&traceReboot);
    CSwdlLock lock(&containerMutex);
    CSwdlString enabled(sTrue);
    CSwdlString value = metaInfo()->value(CSwdlString(sCommon), CSwdlString(sRepeatUpdate));
    return enabled.compare(value, 1) == 0;
}

void CASWDownloadCtrlDataContainer::setFlashTimeout(int timeout, unsigned id)
{
    int event = 33;
    CHBTrace trace(&traceFlashTimeout);
    CSwdlLock lock(&containerMutex);
    trace.info(sSetFlashTimeoutFor0x, sSWDLDataContainer, timeout, id);
    currentDevices()->setFlashTimeout(id, timeout);
    if (timeout <= 0)
        event = 34;
    mmiControl()->notify(event, id, CSwdlString(sEmpty), 0);
}

void CASWDownloadCtrlDataContainer::notifyStarted(int isCopying)
{
    CSwdlLock lock(&containerMutex);
    if (isCopying)
        fileCopyManager()->startCopying();
    mmiControl()->notify(isCopying ? 1 : 2, 0xffff, CSwdlString(sEmpty), 0);
}

void CASWDownloadCtrlDataContainer::deleteCache()
{
    CHBTrace trace(&traceDeleteCache);
    CSwdlLock lock(&containerMutex);
    delete[] currentDevices()->cache(deviceIds()->mmiId());
    currentDevices()->removeCache(deviceIds()->mmiId());
}

void CASWDownloadCtrlDataContainer::setPhase(int phase, int isNotified)
{
    CHBTrace trace(&tracePhase);
    CSwdlLock lock(&containerMutex);
    mmiControl()->notify(isNotified ? 6 : 5, phase, CSwdlString(sEmpty), 0);
}
