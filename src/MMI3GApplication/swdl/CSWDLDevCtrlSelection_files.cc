/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN15CSwdlStringListD1Ev=0x0804d4b0 _ZN12CSwdlIntListD1Ev=0x0804d504 _ZN13CSwdlByteListC1Ev=0x08085636 _ZN13CSwdlByteListD1Ev=0x0808588c _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 sscanf=0x0804b4d8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN14CSwdlInputFileC1Ev=0x086e6200 _ZN14CSwdlInputFileD1Ev=0x086e6554 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc _ZN17CSwdlFileLineListD1Ev=0x0860caa4 _ZN12CSwdlFileCrcC1Ei=0x08c7cd80 _ZN12CSwdlFileCrcD1Ev=0x08c7cdc0 _ZN16CSwdlVersionListD1Ev=0x085569d4 */
#include "CHBTrace.h"
#include "CASWDownloadCtrlDataContainerClient.h"
#include "CSWDLDevCtrlSelection.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiSelection __asm__("d_09ce3138");

extern const char sDIR[] __asm__("s_095a5cfc");
extern const char sUnsigned[] __asm__("s_095a5d00");
extern const char sSlash[] __asm__("s_095a5d04");
extern const char sTODO[] __asm__("s_095a5ee4");
extern const char sTextd70[] __asm__("s_095a5eec");
extern const char sTextc9d[] __asm__("s_095a5f18");
extern const char sStartmedium[] __asm__("s_095a5f44");
extern const char sMetafileCRC[] __asm__("s_095a5fd8");
extern const char sCommon[] __asm__("s_095a5bd0");
extern const char sMetafilechecksum[] __asm__("s_095a5fe8");
extern const char sSpace[] __asm__("s_095a5ffc");
extern const char sSkip[] __asm__("s_095a6000");
extern const char sAssemblyID[] __asm__("s_095a6008");
extern const char sAssemblyID2[] __asm__("s_095a6018");
extern const char s0[] __asm__("s_095a6024");
extern const char sBackslash[] __asm__("s_095a5a88");
extern const char sOpen[] __asm__("s_095a602c");
extern const char sClose[] __asm__("s_095a6030");
extern const char sNeedMuIocBoloMode[] __asm__("s_095a6034");
extern const char sPhase3Device[] __asm__("s_095a6048");
extern const char sPhase3[] __asm__("s_095a6068");
extern const char sTrue[] __asm__("s_095a6058");
extern const char sY[] __asm__("s_095a6060");
extern const char sN[] __asm__("s_095a6064");
extern const char sEquals[] __asm__("s_095a60b0");
extern const char sVersionSkipConsistencyCheckFor[] __asm__("s_095a60b4");
extern const char sText168[] __asm__("s_095a60dc");
extern const char sFSCNotAvailableSkipConsistencyCheckFor[] __asm__("s_095a60e8");
extern const char sHWSkipConsistencyCheckFor[] __asm__("s_095a611c");
extern const char sInconsistent[] __asm__("s_095a6144");
extern const char sSss[] __asm__("s_095a615c");
extern const char sMU93[] __asm__("s_095a6164");
extern const char sMU94[] __asm__("s_095a616c");
extern const char sCheckImageVersionFailed[] __asm__("s_095a6174");
extern const char sCSWDLDevCtrlSelectionCpp[] __asm__("s_095a59a4");
extern const char sCRC[] __asm__("s_095a6194");
extern const char sSkipCrcTrue[] __asm__("s_095a619c");
extern const char sNewline[] __asm__("s_095a61ac");
extern const char sText27[] __asm__("s_095a61b0");
extern const char sText47[] __asm__("s_095a61b4");
extern const char sText141[] __asm__("s_095a61b8");
extern const char sText85d[] __asm__("s_095a5aa0");
extern const char sWaitingForDevice[] __asm__("s_095a61c0");
extern const char sCheckingForConnectionModules[] __asm__("s_095a61e0");
extern const char sText121[] __asm__("s_095a620c");
extern const char sCheckingForConnectionSucceeded[] __asm__("s_095a6214");
extern const char sCheckingForConnectionFailed[] __asm__("s_095a623c");
extern const char sIsNotConnected[] __asm__("s_095a6264");

extern "C" int sscanf(const char *s, const char *format, ...);
extern "C" int strcmp(const char *a, const char *b);

CSwdlStringList collectDevices() __asm__("FUN_0862abcc");
CSwdlIntList collectModuleVersions(const unsigned char &device, const unsigned char &module) __asm__("FUN_0862b200");
CSwdlStringList collectModules(const unsigned char &device, CSwdlByteList &instances) __asm__("FUN_0862b43c");

class CSwdlFileCrc {
public:
    CSwdlFileCrc(int type);
    ~CSwdlFileCrc();
    void add(unsigned char value) __asm__("FUN_08c7cdf4");
    unsigned value() const { return m_value; }

private:
    int m_0[2];
    unsigned m_value;
};

void CSWDLDevCtrlSelection::createDirectory(const CSwdlString &path, int user)
{
    CSwdlOutputFile file;
    if (user) {
        file.removeFiles(path);
        file.removeDirectory(path);
    } else {
        CSwdlInputFile directory;
        directory.openDirectory(path);
        CSwdlString name;
        CSwdlString type;
        while (directory.readDirectory(name, type)) {
            if (type == sDIR) {
                unsigned number = 0;
                if (sscanf(name.c_str(), sUnsigned, &number) == 1) {
                    CSwdlString text;
                    text.append(number);
                    if (text == name) {
                        file.removeFiles(path + sSlash + name);
                        file.removeDirectory(path + sSlash + name);
                    }
                }
            }
        }
    }
}

void CSWDLDevCtrlSelection::readStartMedium()
{
    CHBTrace trace(&tiSelection);
    int medium = -1;
    for (unsigned short i = 0; i < m_updateLines.count(); i++) {
        CHBString &line = m_updateLines[i];
        if (line.at(0) == '[') {
            CHBStringIterator it = line.find(sTODO);
            if (it != line.end()) {
                char device[32];
                unsigned deviceInstance;
                char module[32];
                unsigned moduleInstance = 0;
                char variant[32];
                char file[32];
                char comment[32];
                char state[32];
                unsigned number = 0;
                comment[0] = 0;
                state[0] = 0;
                if (sscanf(line.c_str(), sTextd70, device, &deviceInstance,
                           module, &moduleInstance, variant, file, state, &number, comment) != 9) {
                    comment[0] = 0;
                    sscanf(line.c_str(), sTextc9d, device, &deviceInstance,
                           module, &moduleInstance, variant, file, state, &number);
                }
                int current = mediumNumber(CSwdlString(device), CSwdlString(module));
                if ((medium == -1 || current < medium) != 0)
                    medium = current;
            }
        }
    }
    if (medium == -1)
        medium = 1;
    trace.info(sStartmedium, medium);
    CASWDownloadCtrlDataContainer::instance()->setStartMedium(medium);
}

int CSWDLDevCtrlSelection::isMetaInfoValid(CHBString &medium)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int isValid = 0;
    CHBString text;
    for (unsigned short i = 0; i < m_updateLines.count(); i++) {
        const CHBString &line = ((const CSwdlStringList &)m_updateLines)[i];
        if (line.begin() == line.find(CHBString(sMetafileCRC))) {
            CSwdlString expected = container->metaInfoFile()->value(sCommon, sMetafilechecksum);
            CHBString value = line.mid(line.length() - 14);
            text = (expected + CSwdlString(sSpace) + CSwdlString(value.c_str())).c_str();
            isValid = (value == CHBString(sSkip) || value == CHBString(expected.c_str()));
        } else if (line.begin() == line.find(CHBString(sAssemblyID))) {
            CSwdlString expected = container->metaInfoFile()->value(sCommon, sAssemblyID2);
            expected = expected.toLower();
            CSwdlString value(line.mid(line.length() - 13));
            value = value.toLower();
            if (value == s0)
                continue;
            return value == expected;
        }
    }
    medium = text;
    return isValid;
}

int CSWDLDevCtrlSelection::isThirdPhaseDevice(const CHBString &device, const CSwdlStringList &lines)
{
    CHBTrace trace(&tiSelection);
    CHBStringIterator end = device.find(CHBString(sBackslash));
    CHBString name = device.left(end);
    CASWDLIniFile *metaInfo = CASWDownloadCtrlDataContainer::instance()->metaInfoFile();
    CSwdlString value = metaInfo->value(CSwdlString(sOpen) + CSwdlString(name.c_str()) + CSwdlString(sClose),
                                        CSwdlString(sNeedMuIocBoloMode));
    CHBString text = CHBString(sPhase3Device) + name;
    int isThirdPhase = 0;
    for (int i = 0; i < lines.count(); i++) {
        if (lines[i] == text) {
            isThirdPhase = 1;
            break;
        }
    }
    if (trace.isEnabled(64))
        trace.debug(sPhase3, name.c_str(), (value == sTrue) | isThirdPhase ? sY : sN, text.c_str(),
                    isThirdPhase);
    return value == sTrue || isThirdPhase;
}

void CSWDLDevCtrlSelection::compareFile(const CSwdlString &line, unsigned short &errors)
{
    CHBTrace trace(&tiSelection);
    int first = line.indexOf(CSwdlString(sSpace), 0);
    if (first == -1)
        return;
    int second = line.indexOf(CSwdlString(sSpace), first + 1);
    int equals = line.indexOf(CSwdlString(sEquals), 0);
    if ((second == -1 || equals == -1) != 0)
        return;
    CSwdlString code = line.mid(0, first).trimmed();
    CSwdlString hardware = line.mid(first + 1, second).trimmed();
    CSwdlString file = line.mid(second + 1, equals).trimmed();
    CSwdlString number = line.mid(equals + 1).trimmed();
    unsigned expected = 0;
    if (sscanf(number.c_str(), sUnsigned, &expected) != 1) {
        if (trace.isEnabled(64))
            trace.debug(sVersionSkipConsistencyCheckFor, line.c_str());
        return;
    }
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (code != sText168) {
        unsigned codeVersion = 0;
        sscanf(code.c_str(), sUnsigned, &codeVersion);
        CSwdlVersionList codes = container->activationCodes();
        if (codes.indexOf(codeVersion) == -1) {
            if (trace.isEnabled(64))
                trace.debug(sFSCNotAvailableSkipConsistencyCheckFor, line.c_str());
            return;
        }
    }
    if (hardware != container->variant()->name() && hardware != s0) {
        if (trace.isEnabled(64))
            trace.debug(sHWSkipConsistencyCheckFor, line.c_str(), container->variant()->name().c_str());
        return;
    }
    unsigned current = container->metaInfo()->fileVersion(file.string(), 0, noText);
    unsigned stored = container->metaInfo()->fileVersion(file.string(), 1, noText);
    if (current != expected && stored != expected) {
        trace.error(sInconsistent, line.c_str(), stored, current);
        if (file.indexOf(CSwdlString(sSss), 0) != -1)
            errors |= 32;
        else
            errors |= 4096;
    }
}

int CSWDLDevCtrlSelection::isExpectedVersion(const CSwdlString &module, unsigned version)
{
    CHBTrace trace(&tiSelection);
    if (strcmp(module.c_str(), "ifs-root") == 0)
        version = IFS_ROOT_VERSION;
    else if (strcmp(module.c_str(), "efs-system") == 0)
        version = EFS_SYSTEM_VERSION;
    CSwdlStringList devices = collectDevices();
    CSwdlByteList instances;
    for (int i = 0; i < devices.count(); i++) {
        CHBString &device = devices[i];
        if (((device.find(CHBString(sMU93)) == device.begin() || device.find(CHBString(sMU94)) == device.begin())
             && device.length() == 6) != 0) {
            CSwdlStringList modules = collectModules(i, instances);
            for (int j = 0; j < modules.count(); j++) {
                if (modules[j] == CHBString(module.c_str())) {
                    CSwdlIntList versions = collectModuleVersions(i, j);
                    if (versions.value(1) == version)
                        return 1;
                }
            }
        }
    }
    trace.error(sCheckImageVersionFailed, module.c_str(), version);
    return 0;
}

int CSWDLDevCtrlSelection::writeFile(CSwdlFileLineList &lines, const CSwdlString &path)
{
    if (lines.count() == 0)
        hbAssert(5106, sCSWDLDevCtrlSelectionCpp);
    CSwdlFileCrc crc(1);
    for (int i = 0; i < lines.count(); i++) {
        const CSwdlString &line = ((const CSwdlFileLineList &)lines)[i];
        if ((line.contains(CSwdlString(sCRC), 0) || line == sSkipCrcTrue) != 0)
            continue;
        for (unsigned j = 0; j < line.length(); j++)
            crc.add(line.at(j));
    }
    checkFlashWritable();
    CSwdlOutputFile file;
    if (file.open(path, 1)) {
        CSwdlString text;
        text.append(CSwdlString(sCRC)).setFormat(0).append(crc.value()).append(CSwdlString(sNewline));
        if (!file.write(text))
            return 0;
        for (int i = 0; i < lines.count(); i++) {
            if ((lines[i].contains(CSwdlString(sCRC), 0) || lines[i] == sSkipCrcTrue) == 0) {
                if (!file.write(lines[i]))
                    return 0;
            }
        }
        return file.close();
    }
    return 0;
}

int CSWDLDevCtrlSelection::findMedium(CHBString &name)
{
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    int error = container->downloadQueue()->errorOfTarget(0xffff);
    if (error == 31) {
        name = noText;
        CSwdlFileLineList variants = container->missingVariants();
        for (int i = 0; i < variants.count(); i++)
            name.append(CHBString(sText27) + variants.at(i).string() + CHBString(sText47));
        name.append(CHBString(sText27) + container->variantName().string() + CHBString(sText27));
        return 9;
    }
    if (error == 32 || error == 33) {
        name = noText;
        CSwdlFileLineList regions = container->missingRegions();
        for (int i = 0; i < regions.count(); i++)
            name.append(CHBString(sText27) + regions.at(i).string() + CHBString(sText47));
        name.append(CHBString(sText27) + container->regionName().string() + CHBString(sText27));
        return 10;
    }
    if (error == 2) {
        name.format(sText141, container->failedDevices(), noText);
        return 4;
    }
    if (error == 6 || error == 7) {
        name = noText;
        return 6;
    }
    return 3;
}

int CSWDLDevCtrlSelection::isConnected(const CHBString &device)
{
    CHBTrace trace(&tiSelection);
    char name[32];
    unsigned instance;
    char module[32];
    unsigned moduleInstance = 0;
    char variant[32];
    char file[32];
    const CSwdlStringList &disconnected = CSPHSwdlSelectionStub::disconnectedDevices();
    int isDownloadActive = CSPHSwdlSelectionStub::isDownloadActive();
    sscanf(device.c_str(), sText85d, name, &instance, module, &moduleInstance, variant,
           file);
    trace.info(sWaitingForDevice, name, instance, module, variant);
    CASWDownloadCtrlDataContainer *container = CASWDownloadCtrlDataContainer::instance();
    if (container->setWaitingDevice(CSwdlString(name)))
        CSPSwdlPresCtrlClient::showWaiting();
    CASWDLDeviceTable *devices = container->deviceTable();
    for (int i = 0; i < devices->count(); i++) {
        CASWDLDeviceEntry &entry = devices->at(i);
        if (trace.isEnabled(64))
            trace.debug(sCheckingForConnectionModules, entry.name().c_str(), entry.instance(),
                        entry.modules().count());
        if ((entry.name() == name && instance == entry.instance()) != 0) {
            int isConnected = 1;
            if (isDownloadActive && disconnected.count() > 0) {
                CHBString text;
                text.format(sText121, name, instance);
                for (int j = 0; j < disconnected.count(); j++) {
                    if (disconnected.at(j) == text) {
                        isConnected = 0;
                        break;
                    }
                }
            }
            if (isConnected) {
                if (trace.isEnabled(64))
                    trace.debug(sCheckingForConnectionSucceeded, entry.name().c_str(), instance);
            } else {
                if (trace.isEnabled(64))
                    trace.debug(sCheckingForConnectionFailed, entry.name().c_str(), instance);
            }
            return isConnected;
        }
    }
    trace.warning(sIsNotConnected, device.c_str());
    return 0;
}
