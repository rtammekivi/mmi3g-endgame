/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN12CSwdlFileOutC1Ev=0x086e4808 _ZN12CSwdlFileOutD1Ev=0x086e5bfc _ZN15CSwdlFileOutZipC1Ev=0x086e6200 _ZN15CSwdlFileOutZipD1Ev=0x086e6554 */
#include "CASWDLString.h"
#include "CHBTrace.h"
#include "libcImports.h"

extern const CHBTraceInfo s_removeTrace __asm__("d_09ce5704");
extern const char s_packedSuffix[] __asm__("s_095cc068");
extern const char s_renamed[] __asm__("s_095cc06c");
extern const char s_deviceInfoFile[] __asm__("s_095cc090");
extern const char s_renameFailed[] __asm__("s_095cc0b4");
extern const char s_notFound[] __asm__("s_095cc0f4");

CASWDLString &assignText(CASWDLString &to, const CASWDLString &from) __asm__("FUN_08609dd0");
CASWDLString operator+(const CASWDLString &a, const CASWDLString &b) __asm__("FUN_08609c98");

class CSwdlFileOut {
public:
    CSwdlFileOut();
    ~CSwdlFileOut();
    int removeExisting(const CASWDLString &name) __asm__("FUN_086e4b88");
    int rename(const CASWDLString &from, const CASWDLString &to) __asm__("FUN_086e4ce4");
    const int m_0;
    int m_4[39];
};

class CSwdlFileOutZip {
public:
    CSwdlFileOutZip();
    ~CSwdlFileOutZip();
    int exists(const CASWDLString &name, int mode) __asm__("FUN_086e732c");
    const int m_0;
    int m_4[49];
};

struct CSwdlVersionManager {
    void removeData(const CASWDLString &from, const CASWDLString &to) __asm__("FUN_086d8bfc");
    CASWDLString m_name;
    int m_c[3];
    CASWDLString m_backupName;
};

void CSwdlVersionManager::removeData(const CASWDLString &from, const CASWDLString &to)
{
    CHBTrace trace(&s_removeTrace);
    CASWDLString name(from);
    if (from.isEmpty())
        assignText(name, m_name);
    CASWDLString target(to);
    if (to.isEmpty())
        assignText(target, m_backupName);
    CSwdlFileOutZip file;
    if (file.exists(name + CASWDLString(s_packedSuffix), 0)) {
        CSwdlFileOut output;
        output.removeExisting(target);
        output.removeExisting(target + CASWDLString(s_packedSuffix));
        int result = output.rename(name + CASWDLString(s_packedSuffix), target + CASWDLString(s_packedSuffix));
        do {
            trace.info(s_renamed, (name + CASWDLString(s_packedSuffix)).c_str(),
                       (target + CASWDLString(s_packedSuffix)).c_str(), result);
        } while (0);
        if (!result) {
            hbAssertFailed(549, s_deviceInfoFile);
            output.removeExisting(name + CASWDLString(s_packedSuffix));
        }
        if (file.exists(name + CASWDLString(s_packedSuffix), 0)) {
            do {
                trace.error(s_renameFailed, (name + CASWDLString(s_packedSuffix)).c_str(),
                            (target + CASWDLString(s_packedSuffix)).c_str(), result);
            } while (0);
        }
    } else {
        trace.info(s_notFound, (name + CASWDLString(s_packedSuffix)).c_str());
    }
}
