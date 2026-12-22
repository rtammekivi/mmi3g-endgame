/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN27CASWDLInstalledModuleVectorD1Ev=0x0864b108 _ZN9CHBStringD1Ev=0x08077774 */
#include "CASWDLFileCopyInfo.h"
#include "CSwdlDataTarget.h"
#include "CSwdlTextCrc.h"

extern const CSwdlString infoDirectory __asm__("d_09ce3644");
extern const char sOpenBracket[] __asm__("s_095b1940");
extern const char sBackslash[] __asm__("s_095b1944");
extern const char sDir[] __asm__("s_095b1948");
extern const char sFile[] __asm__("s_095b194c");
extern const char sCloseBracket[] __asm__("s_095b1954");
extern const char sNewline[] __asm__("s_095b1958");
extern const char sInfoExtension[] __asm__("s_095b19b0");
extern const char sCrc[] __asm__("s_095b1974");
extern const char sFILE[] __asm__("s_095b19b8");

int CASWDLFileCopyInfoContainer::writeModule(CAWriteFFSDataTarget &file, const CASWDLInstalledModule &module, CSwdlTextCrc &crc)
{
    CSwdlString line;
    line << CSwdlString(sOpenBracket) << module.m_device << CSwdlString(sBackslash) << module.m_module
         << CSwdlString(sBackslash) << module.m_hardware << CSwdlString(sBackslash) << module.m_version << CSwdlString(sBackslash)
         << CSwdlString(module.m_isDirectory ? sDir : sFile) << CSwdlString(sCloseBracket) << module.m_path
         << CSwdlString(sNewline);
    crc.update(line);
    return file.writeText(line);
}

int CASWDLFileCopyInfoContainer::writeInfo(CAWriteFFSDataTarget &file, const CASWDLFileCopyInfo &info, CSwdlTextCrc &crc)
{
    CSwdlString line;
    line << CSwdlString(sOpenBracket) << CSwdlString(info.m_device) << CSwdlString(sBackslash) << CSwdlString(info.m_module)
         << CSwdlString(sBackslash) << info.m_hardware << CSwdlString(sBackslash) << CSwdlString(info.m_1c) << CSwdlString(sBackslash)
         << CSwdlString(info.m_isDirectory ? sDir : sFile) << CSwdlString(sCloseBracket) << CSwdlString(info.targetPath())
         << CSwdlString(sNewline);
    crc.update(line);
    return file.writeText(line);
}

CASWDLInstalledModule &CASWDLInstalledModule::operator=(const CASWDLInstalledModule &other)
{
    m_device = other.m_device;
    m_module = other.m_module;
    m_hardware = other.m_hardware;
    m_version = other.m_version;
    m_isDirectory = other.m_isDirectory;
    m_path = other.m_path;
    return *this;
}

int CASWDLFileCopyInfoContainer::remove(const CHBString &device, const CHBString &module)
{
    CSwdlString name = infoDirectory + CSwdlString(device) + CSwdlString(sInfoExtension);
    CASWDLInstalledModuleVector modules = readFile(name);
    CAWriteFFSDataTarget file;
    if (!file.makeDirectories(name) || !file.open(name, 1))
        return 0;
    CSwdlTextCrc crc(1);
    int isEmpty = 1;
    for (int i = 0; i < modules.count(); i++) {
        int isKept = modules[i].m_device == CSwdlString(device) && modules[i].m_module != CSwdlString(module);
        if (isKept) {
            isEmpty = 0;
            if (!writeModule(file, modules[i], crc))
                return 0;
        }
    }
    if (isEmpty) {
        file.close();
        file.remove(name);
        return 1;
    }
    CSwdlString line;
    (line << CSwdlString(sCrc)).setDecimal(0) << crc.value() << CSwdlString(sNewline);
    return file.write(line) && file.close();
}

int CASWDLFileCopyInfoContainer::add(const CASWDLFileCopyInfo &info)
{
    CSwdlString name = infoDirectory + CSwdlString(info.m_device) + CSwdlString(sInfoExtension);
    CASWDLInstalledModuleVector modules = readFile(name);
    CAWriteFFSDataTarget file;
    if (!file.makeDirectories(name) || !file.open(name, 1))
        return 0;
    CSwdlTextCrc crc(1);
    int isWritten = 0;
    for (int i = 0; i < modules.count(); i++) {
        int isReplaced = modules[i].m_device == CSwdlString(info.m_device) && modules[i].m_module == CSwdlString(info.m_module);
        if (isReplaced) {
            if (!isWritten && !writeInfo(file, info, crc))
                return 0;
            isWritten = 1;
        } else if (!writeModule(file, modules[i], crc)) {
            return 0;
        }
    }
    if (!isWritten && !writeInfo(file, info, crc))
        return 0;
    CSwdlString line;
    (line << CSwdlString(sCrc)).setDecimal(0) << crc.value() << CSwdlString(sNewline);
    return file.write(line) && file.close();
}

void CASWDLFileCopyInfoContainer::load()
{
    m_modules.clear();
    CAGetFFSDataTarget source;
    CSwdlString directory(infoDirectory);
    source.openDirectory(directory);
    CSwdlString name;
    CSwdlString type;
    while (source.readDirectory(name, type)) {
        if (type == sFILE && name.endsWith(CSwdlString(sInfoExtension))) {
            CASWDLInstalledModuleVector modules = readFile(directory + name);
            for (int i = 0; i < modules.count(); i++)
                m_modules.append(modules[i]);
        }
    }
}
