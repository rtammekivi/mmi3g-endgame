/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN13CShellProcessC1Ev=0x086edb54 _ZN13CShellProcessD1Ev=0x086edb7c _ZN12CDSINameListC1Ev=0x080642b0 _ZN12CDSINameListD1Ev=0x0804d4b0 _ZN10CIndexListC1Ev=0x08085636 _ZN10CIndexListD1Ev=0x0808588c _ZN13CSwdlFileListC1Ev=0x08073e7c _ZN13CSwdlFileListD1Ev=0x0804d504 */
#include "CHBTrace.h"

extern const CHBTraceInfo s_eraseTrace __asm__("d_09ce57fc");
extern const char s_eraseRange[] __asm__("s_095cd814");
extern const char s_illegalSector[] __asm__("s_095cd85c");
extern const char s_noShell[] __asm__("s_095cd888");

class CShellProcess {
public:
    CShellProcess();
    ~CShellProcess();
    int m_0[2];
};

struct CGSwdlFlashBase {
    int eraseRaw(unsigned sector, unsigned count) __asm__("FUN_086deb7c");
    unsigned sectorSize() __asm__("FUN_086de1e4");
    unsigned size() __asm__("FUN_086de1a4");
    int unlockSector(unsigned address) __asm__("FUN_086de6e0");
    int eraseSector(unsigned sector, unsigned address) __asm__("FUN_086de948");
};

int CGSwdlFlashBase::eraseRaw(unsigned sector, unsigned count)
{
    CHBTrace trace(&s_eraseTrace);
    unsigned i = 0;
    if (count > 0) {
        do {
            CShellProcess shell;
            unsigned address = sectorSize() * i + sector;
            if (address > size() - 1) {
                trace.info(s_eraseRange, address, count);
                trace.error(s_illegalSector);
                return 1;
            }
            if (!unlockSector(address)) {
                trace.error(s_noShell);
                return 1;
            }
            if (!eraseSector(sector, address))
                return 1;
            i++;
        } while (i < count);
    }
    return 0;
}

extern const CHBTraceInfo s_filesTrace __asm__("d_09ce55b0");

class CDSINameList {
public:
    CDSINameList();
    ~CDSINameList();
    int m_0[4];
};

class CIndexList {
public:
    CIndexList();
    ~CIndexList();
    int m_0[4];
};

class CSwdlFileList {
public:
    CSwdlFileList();
    ~CSwdlFileList();
    int m_count;
    int m_4[3];
};

extern CSwdlFileList s_forcedFiles __asm__("d_09ce5588");

struct CSwdlFileSelection {
    int load(int device) __asm__("FUN_086d3f78");
    void copyTo(CDSINameList &names, CIndexList &kinds, CSwdlFileList &sizes, CSwdlFileList &states) __asm__("FUN_086d2fd0");
};

struct CSwdlFileClient {
    int reportFiles(int device) __asm__("FUN_086d43e4");
    void sendFiles(CDSINameList &names, CIndexList &kinds, CSwdlFileList &sizes, CSwdlFileList &states) __asm__("FUN_086b2b4c");
    int m_0[77];
    CSwdlFileSelection m_selection;
};

int CSwdlFileClient::reportFiles(int device)
{
    CHBTrace trace(&s_filesTrace);
    if (m_selection.load(device)) {
        CDSINameList names;
        CIndexList kinds;
        CSwdlFileList sizes;
        CSwdlFileList states;
        m_selection.copyTo(names, kinds, sizes, states);
        if (s_forcedFiles.m_count > 0)
            sendFiles(names, kinds, sizes, s_forcedFiles);
        else
            sendFiles(names, kinds, sizes, states);
        return 1;
    }
    return 0;
}
