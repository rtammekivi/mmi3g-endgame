/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 fopen=0x0804b778 fclose=0x0804b98c */
#include "CBrowserMediaMgr.h"

extern const char textEmpty[] __asm__("d_09657b8c");
extern const char textSlash[] __asm__("d_09657b90");
extern const char textRead[] __asm__("d_09657bb0");
extern const char protocolFile[] __asm__("s_09657b14");
extern const CHBString boardBookFile __asm__("d_09cfc8cc");
extern const CHBString boardBookMount __asm__("d_09cfc8d4");
extern const CHBString hddPath __asm__("d_09cfc8d8");
extern const CHBString browserDirectory __asm__("d_09cfc8dc");
extern const CHBString metaFile __asm__("d_09cfc8e0");

extern const CHBTraceInfo traceIsMediumValid __asm__("d_09cfc8e4");
extern const char msgPathName[] __asm__("s_09657b94");
extern const char msgCannotOpen[] __asm__("s_09657bb4");

bool CBrowserMediaMgr::isMediumValid(CBrowserMedium &medium, CHBString mountPath)
{
    CHBTrace trace(&traceIsMediumValid);
    if (CHBString(protocolFile) != medium.protocol())
        return true;
    CHBString path(textEmpty);
    if (medium.type() == 0)
        path = hddPath + CHBString(textSlash) + metaFile;
    else
        path = mountPath + CHBString(textSlash) + browserDirectory + CHBString(textSlash) + metaFile;
    if (trace.isEnabled(64))
        trace.debug(msgPathName, path.c_str());
    CFile *file = fopen(path.c_str(), textRead);
    if (file == 0) {
        trace.warning(msgCannotOpen, path.c_str());
        return false;
    }
    bool valid = medium.readMetaFile(file);
    fclose(file);
    return valid;
}

extern const CHBTraceInfo traceCheckBoardbook __asm__("d_09cfc8fc");
extern const char msgCheckBoardbook[] __asm__("s_09657fbc");
extern const char msgAvailable[] __asm__("s_09657fdc");
extern const char msgNotAvailable[] __asm__("s_09658014");
extern const char msgNoMetaFile[] __asm__("s_09657ff8");

bool CBrowserMediaMgr::checkIfBoardbookAvailableOnHDD()
{
    CHBTrace trace(&traceCheckBoardbook);
    trace.info(msgCheckBoardbook);
    CHBString path = hddPath + CHBString(textSlash) + boardBookFile;
    CFile *file = fopen(path.c_str(), textRead);
    if (file) {
        fclose(file);
        if (trace.isEnabled(64))
            trace.debug(msgAvailable, path.c_str());
        CBrowserMedium &hdd = medium(m_hddId);
        int invalid;
        if ((invalid = isMediumValid(hdd, CHBString(textEmpty)) ^ 1)) {
            trace.warning(msgNoMetaFile);
            updateMediumState(m_hddId, boardBookMount, CHBString(textEmpty), MEDIUM_INVALID, 0);
            return false;
        }
        updateMediumState(m_hddId, boardBookMount, CHBString(textEmpty), MEDIUM_READY, 0);
        return true;
    }
    if (trace.isEnabled(64))
        trace.debug(msgNotAvailable, path.c_str());
    updateMediumState(m_hddId, boardBookMount, CHBString(textEmpty), MEDIUM_INVALID, 0);
    return false;
}
