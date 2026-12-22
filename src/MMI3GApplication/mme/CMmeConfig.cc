/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 d_09a31390=0x09a31390 _ZTV10CMmeConfig=0x094feda8 _ZN14CMmeDeviceListC1Ev=0x083e741c _ZN10CMmeConfigC1Ev=0x083e7828 */
#include "CHBJob.h"

extern const char sDeviceName[] __asm__("s_094fedb8");
extern const char sQdbConfigFile[] __asm__("s_094fedc8");
extern const char sLibrarySection[] __asm__("s_094feddc");
extern const char sMmeSection[] __asm__("s_094fede8");
extern const char sTemporarySection[] __asm__("s_094fedec");
extern const char sIcuDataFile[] __asm__("s_094fedf4");
extern const char sImplementationName[] __asm__("s_094fee0c");
extern const char sConfigSource[] __asm__("s_094fee18");
extern const CHBString noSection __asm__("d_09a6b4c0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

CMmeConfig::CMmeConfig()
    : m_deviceName(sDeviceName), m_qdbConfigFile(sQdbConfigFile), m_librarySection(sLibrarySection),
      m_mmeSection(sMmeSection), m_temporarySection(sTemporarySection), m_icuDataFile(sIcuDataFile), m_alwaysUseIcu(1),
      m_ripQueueSize(0), m_useAudioManagement(1), m_implementationName(sImplementationName), m_logDevType(199), m_logDevInstance(1),
      m_mmePriority(1), m_reportDeletedFiles(0), m_cleanupCopyQueue(0)
{
}

void CMmeConfig::setQdbSection(int index, const char *name)
{
    switch (index) {
    case 0:
        m_librarySection = CHBString(name);
        break;
    case 1:
        m_mmeSection = CHBString(name);
        break;
    case 2:
        m_temporarySection = CHBString(name);
        break;
    case 3:
        m_customSection = CHBString(name);
        break;
    }
}

const CHBString &CMmeConfig::qdbSection(int index)
{
    switch (index) {
    case 0:
        return m_librarySection;
    case 1:
        return m_mmeSection;
    case 2:
        return m_temporarySection;
    case 3:
        return m_customSection;
    }
    return noSection;
}

const CMmeDevice &CMmeConfig::device(int index) const
{
    if (index >= m_devices.count())
        hbAssertFailed(109, sConfigSource);
    return m_devices[index];
}
