/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN12CSwdlTextCrcC1Ei=0x086c4c4c _ZN12CSwdlTextCrcD1Ev=0x086c4c74 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN20CAWriteFFSDataTargetC1Ev=0x086e4808 _ZN20CAWriteFFSDataTargetD1Ev=0x086e5bfc _ZN21CASWDLInstalledModuleC1ERK11CSwdlStringS2_hS2_iS2_=0x0864ac68 _ZN21CASWDLInstalledModuleD1Ev=0x0864acf8 _ZN27CASWDLInstalledModuleVectorC1Eii=0x0864b218 */
#include "CASWDLFileCopyInfo.h"
#include "CHBClientBase.h"
#include "CSwdlDataTarget.h"
#include "CSwdlTextCrc.h"

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");
int compareText(const char *a, const char *b) __asm__("FUN_0804c7c4");

extern const char sCrc[] __asm__("s_095b1974");
extern const char sNewline[] __asm__("s_095b1958");
extern const char sEntryFormat[] __asm__("s_095b197c");
extern const char sSourceFile[] __asm__("s_095b195c");
extern const char sDir[] __asm__("s_095b199c");
extern const char sFormatHex[] __asm__("s_095b19a0");
extern const char sCorrupted[] __asm__("s_095b19a4");

CASWDLInstalledModuleVector CASWDLFileCopyInfoContainer::readFile(const CSwdlString &name)
{
    CASWDLInstalledModuleVector modules(1, 1);
    CAGetFFSDataTarget source;
    if (source.open(name, 1, 1)) {
        CSwdlString line;
        CSwdlTextCrc crc(1);
        int isCorrupted = 0;
        int isChecked = 0;
        while (source.readLine(line)) {
            int isEntry;
            if ((isEntry = line.startsWith(CSwdlString(sCrc)) ^ 1)) {
                crc.update(line + CSwdlString(sNewline));
                char device[52];
                char module[52];
                char version[52];
                char path[400];
                char type[12];
                unsigned hardware = 0;
                if (scanText(line.c_str(), sEntryFormat, device, module, &hardware, version, type, path) == 6) {
                    if (hardware > 255)
                        hbAssertFailed(241, sSourceFile);
                    CASWDLInstalledModule entry(CSwdlString(device), CSwdlString(module), hardware, CSwdlString(version),
                                                compareText(type, sDir) == 0, CSwdlString(path));
                    modules.append(entry);
                } else {
                    isCorrupted = 1;
                }
            } else {
                unsigned expected = 0;
                int isWrong;
                if ((isWrong = scanText(line.substr(4).trimmed().c_str(), sFormatHex, &expected) != 1 || expected != crc.value()))
                    isCorrupted = 1;
                else
                    isChecked = 1;
            }
        }
        source.close();
        if (isCorrupted)
            isChecked = 0;
        if (!isChecked) {
            CAWriteFFSDataTarget file;
            file.rename(name, name + CSwdlString(sCorrupted));
            modules.clear();
        }
    }
    return modules;
}
