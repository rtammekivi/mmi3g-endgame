/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN17CSwdlLogChecksumsD1Ev=0x0860c7a4 _ZN9CSwdlLockC1Eiiii=0x086e2e40 _ZN9CSwdlLockD1Ev=0x086e3144 _ZN17CSwdlLogChecksumsC1Eii=0x0860f3d4 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlLogging.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sFinalizeTarget[] __asm__("s_095a5bbc");
extern const char sBackslash[] __asm__("s_095a5a88");
extern const char sMediumWasUsedFor[] __asm__("s_095a5b80");
extern const char sNot[] __asm__("s_095a5b78");
extern const char sNumber[] __asm__("s_095a5a8c");

int checkSignature(const CHBString &file, const CSwdlLogChecksums &signature, int type, int id, int *error)
    __asm__("FUN_0869f570");

class CSwdlLock {
public:
    CSwdlLock(int, int, int, int);
    ~CSwdlLock();
    int tryLock() __asm__("FUN_086e2f7c");

private:
    int m_0[5];
};

void CSWDLDevCtrlSelection::requestCheckSignature(const CHBString &file, const CSwdlByteList &signature,
                                                  const int &type, const int &id)
{
    CSPHSwdlSelectionStub::requestCheckSignature(file, signature, type, id);
    CSwdlLogChecksums checksums(1, 1);
    checksums.bytes() = signature;
    int error = 0;
    CSPHSwdlSelectionStub::responseCheckSignature(checkSignature(file, checksums, type, id, &error), file);
}

int CSWDLDevCtrlSelection::selectUserSwdl()
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlDomainList &domains = m_domains;
    domains = container->metaInfo()->domains(1);
    m_domainIndex = 0;
    if (isConfigCheckNecessary() && startConfigCheck())
        return 1;
    if (!m_760)
        CSPHSwdlSelectionStub::responseStartDownload(1, noText);
    return 0;
}

void CSWDLDevCtrlSelection::reportCopyFinished(const CHBString &text, unsigned char instance)
{
    CSwdlLock lock(0, 0, 0, 0);
    if (lock.tryLock()) {
        if (m_phase == 2)
            setCopyState(1, 0, text, instance, noText);
        else if (m_phase == 3)
            setCopyState(0, 1, text, instance, noText);
        else
            hbAssert(4627, sCSWDLDevCtrlSelectionCpp);
    }
}

static inline int isFailure(int v)
{
    return v;
}

void CSWDLDevCtrlSelection::backupUpdateFile(const CSwdlString &suffix)
{
    checkFlashWritable();
    CSwdlOutputFile file;
    if (isFailure(!file.rename(updateFile(), updateFile() + suffix) ? (hbAssert(5291, sCSWDLDevCtrlSelectionCpp), 1) : 0))
        file.remove(updateFile());
}

CHBString CSWDLDevCtrlSelection::versionText(const CHBString &version)
{
    CHBStringIterator found = version.find(CHBString(sFinalizeTarget));
    if (version.begin() == found) {
        return (CASWDownloadCtrlDataContainer::instance()->updatePath()
                + CSwdlString(version.mid(version.length() - 16))).string();
    }
    return version;
}

int CSWDLDevCtrlSelection::isMediumUsed(const CHBString &device)
{
    CHBTrace trace(&tiSelection);
    CHBStringIterator first = device.find(CHBString(sBackslash));
    if (first != device.end() != true)
        hbAssert(2434, sCSWDLDevCtrlSelectionCpp);
    CHBString name = device.left(first);
    CHBStringIterator second = device.find(CHBString(sBackslash), first + 1);
    if (second != device.end() != true)
        hbAssert(2438, sCSWDLDevCtrlSelectionCpp);
    CHBStringIterator third = device.find(CHBString(sBackslash), second + 1);
    if (third != device.end() != true)
        hbAssert(2440, sCSWDLDevCtrlSelectionCpp);
    CHBString module = device.mid(second + 1, third - second - 1);
    int isUsed = mediumNumber(CSwdlString(name), CSwdlString(module))
        == CASWDownloadCtrlDataContainer::instance()->mediumNumber();
    if (trace.isEnabled(64))
        trace.debug(sMediumWasUsedFor, isUsed ? noText : sNot, name.c_str());
    return isUsed;
}

int CSWDLDevCtrlSelection::isCopyFinished(const CHBString &device, const CHBString &file, int instance,
                                          const CHBString &count)
{
    if (file.isEmpty()) {
        if (instance != 0)
            hbAssert(2408, sCSWDLDevCtrlSelectionCpp);
        return 1;
    }
    CHBStringIterator first = device.find(CHBString(sBackslash));
    CHBString name = device.left(first);
    CHBStringIterator second = device.find(CHBString(sBackslash), ++first);
    CHBString deviceInstance = device.mid(first, second - first);
    CHBString number;
    number.format(sNumber, instance);
    CHBStringIterator third = device.find(CHBString(sBackslash), ++second);
    CHBString deviceCount = device.mid(second, third - second);
    return name == file && number == deviceInstance && (count.isEmpty() || deviceCount == count);
}
