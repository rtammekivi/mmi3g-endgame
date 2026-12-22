/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN15CSwdlOutputFileC1Ev=0x086e4808 _ZN15CSwdlOutputFileD1Ev=0x086e5bfc */
#include "CHBTrace.h"
#include "CSWDLDevCtrl.h"
#include "CSwdlFile.h"

extern const CHBTraceInfo tiReadReleases __asm__("d_09ce3264");
extern const CHBString swdlDirectory __asm__("d_09ce31c4");
extern const CHBString updateFileName __asm__("d_09ce31c0");

extern const char sCommon[] __asm__("s_095a9548");
extern const char sRelease[] __asm__("s_095a9b34");
extern const char sOpen[] __asm__("s_095a8f74");
extern const char sCommonRelease[] __asm__("s_095a9b3c");
extern const char sClose[] __asm__("s_095a8f78");
extern const char sName[] __asm__("s_095a9b4c");
extern const char sPath[] __asm__("s_095a9b54");
extern const char sReleaseInfoIsIncompletePathWasNotFoundFor[] __asm__("s_095a9b5c");
extern const char sText0[] __asm__("s_095a9218");
extern const char sTODO[] __asm__("s_095a950c");
extern const char sCloseEquals[] __asm__("s_095a97fc");
extern const char sSlash[] __asm__("s_095a8e78");
extern const char sDONE[] __asm__("s_095a9514");
extern const char sNewline[] __asm__("s_095a9260");


void CSWDLDevCtrl::readReleases()
{
    CHBTrace trace(&tiReadReleases);
    m_releasePaths.clear();
    m_releaseNames.clear();
    CASWDLIniFile *file = dataContainer->metaInfoFile();
    CSwdlString release = file->value(CSwdlString(sCommon), CSwdlString(sRelease));
    if (release.isEmpty()) {
        CSwdlString section;
        unsigned index = 1;
        CSwdlString name;
        do {
            section = sOpen;
            section.append(sCommonRelease).append(index).append(sClose);
            index++;
            name = file->value(section, CSwdlString(sName));
            if (!name.isEmpty()) {
                m_releaseNames.append(name.string());
                CSwdlString path = file->value(section, CSwdlString(sPath));
                if (path.isEmpty()) {
                    trace.error(sReleaseInfoIsIncompletePathWasNotFoundFor, section.c_str());
                    retryReadMetaInfo(false);
                    return;
                }
                m_releasePaths.append(path.string());
            }
        } while (!name.isEmpty());
        m_releasePaths.squeeze();
        m_releaseNames.squeeze();
    } else {
        m_releaseNames.append(release.string());
        m_releasePaths.append(sText0);
    }
    setReleaseNames(m_releaseNames);
}

int CSWDLDevCtrl::areDevicesConnected()
{
    if (m_phase == 3) {
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sTODO));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (needsBoloMode(device) && !isDeviceConnected(device))
                        return 0;
                }
            }
        }
        return 1;
    } else if (m_phase == 2) {
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sTODO));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (!needsBoloMode(device) && !isDeviceConnected(device))
                        return 0;
                }
            }
        }
        return 1;
    } else if (m_phase == 4) {
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = ((const CSwdlStringList &)m_lines)[i];
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sCloseEquals));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (!isDeviceConnected(device))
                        return 0;
                }
            }
        }
        return 1;
    }
    return 0;
}

void CSWDLDevCtrl::markDevicesDone()
{
    saveUpdateFile();
    CHBString path = swdlDirectory + CHBString(sSlash) + updateFileName;
    CSwdlOutputFile file;
    if (file.open(CSwdlString(path), 1)) {
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = m_lines[i];
            int unchanged = 1;
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sTODO));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (!needsBoloMode(device)) {
                        unchanged = 0;
                        CSwdlString text;
                        text.append(sOpen).append(device).append(sDONE).append(CSwdlString(line.mid(line.length() - device.length() - 7))).append(sNewline);
                        file.write(text);
                    }
                }
            }
            if (unchanged) {
                CSwdlString text;
                text.append(m_lines[i]).append(sNewline);
                file.write(text);
            }
        }
    }
}

void CSWDLDevCtrl::markBoloDevicesDone(int, int)
{
    CHBString path = swdlDirectory + CHBString(sSlash) + updateFileName;
    CSwdlOutputFile file;
    if (file.open(CSwdlString(path), 1)) {
        for (unsigned short i = 0; i < m_lines.count(); i++) {
            const CHBString &line = m_lines[i];
            int unchanged = 1;
            if (line.at(0) == '[') {
                CHBStringIterator end = line.find(CHBString(sTODO));
                if (end != line.end()) {
                    CHBString section = line.left(end);
                    CHBString device = section.mid(section.length() - 1);
                    if (needsBoloMode(device)) {
                        unchanged = 0;
                        CSwdlString text;
                        text.append(sOpen).append(device).append(sDONE).append(CSwdlString(line.mid(line.length() - device.length() - 7))).append(sNewline);
                        file.write(text);
                    }
                }
            }
            if (unchanged) {
                CSwdlString text;
                text.append(m_lines[i]).append(sNewline);
                file.write(text);
            }
        }
    }
}
