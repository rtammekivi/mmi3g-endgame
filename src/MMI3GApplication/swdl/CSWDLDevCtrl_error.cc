/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN17CSwdlRequestGuardC1ERK9CHBString=0x0862383c _ZN17CSwdlRequestGuardD1Ev=0x08623850 sscanf=0x0804b4d8 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN14CSwdlFlashInfoC1Ev=0x086abc90 _ZN14CSwdlFlashInfoD1Ev=0x086abbf0 _ZN10CSwdlFlashC1Ev=0x086de010 _ZN10CSwdlFlashD1Ev=0x086de0a0 _ZN26CSoftwareDownloadSelectionC1ERK9CHBString=0x086b7494 _ZN25CSoftwareDownloadProgressC1ERK9CHBString=0x086ba3f0 _ZN27CSoftwareDownloadDeviceInfoC1ERK9CHBString=0x086bb508 _ZN24CSoftwareDownloadLoggingC1ERK9CHBString=0x086b6280 _ZN25CSoftwareDownloadPresCtrlC1ERK9CHBString=0x086b3ed8 _Znwj=0x0807e738 strcmp=0x0804bcd4 _ZN15CSwdlDeviceInfoD1Ev=0x08626f6c */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiEraseFpga __asm__("d_09ce3300");
extern const CHBTraceInfo tiSetDeviceInfo __asm__("d_09ce32e8");
extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");

extern const char sEraseFPGAFailed[] __asm__("s_095a8f14");
extern const char sText85d[] __asm__("s_095a921c");
extern const char sApplication[] __asm__("s_095a9238");
extern const char sErrorAfterReboot[] __asm__("s_095a9244");
extern const char sSlash[] __asm__("s_095a8e78");
extern const char sError[] __asm__("s_095a9258");
extern const char sNewline[] __asm__("s_095a9260");
extern const char sSoftwareDownloadSelection[] __asm__("s_095a9460");
extern const char sSoftwareDownloadProgress[] __asm__("s_095a947c");
extern const char sSoftwareDownloadDeviceInfo[] __asm__("s_095a9498");
extern const char sSoftwareDownloadLogging[] __asm__("s_095a94b4");
extern const char sSoftwareDownloadPresCtrl[] __asm__("s_095a94cc");
extern const char sCSwdlDevCtrlCpp[] __asm__("s_095a8e20");
extern const char sMetafileCRC[] __asm__("s_095a9530");
extern const char sSkip[] __asm__("s_095a9540");
extern const char sCommon[] __asm__("s_095a9548");
extern const char sMetafilechecksum[] __asm__("s_095a9554");
extern const char sRequestSetDeviceInfo[] __asm__("s_095a94e8");
extern const char sNumber[] __asm__("s_095a9500");

struct CSwdlFpgaInfo {
    int m_0[3];
    int m_address;
};

class CSwdlFlashInfo {
public:
    CSwdlFlashInfo();
    ~CSwdlFlashInfo();
    CSwdlFpgaInfo *fpga() __asm__("FUN_086ac094");

private:
    int m_0[24];
};

class CSwdlFlash {
public:
    CSwdlFlash();
    ~CSwdlFlash();
    int write(int device, int address, int size, const void *data) __asm__("FUN_086ded08");

private:
    int m_0[2];
};

class CSoftwareDownloadSelection {
public:
    CSoftwareDownloadSelection(const CHBString &name);

private:
    int m_0[9];
};

class CSoftwareDownloadProgress {
public:
    CSoftwareDownloadProgress(const CHBString &name);

private:
    int m_0[9];
};

class CSoftwareDownloadDeviceInfo {
public:
    CSoftwareDownloadDeviceInfo(const CHBString &name);

private:
    int m_0[9];
};

class CSoftwareDownloadLogging {
public:
    CSoftwareDownloadLogging(const CHBString &name);

private:
    int m_0[9];
};

class CSoftwareDownloadPresCtrl {
public:
    CSoftwareDownloadPresCtrl(const CHBString &name);

private:
    int m_0[9];
};

class CASWDLDirectoryEntry {
public:
    int versions(int &hardware, int &current, int &target, int flags) __asm__("FUN_08655b7c");
};

class CASWDLDirectory {
public:
    CASWDLDirectoryEntry *find(const CSwdlString &device, const CSwdlString &module, int instance,
                               bool application) __asm__("FUN_08656670");
};

extern "C" int sscanf(const char *s, const char *format, ...);
extern "C" int strcmp(const char *a, const char *b);
void *fillMemory(void *p, int value, unsigned size) __asm__("FUN_0804b7cc");
void *operator new(unsigned size) throw();

void CSWDLDevCtrl::eraseFpga()
{
    CHBTrace trace(&tiEraseFpga);
    m_stub.requestEraseFpga();
    CSwdlFlashInfo info;
    CSwdlFpgaInfo *fpga = info.fpga();
    char data[4];
    fillMemory(data, 0, 4);
    CSwdlFlash flash;
    int error = flash.write(12, fpga->m_address, 4, data);
    if (error) {
        trace.error(sEraseFPGAFailed);
    } else {
        m_stub.setDownloadMode(1);
        m_eraseResult = 0;
        m_eraseTimer.start(10000, 1);
    }
}

int CSWDLDevCtrl::isApplicationMissing(const CHBString &line)
{
    char device[32];
    char module[32];
    char hardware[32];
    char type[32];
    int instance;
    int index = 0;
    sscanf(line.c_str(), sText85d, device, &instance, module, &index, hardware, type);
    CASWDLDirectory *directory = dataContainer->directory();
    CASWDLDirectoryEntry *entry = directory->find(CSwdlString(device), CSwdlString(module), instance,
                                                                strcmp(type, sApplication) == 0);
    int a;
    int b;
    int c;
    return entry->versions(a, b, c, 0) != 2;
}

void CSWDLDevCtrl::reportError(const CHBString &text)
{
    if (!text.isEmpty())
        m_errorText = text;
    if (m_errorText.length() != 0) {
        responseUpdateDlError(sErrorAfterReboot, 0, 255, m_errorText, 0);
        CSwdlInputFile input;
        if (input.exists(CSwdlString((swdlDirectory + CHBString(sSlash) + updateFileName).c_str()), 0)) {
            CSwdlOutputFile file;
            file.rename(CSwdlString(swdlDirectory + CHBString(sSlash) + updateFileName),
                        CSwdlString(swdlDirectory + CHBString(sError) + updateFileName));
            file.create(CSwdlString(swdlDirectory + CHBString(sError) + updateFileName));
            file.write(CSwdlString(text.c_str()));
            file.write(CSwdlString(sNewline));
        }
        m_retryTimer.start(1000, 1);
    }
}

void CSWDLDevCtrl::createPresentationControls()
{
    if (m_selection == 0) {
        m_selection = new CSoftwareDownloadSelection(sSoftwareDownloadSelection);
        m_progress = new CSoftwareDownloadProgress(sSoftwareDownloadProgress);
        m_deviceInfo = new CSoftwareDownloadDeviceInfo(sSoftwareDownloadDeviceInfo);
        m_logging = new CSoftwareDownloadLogging(sSoftwareDownloadLogging);
        m_presCtrl = new CSoftwareDownloadPresCtrl(sSoftwareDownloadPresCtrl);
    }
    if (m_selection == 0)
        hbAssert(3216, sCSwdlDevCtrlCpp);
    if (m_progress == 0)
        hbAssert(3217, sCSwdlDevCtrlCpp);
    if (m_deviceInfo == 0)
        hbAssert(3218, sCSwdlDevCtrlCpp);
    if (m_logging == 0)
        hbAssert(3219, sCSwdlDevCtrlCpp);
    if (m_presCtrl == 0)
        hbAssert(3220, sCSwdlDevCtrlCpp);
}

int CSWDLDevCtrl::isChecksumValid()
{
    for (unsigned short i = 0; i < m_lines.count(); i++) {
        const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
        if (line.begin() == line.find(CHBString(sMetafileCRC))) {
            CHBString checksum = line.mid(line.length() - 14);
            return checksum == sSkip ||
                   checksum == dataContainer->metaInfoFile()
                                   ->value(CSwdlString(sCommon), CSwdlString(sMetafilechecksum))
                                   .c_str();
        }
    }
    return 0;
}

void CSWDLDevCtrl::requestSetDeviceInfo(const CSwdlDeviceInfo &info)
{
    CHBTrace trace(&tiSetDeviceInfo);
    CSwdlRequestGuard guard(sRequestSetDeviceInfo);
    CSPHSWDownloadStubDebug::requestSetDeviceInfo(info);
    CASWDLDeviceTable *table = dataContainer->deviceTable();
    CHBString suffix = info.m_name.mid(info.m_name.length() - info.m_device.length());
    int instance = -1;
    sscanf(suffix.c_str(), sNumber, &instance);
    CASWDLDeviceEntry *entry = table->find(CSwdlString(info.m_device), instance);
    entry->setInfo(info);
    setDeviceInfo(entry->info());
}
