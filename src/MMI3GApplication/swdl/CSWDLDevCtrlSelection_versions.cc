/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN17CSwdlFileLineListC1Eii=0x0860f394 _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN18CSwdlErrorFlagListC1Eii=0x0860f3b4 _ZN18CSwdlErrorFlagListD1Ev=0x0860cac4 _ZN16CSwdlFileContentC1Ei=0x086c4c4c _ZN16CSwdlFileContentD1Ev=0x086c4c74 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sEquals[] __asm__("s_095a60b0");
extern const char sUnsigned[] __asm__("s_095a5d00");
extern const char sText0[] __asm__("s_095a5a54");
extern const char sBackslash[] __asm__("s_095a5a88");
extern const char sDefault[] __asm__("s_095a72d0");
extern const char sApplication[] __asm__("s_095a632c");
extern const char sInconsistent[] __asm__("s_095a72dc");
extern const char sConsistent[] __asm__("s_095a72f4");
extern const char sBootloader[] __asm__("s_095a6338");
extern const char sHBpersistenceSWDLMainUnitVersion2Txt[] __asm__("s_095a7308");
extern const char sText17[] __asm__("s_095a7334");
extern const char sExpectedImagesVersions[] __asm__("s_095a7338");
extern const char sExpectedMOSTVersions[] __asm__("s_095a7354");
extern const char sExpectedFileCopyVersions[] __asm__("s_095a7370");
extern const char sCRC[] __asm__("s_095a7390");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sVersion[] __asm__("s_095a7398");
extern const char sSpace[] __asm__("s_095a5ffc");
extern const char sText9d[] __asm__("s_095a73a4");
extern const char sConsistencyFileCRCCheckFails[] __asm__("s_095a73a8");
extern const char sConsistencyFileCRCOK[] __asm__("s_095a73d4");
extern const char sInconsistent2[] __asm__("s_095a73ec");
extern const char sConsistentSuccededWith[] __asm__("s_095a7404");

extern "C" int sscanf(const char *s, const char *format, ...) __asm__("FUN_0804b4d8");

class CSwdlFileContent {
public:
    CSwdlFileContent(int type);
    ~CSwdlFileContent();
    void add(const CSwdlString &text) __asm__("FUN_086c4da0");
    unsigned crc() const { return m_crc; }

private:
    int m_0[2];
    unsigned m_crc;
};

void CSWDLDevCtrlSelection::compareModule(const CSwdlString &line, unsigned short &, CSwdlFileLineList &inconsistent,
                                          CSwdlFileLineList &consistent, CSwdlErrorFlagList &flags)
{
    CHBTrace trace(&tiSelection);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    CSwdlFileLineList &versionLines = container->versionLines();
    unsigned short errors = 0;
    int pos = line.indexOf(sEquals, 0);
    if (pos != -1) {
        CSwdlString value = line.mid(pos + 1);
        value = value.trimmed();
        int version = 0;
        sscanf(value.c_str(), sUnsigned, &version);
        CSwdlString name = line.mid(0, pos).trimmed();
        CSwdlString module;
        CSwdlString text;
        CASWDLDeviceTable *devices = container->deviceTable();
        for (int i = 0; i < devices->count(); i++) {
            CASWDLDeviceEntry &device = (*devices)[i];
            for (int j = 0; j < device.moduleCount(); j++) {
                CASWDLModuleInfo &info = device.modules().at(j);
                module = sText0;
                module.append(device.name())
                    .append(sBackslash)
                    .append(info.name())
                    .append(sBackslash)
                    .append(info.instance())
                    .append(sDefault);
                text = sText0;
                text.append(device.name()).append(sBackslash).append(info.name()).append(sDefault);
                if ((module + sApplication).compare(name, 1) == 0) {
                    if (version != info.applicationVersion()) {
                        errors = errorFlags(device);
                        trace.error(sInconsistent, line.c_str(), info.applicationVersion(), errors);
                        if (versionLines.indexOf(device.name()) != -1)
                            errors |= 1024;
                        inconsistent.append(text + sApplication);
                        flags.append(errors);
                    } else {
                        if (trace.isEnabled(64))
                            trace.debug(sConsistent, line.c_str(), info.applicationVersion());
                        consistent.append(text + sApplication);
                    }
                    return;
                } else if ((module + sBootloader).compare(name, 1) == 0) {
                    if (version != info.bootloaderVersion()) {
                        errors = errorFlags(device);
                        trace.error(sInconsistent, line.c_str(), info.bootloaderVersion(), errors);
                        if (versionLines.indexOf(device.name()) != -1)
                            errors |= 1024;
                        inconsistent.append(text + sBootloader);
                        flags.append(errors);
                    } else {
                        if (trace.isEnabled(64))
                            trace.debug(sConsistent, line.c_str(), info.bootloaderVersion());
                        consistent.append(text + sBootloader);
                    }
                    return;
                }
            }
        }
    }
}

void CSWDLDevCtrlSelection::compareVersions(unsigned short &errors)
{
    CHBTrace trace(&tiSelection);
    unsigned short result = errors;
    int isValid = 0;
    CSwdlFileContent content(1);
    CSwdlInputFile file;
    if (file.open(sHBpersistenceSWDLMainUnitVersion2Txt, 0, 1)) {
        CSwdlFileLineList inconsistent(1, 1);
        CSwdlFileLineList consistent(1, 1);
        CSwdlErrorFlagList flags(1, 1);
        CSwdlString line;
        int isImages = 0;
        int isMost = 0;
        int isFileCopy = 0;
        int isCrc = 0;
        CSwdlString module;
        CSwdlString versionText;
        unsigned version = 0;
        int versionPos;
        int valuePos = -1;
        int modulePos = -1;
        while (file.readLine(line)) {
            if (!isCrc)
                content.add(line + sText17);
            line = line.trimmed();
            if (line.contains(sExpectedImagesVersions, 0)) {
                isImages = 1;
                isMost = 0;
                isFileCopy = 0;
                isCrc = 0;
            } else if (line.contains(sExpectedMOSTVersions, 0)) {
                isImages = 0;
                isMost = 1;
                isFileCopy = 0;
                isCrc = 0;
            } else if (line.contains(sExpectedFileCopyVersions, 0)) {
                isImages = 0;
                isMost = 0;
                isFileCopy = 1;
                isCrc = 0;
            } else if (line.contains(sCRC, 0)) {
                isImages = 0;
                isMost = 0;
                isFileCopy = 0;
                isCrc = 1;
            }
            if (isImages) {
                if (isMost)
                    hbAssert(5606, sCSWDLDevCtrlSelectionCpp);
                if (isFileCopy)
                    hbAssert(5607, sCSWDLDevCtrlSelectionCpp);
                if (isCrc)
                    hbAssert(5608, sCSWDLDevCtrlSelectionCpp);
                if (((versionPos = line.indexOf(sVersion, 0)) != -1 && (valuePos = line.indexOf(sEquals, 0)) != -1
                     && (modulePos = line.indexOf(sSpace, 0)) != -1) != 0) {
                    CSwdlString device = line.mid(0, modulePos);
                    device = device.trimmed();
                    if (device == CASWDownloadCtrlDataContainer::instance()->variant()->name()) {
                        module = line.mid(modulePos + 1, versionPos);
                        module = module.trimmed();
                        versionText = line.mid(valuePos + 1);
                        versionText = versionText.trimmed();
                        sscanf(versionText.c_str(), sUnsigned, &version);
                        if (!isExpectedVersion(module, version))
                            result |= 2;
                    }
                }
            } else if (isMost) {
                if (isImages)
                    hbAssert(5636, sCSWDLDevCtrlSelectionCpp);
                if (isFileCopy)
                    hbAssert(5637, sCSWDLDevCtrlSelectionCpp);
                if (isCrc)
                    hbAssert(5638, sCSWDLDevCtrlSelectionCpp);
                compareModule(line, result, inconsistent, consistent, flags);
            } else if (isFileCopy) {
                if (isImages)
                    hbAssert(5645, sCSWDLDevCtrlSelectionCpp);
                if (isMost)
                    hbAssert(5646, sCSWDLDevCtrlSelectionCpp);
                if (isCrc)
                    hbAssert(5647, sCSWDLDevCtrlSelectionCpp);
                compareFile(line, result);
            } else if (isCrc) {
                if (!line.isEmpty() && line != sCRC) {
                    unsigned crc = 0;
                    isValid = sscanf(line.c_str(), sText9d, &crc) == 1 && crc == content.crc();
                    if (!isValid)
                        trace.error(sConsistencyFileCRCCheckFails, crc, content.crc(), line.c_str());
                    else
                        trace.info(sConsistencyFileCRCOK);
                }
            }
        }
        if (inconsistent.count() != flags.count())
            hbAssert(5675, sCSWDLDevCtrlSelectionCpp);
        for (int i = 0; i < inconsistent.count(); i++) {
            int index = consistent.indexOf(inconsistent.at(i));
            if (index == -1) {
                trace.error(sInconsistent2, inconsistent.at(i).c_str(), flags[i]);
                result |= flags[i];
            } else {
                trace.info(sConsistentSuccededWith, inconsistent.at(i).c_str(), flags[i],
                           consistent.at(index).c_str());
            }
        }
    } else {
        return;
    }
    if (isValid)
        errors = result;
    else
        errors |= 256;
}
