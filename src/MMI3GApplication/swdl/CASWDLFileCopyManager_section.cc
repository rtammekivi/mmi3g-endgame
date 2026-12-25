/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN18CASWDLFileCopyInfoC1Ev=0x08640b4c _ZN18CASWDLFileCopyInfoD1Ev=0x0861fbf0 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN7CHBListImE6appendERKm=0x0806bec8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyManager.h"

template <> void CHBList<unsigned long>::append(const unsigned long &value);

extern const CHBTraceInfo traceFileCopyManager __asm__("d_09ce3638");
extern const char sEmpty[] __asm__("s_095b0a00");
extern const char sFormatUnsigned[] __asm__("s_095b0a5c");
extern const char sFormatHex[] __asm__("s_095b0af8");
extern const char sDir[] __asm__("s_095b0b74");
extern const char sFile[] __asm__("s_095b0b78");
extern const char sDefault[] __asm__("s_095b0b84");
extern const char sTrue[] __asm__("s_095b0c00");
extern const char sDel[] __asm__("s_095b0ff4");
extern const char sHDD[] __asm__("s_095b0ffc");
extern const char sCheck[] __asm__("s_095b1004");
extern const char sDeleteFile[] __asm__("s_095b105c");
extern const char sDeleteModule[] __asm__("s_095b1078");
extern const char sSemicolon[] __asm__("s_095b1600");
extern const char sVersion[] __asm__("s_095b1614");
extern const char sSource[] __asm__("s_095b161c");
extern const char sFileSize[] __asm__("s_095b1624");
extern const char sDestination[] __asm__("s_095b1630");
extern const char sDisplayName[] __asm__("s_095b163c");
extern const char sDeleteDestinationDir[] __asm__("s_095b1648");
extern const char sDeleteFiles[] __asm__("s_095b1668");
extern const char sDeleteModules[] __asm__("s_095b1680");
extern const char sIsDestinationInFFS[] __asm__("s_095b1690");
extern const char sIsDestinationInHDD[] __asm__("s_095b16a4");
extern const char sUpdateOnlyExisting[] __asm__("s_095b16b8");
extern const char sCheckPoint[] __asm__("s_095b16cc");
extern const char sCheckSumSize[] __asm__("s_095b16d8");
extern const char sCheckSum[] __asm__("s_095b16e8");
extern const char sCopyIfSourceDiffers[] __asm__("s_095b16f4");
extern const char sFileCount[] __asm__("s_095b1718");
extern const char sSectionWithLanguage[] __asm__("s_095b1724");
extern const char sSection[] __asm__("s_095b1744");
extern const char sCheckType[] __asm__("s_095b1764");
extern const char sSkipFileCopyCrc[] __asm__("s_095b1770");
extern const char sSkip[] __asm__("s_095b1780");
extern const char sCheckReadData[] __asm__("s_095b1788");
extern const char sFormatSize[] __asm__("s_095b179c");
extern const char sIgnoreHardwareIndex[] __asm__("s_095b17a4");
extern const char sAdded[] __asm__("s_095b17bc");
extern const char sNotAdded[] __asm__("s_095b17fc");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");

void CASWDLFileCopyManager::addSection(int section)
{
    CHBTrace trace(&traceFileCopyManager);
    const CSwdlMetaInfo *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfo();
    section = newestLicensedSection(section);
    if (section == -1)
        return;
    CSwdlString version = metaInfo->value(section, CSwdlString(sVersion));
    CSwdlString source = metaInfo->value(section, CSwdlString(sSource));
    CSwdlString fileSize = metaInfo->value(section, CSwdlString(sFileSize));
    CSwdlString destination = metaInfo->value(section, CSwdlString(sDestination));
    CSwdlString displayName = metaInfo->value(section, CSwdlString(sDisplayName));
    removeTrailingSlash(source);
    removeTrailingSlash(destination);
    CSwdlString target = finalizeTarget(destination);
    CSwdlString deleteDestinationDir = metaInfo->value(section, CSwdlString(sDeleteDestinationDir));
    CSwdlString deleteFiles = metaInfo->value(section, CSwdlString(sDeleteFiles));
    CSwdlString deleteModules = metaInfo->value(section, CSwdlString(sDeleteModules));
    CSwdlString isInFFS = metaInfo->value(section, CSwdlString(sIsDestinationInFFS));
    CSwdlString isInHDD = metaInfo->value(section, CSwdlString(sIsDestinationInHDD));
    CSwdlString updateOnlyExisting = metaInfo->value(section, CSwdlString(sUpdateOnlyExisting));
    CSwdlString checkPoint = metaInfo->value(section, CSwdlString(sCheckPoint));
    CSwdlString checksumSize = metaInfo->value(section, CSwdlString(sCheckSumSize));
    CSwdlString checksum = metaInfo->value(section, CSwdlString(sCheckSum));
    CSwdlString copyIfSourceDiffers = metaInfo->value(section, CSwdlString(sCopyIfSourceDiffers));
    CSwdlString fileCount = metaInfo->value(section, CSwdlString(sFileCount));
    CASWDLFileCopyInfo info;
    if (checkPoint.isEmpty())
        info.m_190 = 0x200000;
    else
        scanText(checkPoint.c_str(), sFormatUnsigned, &info.m_190);
    if (checksumSize.isEmpty())
        info.m_checksumSize = 0;
    else
        scanText(checksumSize.c_str(), sFormatUnsigned, &info.m_checksumSize);
    if (!checksum.isEmpty()) {
        unsigned index = 1;
        unsigned long value = 0;
        do {
            scanText(checksum.c_str(), sFormatHex, &value);
            info.m_checksums.append(value);
            CSwdlString key(sCheckSum);
            key << index;
            checksum = metaInfo->value(section, key);
            index++;
        } while (!checksum.isEmpty());
    }
    info.m_1b4 = copyIfSourceDiffers.compare(CSwdlString(sTrue), 1) == 0;
    CSwdlString name = metaInfo->sectionName(section);
    unsigned hardware = 0;
    unsigned language = 0;
    char device[32];
    char module[32];
    char variant[32];
    char type[32];
    if (scanText(name.c_str(), sSectionWithLanguage, device, module, &hardware, variant, type, &language) != 6)
        scanText(name.c_str(), sSection, device, module, &hardware, variant, type);
    int isDirectory = compareText(type, sDir) == 0;
    info.m_isDirectory = isDirectory;
    info.m_device = device;
    info.m_module = module;
    info.m_hardware = hardware;
    info.m_10 = displayName.toHBString();
    scanText(version.c_str(), sFormatUnsigned, &info.m_version);
    CSwdlString checkType = metaInfo->value(section, CSwdlString(sCheckType));
    if ((metaInfo->isSet(CSwdlString(sSkipFileCopyCrc)) || checkType.compare(CSwdlString(sSkip), 1) == 0) != 0)
        info.m_checkMode = 1;
    else if (checkType.compare(CSwdlString(sCheckReadData), 1) == 0)
        info.m_checkMode = 2;
    else
        info.m_checkMode = 3;
    info.m_130 = 0;
    info.m_138 = 0;
    if (isDirectory) {
        info.m_18 = variant;
        info.m_134 = sEmpty;
        info.m_14c = installedVariant(target.toHBString(), CHBString(variant));
        info.m_1c = info.m_14c;
    } else {
        info.m_18 = sDefault;
        info.m_134 = sEmpty;
        info.m_14c = sDefault;
        info.m_1c = sDefault;
    }
    readCompatibilityFile(target.toHBString(), info);
    info.m_150 = source.toHBString();
    scanText(fileSize.c_str(), sFormatSize, &info.m_154);
    if (fileCount.isEmpty())
        info.m_15c = 1;
    else
        scanText(fileCount.c_str(), sFormatUnsigned, &info.m_15c);
    info.setTargetPath(destination.toHBString());
    info.m_160 = deleteDestinationDir == sTrue;
    info.m_184 = (!isInFFS.isEmpty() && isInFFS != sTrue) || (!isInHDD.isEmpty() && isInHDD == sTrue)
                 || (isInFFS.isEmpty() && isInHDD.isEmpty());
    info.m_188 = updateOnlyExisting == sTrue;
    info.m_removeFiles.clear();
    info.m_removeModules.clear();
    if (!deleteFiles.isEmpty()) {
        int from = 0;
        int to = deleteFiles.indexOf(CSwdlString(sSemicolon), from);
        while (to >= 0) {
            if (from < to)
                info.m_removeFiles.append(finalizeTarget(deleteFiles.substr(from, to)).toHBString());
            from = to + 1;
            to = deleteFiles.indexOf(CSwdlString(sSemicolon), from);
        }
        info.m_removeFiles.append(finalizeTarget(deleteFiles.substr(from)).toHBString());
    }
    if (!deleteModules.isEmpty()) {
        int from = 0;
        int to = deleteModules.indexOf(CSwdlString(sSemicolon), from);
        while (to >= 0) {
            if (from < to)
                info.m_removeModules.append(deleteModules.substr(from, to).toHBString());
            from = to + 1;
            to = deleteModules.indexOf(CSwdlString(sSemicolon), from);
        }
        info.m_removeModules.append(deleteModules.substr(from).toHBString());
    }
    info.m_144 = installedVersion(versionedTarget(info).toHBString(), info.m_isDirectory, info.m_device);
    info.m_18c = 0;
    readDependencies(info, section);
    updateCheckMode(info);
    CSwdlMmiControl *mmiControl = CASWDownloadCtrlDataContainer::instance()->mmiControl();
    unsigned hardwareIndex = 0;
    bool isRejected = false;
    scanText(mmiControl->hardwareVersion().c_str(), sFormatUnsigned, &hardwareIndex);
    bool isIgnored = metaInfo->isSet(CSwdlString(sIgnoreHardwareIndex));
    if (isIgnored && isRejected)
        info.m_checkMode = 1;
    if (!contains(info)) {
        m_infos->append(info);
        if (trace.isEnabled(64))
            trace.debug(sAdded, info.m_device.c_str(), info.m_module.c_str(), info.m_isDirectory ? sDir : sFile, info.m_144,
                        info.m_version, info.m_14c.c_str(), info.m_18.c_str(), info.m_1ac, info.m_160 ? sDel : sEmpty,
                        info.m_184 ? sHDD : sEmpty, info.m_188 ? sCheck : sEmpty);
    } else {
        trace.error(sNotAdded, info.m_device.c_str(), info.m_module.c_str(), info.m_isDirectory ? sDir : sFile, info.m_144,
                    info.m_version, info.m_14c.c_str(), info.m_18.c_str(), info.m_1ac, info.m_160 ? sDel : sEmpty,
                    info.m_184 ? sHDD : sEmpty, info.m_188 ? sCheck : sEmpty, info.m_hardware, hardwareIndex);
    }
    for (int i = 0; i < info.m_removeFiles.count(); i++)
        trace.info(sDeleteFile, info.m_removeFiles[i].c_str());
    for (int i = 0; i < info.m_removeModules.count(); i++)
        trace.info(sDeleteModule, info.m_removeModules[i].c_str());
}
