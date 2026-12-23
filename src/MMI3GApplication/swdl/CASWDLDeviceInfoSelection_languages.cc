/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLDeviceInfoSelection.h"

int scanText(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");
extern const char sEmpty[] __asm__("s_095b2150");
extern const char sDir[] __asm__("s_095b21ec");
extern const char sText[] __asm__("s_095b21cc");

void CASWDLDeviceInfoSelection::requestGetLanguages()
{
    CHBList<CHBString> languages;
    unsigned char current = 0;
    unsigned char target = 0;
    int isTargetFound = 0;
    bool hasDevice;
    if (m_device.isEmpty())
        hasDevice = false;
    else
        hasDevice = true;
    if (hasDevice) {
        const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
        metaInfo->rewind();
        int section;
        while ((section = metaInfo->findNext(m_device, CSwdlString(sEmpty), -1, CSwdlString(sEmpty), CSwdlString(sDir))) != -1) {
            CSwdlString name = metaInfo->sectionName(section);
            char device[32];
            char module[32];
            char language[32];
            char type[32];
            unsigned hardware = 0;
            scanText(name.c_str(), sText, device, module, &hardware, language, type);
            if (indexOf(languages, CHBString(language)) == -1)
                languages.append(CHBString(language));
        }
        const CASWDLFileCopyInfoVector &infos = *dataContainer->fileCopyManager()->infos();
        for (int i = 0; i < infos.count(); i++) {
            const CASWDLFileCopyInfo &info = infos[i];
            if (m_device == info.m_device) {
                int index = indexOf(languages, info.m_14c);
                if (index < 0) {
                    languages.append(info.m_14c);
                    current = languages.count() - 1;
                } else {
                    current = index;
                }
                if (!info.m_1ac) {
                    isTargetFound = 1;
                    target = indexOf(languages, info.m_1c);
                } else if (!isTargetFound) {
                    if (info.m_1c == info.m_14c)
                        target = indexOf(languages, info.m_1c);
                }
            }
        }
    }
    dataContainer->fileCopyManager()->setImportedLanguages(languages);
    m_info->m_stub.responseGetLanguages(languages, current, target);
}
