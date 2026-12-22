/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-defer-pop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CSWStringC1EPKc=0x08609af8 _ZN9CSWStringD1Ev=0x08609ae0 _ZN15CGSwdlFlashBaseC1Ev=0x086de010 _ZN15CGSwdlFlashBaseD1Ev=0x086de0a0 _ZN11CASWDLImageC1ERKS_=0x086ab898 _ZN13CSWFileReaderC1Ev=0x086e6200 _ZN13CSWFileReaderD1Ev=0x086e6554 _ZN9CSWStringC1ERK9CHBString=0x08609b1c _ZN9CSWStringC1Ev=0x08609ac0 __udivsi3_i4=0x0804a33c */
#include "CASWDLImageManager.h"
#include "CASWDownloadCtrlDataContainerCore.h"
#include "CGSwdlFlashBase.h"
#include "CHBTrace.h"
#include "CSWDeviceList.h"
#include "CSWFile.h"
#include "CSWStringList.h"

void *fillMemory(void *memory, int value, unsigned size) __asm__("FUN_0804b7cc");
unsigned textLength(const char *text) __asm__("FUN_0804cc08");
int compareTexts(const char *left, const char *right, unsigned size) __asm__("FUN_0804b44c");
unsigned fpgaVersion(unsigned address) __asm__("FUN_086d22f4");
unsigned ifsVersion(unsigned address) __asm__("FUN_086d2078");
CASWDownloadCtrlDataContainer *swdlContainer() __asm__("FUN_08681224");

extern const CHBTraceInfo s_traceOldIfsRoot __asm__("d_09ce4c60");
extern const CHBTraceInfo s_traceUpdated __asm__("d_09ce4c6c");
extern const CHBTraceInfo s_traceOverlapping __asm__("d_09ce4c78");
extern const CHBTraceInfo s_traceOverwritten __asm__("d_09ce4c84");
extern const CHBTraceInfo s_traceRemoveHeader __asm__("d_09ce4c90");
extern const CHBTraceInfo s_traceMoved __asm__("d_09ce4c9c");
extern const CHBTraceInfo s_traceAppOk __asm__("d_09ce4cb4");
extern const CHBTraceInfo s_traceEmergencyAppOk __asm__("d_09ce4cc0");
extern const CHBTraceInfo s_traceEmergencyIfs __asm__("d_09ce4ccc");

extern const CHBTraceInfo s_traceConsistency __asm__("d_09ce4cd8");
extern const char s_skipCheck[] __asm__("s_095c2918");
extern const char s_ignoreFile[] __asm__("s_095c2934");
extern const char s_notAtBorder[] __asm__("s_095c2a4c");
extern const char s_inconsistent[] __asm__("s_095c2a84");
extern const char s_overlapping[] __asm__("s_095c2abc");
extern const char s_imageStart[] __asm__("s_095c2954");
extern const char s_none[] __asm__("d_095c2968");
extern const char s_open[] __asm__("s_095c296c");
extern const char s_imageLayout[] __asm__("s_095c2970");
extern const char s_close[] __asm__("s_095c2980");
extern const char s_missingLayout[] __asm__("s_095c2b00");
extern const char s_fpgaLayout[] __asm__("s_095c2984");
extern const char s_missingFpgaLayout[] __asm__("s_095c2998");
extern const char s_flashStart[] __asm__("s_095c29dc");
extern const char s_fpga[] __asm__("s_095c29f0");
extern const char s_application[] __asm__("s_095c29f8");
extern const char s_missingFpgaInfo[] __asm__("s_095c2a10");
extern const char s_removeFailed[] __asm__("s_095c278c");
extern const char s_removed[] __asm__("s_095c27b0");
extern const char s_signature[] __asm__("s_095c27c8");
extern const char s_skipEraseHeaders[] __asm__("s_095c2b44");
extern const CHBTraceInfo s_traceEraseHeaders __asm__("d_09ce4ce4");
extern const char s_skipErase[] __asm__("s_095c27d4");
extern const char s_noVersion[] __asm__("s_095c27f0");
extern const char s_noFpgaVersion[] __asm__("s_095c2808");
extern const char s_ifsNotChecked[] __asm__("s_095c2828");
extern const char s_fpgaNotChecked[] __asm__("s_095c285c");
extern const char s_overwritesRoot[] __asm__("s_095c2890");
extern const char s_wouldOverwrite[] __asm__("s_095c28b4");

struct EfsUnitInfo {
    unsigned m_magic;
    unsigned m_4[3];
};

struct EfsUnitLogi {
    unsigned m_magic;
    unsigned m_4[5];
};

struct EfsBootInfo {
    short m_size;
    short m_2;
    char m_signature[20];
};

static inline unsigned alignedSize(unsigned size, unsigned sector)
{
    if (size % sector)
        return (size / sector + 1) * sector;
    return size / sector * sector;
}

bool CASWDLImageManager::areImagesOverlapping(const CASWDLImage &first, const CASWDLImage &second)
{
    CHBTrace trace(&s_traceOverlapping);
    CGSwdlFlashBase flash;
    unsigned sector = flash.sectorSize();
    unsigned firstSize = alignedSize(first.m_size, sector);
    unsigned secondSize = alignedSize(second.m_size, sector);
    if (first.m_address < second.m_address + secondSize
        && second.m_address + secondSize <= first.m_address + firstSize)
        return true;
    if (first.m_address <= second.m_address && second.m_address < first.m_address + firstSize)
        return true;
    if (second.m_address <= first.m_address && first.m_address < second.m_address + secondSize
        && second.m_address < first.m_address + firstSize
        && first.m_address + firstSize <= second.m_address + secondSize)
        return true;
    return false;
}

bool CASWDLImageManager::removeHeader(unsigned address)
{
    CHBTrace trace(&s_traceRemoveHeader);
    char buffer[256];
    fillMemory(buffer, 0, sizeof buffer);
    CGSwdlFlashBase flash;
    int error = flash.rawIo(CGSwdlFlashBase::Write, address, sizeof buffer, buffer);
    if (error) {
        trace.error(s_removeFailed, address, error);
        return false;
    }
    trace.info(s_removed, address);
    return true;
}

bool CASWDLImageManager::isImageHeader(unsigned address)
{
    CGSwdlFlashBase flash;
    EfsUnitInfo unit;
    if (flash.rawIo(CGSwdlFlashBase::Read, address, sizeof unit, &unit))
        return false;
    if ((unit.m_magic & 0xffffff) != 0x4c0010)
        return false;
    EfsUnitLogi logi;
    if (flash.rawIo(CGSwdlFlashBase::Read, address + 16, sizeof logi, &logi))
        return false;
    if (logi.m_magic != 0x10018)
        return false;
    EfsBootInfo boot;
    if (flash.rawIo(CGSwdlFlashBase::Read, address + 40, sizeof boot, &boot))
        return false;
    if (boot.m_size != 24 || compareTexts(boot.m_signature, s_signature, textLength(s_signature)))
        return false;
    return true;
}

CASWDLImage CASWDLImageManager::getOldIfsRoot()
{
    CHBTrace trace(&s_traceOldIfsRoot);
    unsigned address = 0xffffffff;
    int index = -1;
    for (unsigned short i = 0; i < m_old.count(); i++) {
        if (m_old.image(i).m_type == CASWDLImage::IfsRoot
            && m_old.image(i).m_address < address) {
            address = m_old.image(i).m_address;
            index = i;
        }
    }
    return m_old.image(index);
}

bool CASWDLImageManager::isInNewImage(unsigned address)
{
    for (int i = 0; i < m_new.count(); i++) {
        if (m_new.image(i).m_address <= address && address <= m_new.image(i).m_address + m_new.image(i).m_size)
            return true;
    }
    return false;
}

bool CASWDLImageManager::eraseOrphanedImageHeaders()
{
    if (swdlContainer()->iniFile()->isSet(CSWString(s_skipErase)))
        return true;
    CGSwdlFlashBase flash;
    bool clean = true;
    unsigned end = flash.flashSize();
    unsigned sector = flash.sectorSize();
    for (unsigned address = 0; address < end; address += sector) {
        if (!isInNewImage(address) && isImageHeader(address)) {
            removeHeader(address);
            clean = false;
        }
    }
    return clean;
}

bool CASWDLImageManager::isAppOk()
{
    CHBTrace trace(&s_traceAppOk);
    for (short i = 0; i < m_old.count(); i++) {
        if (m_old.image(i).m_type == CASWDLImage::Fpga) {
            if (!fpgaVersion(m_old.image(i).m_address))
                return false;
            return true;
        }
    }
    return false;
}

bool CASWDLImageManager::isEmergencyAppOk()
{
    CHBTrace trace(&s_traceEmergencyAppOk);
    bool ifsChecked = false;
    bool fpgaChecked = false;
    for (short i = 0; i < m_old.count(); i++) {
        if (m_old.image(i).m_type == CASWDLImage::EmergencyIfs) {
            if (!ifsVersion(m_old.image(i).m_address)) {
                trace.warning(s_noVersion);
                return false;
            }
            ifsChecked = true;
        } else if (m_old.image(i).m_type == CASWDLImage::EmergencyFpga) {
            if (!fpgaVersion(m_old.image(i).m_address)) {
                trace.warning(s_noFpgaVersion);
                return false;
            }
            fpgaChecked = true;
        }
    }
    if (!ifsChecked)
        trace.warning(s_ifsNotChecked);
    if (!fpgaChecked)
        trace.warning(s_fpgaNotChecked);
    return ifsChecked && fpgaChecked;
}

bool CASWDLImageManager::isNewEmergencyIfsOverwritingOldIfsRoot()
{
    CHBTrace trace(&s_traceEmergencyIfs);
    for (unsigned short i = 0; i < m_new.count(); i++) {
        if (m_new.image(i).m_type == CASWDLImage::EmergencyIfs) {
            CASWDLImage root = getOldIfsRoot();
            bool overlapping = areImagesOverlapping(m_new.image(i), root);
            if (overlapping)
                trace.info(s_overwritesRoot);
            return overlapping;
        }
    }
    return false;
}

bool CASWDLImageManager::isImageUpdated(const CSWString &name)
{
    CHBTrace trace(&s_traceUpdated);
    CSWModule *module = swdlContainer()->dataBase()->findModule(swdlContainer()->notifier()->mainUnit(), 0);
    for (int i = 0; i < module->m_versionCount; i++) {
        CSWModuleVersion &version = module->m_versions.version(i);
        if (name == version.name())
            return version.m_selected == 0;
    }
    return false;
}

bool CASWDLImageManager::checkIfOverwrittenImagesAreUpdated(const CASWDLImage &image)
{
    CHBTrace trace(&s_traceOverwritten);
    for (unsigned short i = 0; i < m_old.count(); i++) {
        if (image.m_name != m_old.image(i).m_name && areImagesOverlapping(image, m_old.image(i))
            && !isImageUpdated(m_old.image(i).m_name) && !isImageRemoved(m_old.image(i))) {
            trace.error(s_wouldOverwrite, m_old.image(i).m_name.c_str(), image.m_name.c_str());
            return false;
        }
    }
    return true;
}

bool CASWDLImageManager::isImageMoved(const CASWDLImage &image, int toNew)
{
    CHBTrace trace(&s_traceMoved);
    if (!isImageUpdated(image.m_name))
        return false;
    CASWDLImageList *images = toNew ? &m_new : &m_old;
    for (unsigned short i = 0; i < images->count(); i++) {
        if (image.m_name == images->image(i).m_name)
            return image.m_address != images->image(i).m_address;
    }
    return false;
}

bool CASWDLImageManager::checkConsistency(const CSWStringList &names)
{
    CHBTrace trace(&s_traceConsistency);
    m_error = 0;
    CASWDownloadCtrlDataContainer *container = swdlContainer();
    CSWFileReader reader;
    int skipped = container->iniFile()->isSet(CSWString(s_skipCheck)) || reader.exists(CSWString(s_ignoreFile), 0);
    if (skipped)
        return true;
    CGSwdlFlashBase flash;
    unsigned sector = flash.sectorSize();
    unsigned short i;
    for (i = 0; i < m_new.count(); i++) {
        unsigned address = m_new.at(i).m_address;
        if (address != address / sector * sector) {
            m_error = 7;
            trace.error(s_notAtBorder, i, m_new.at(i).m_address);
            return false;
        }
        if (isImageMoved(m_new.at(i), 0) && !checkIfOverwrittenImagesAreUpdated(m_new.at(i))) {
            m_error = 2;
            trace.error(s_inconsistent, i);
            return false;
        }
        for (unsigned short j = 0; j < m_new.count(); j++) {
            if (m_new.at(i).m_name != m_new.at(j).m_name && areImagesOverlapping(m_new.at(i), m_new.at(j))) {
                m_error = 1;
                trace.error(s_overlapping, m_new.at(i).m_name.c_str(), i, m_new.at(j).m_name.c_str(), j);
                return false;
            }
        }
    }
    CSWIniFile *iniFile = container->iniFile();
    CSWString section;
    CSWString key(s_imageStart);
    for (i = 0; i < names.count(); i++) {
        section = CSWString(s_none);
        {
            CSWString name(names.at(i));
            section << CSWString(s_open) << container->notifier()->mainUnit() << CSWString(s_imageLayout) << name
                    << CSWString(s_close);
        }
        if (iniFile->value(section, key).empty()) {
            trace.error(s_missingLayout, names.at(i).c_str(), section.c_str(), key.c_str());
            m_error = 4;
            return false;
        }
    }
    if (names.count() > 0) {
        section = CSWString(s_none);
        section << CSWString(s_open) << container->notifier()->mainUnit() << CSWString(s_fpgaLayout);
        if (iniFile->value(section, key).empty()) {
            trace.error(s_missingFpgaLayout, section.c_str(), key.c_str());
            m_error = 5;
            return false;
        }
        key = CSWString(s_flashStart);
        section = CSWString(s_none);
        section << CSWString(s_open) << container->notifier()->mainUnit() << CSWString(s_fpga)
                << container->notifier()->train() << CSWString(s_application);
        if (iniFile->value(section, key).empty()) {
            trace.error(s_missingFpgaInfo, section.c_str(), key.c_str());
            m_error = 6;
            return false;
        }
    }
    return true;
}

bool CASWDLImageManager::eraseUnusedImageHeaders()
{
    CHBTrace trace(&s_traceEraseHeaders);
    bool isOk = true;
    if (swdlContainer()->iniFile()->isSet(CSWString(s_skipEraseHeaders)))
        return true;
    for (unsigned short i = 0; i < m_old.count(); i++) {
        if (isImageRemoved(m_old.at(i)) || isImageMoved(m_old.at(i), 1)) {
            if (!removeHeader(m_old.at(i).m_address)) {
                m_error = 8;
                isOk = false;
            }
        }
    }
    return isOk;
}
