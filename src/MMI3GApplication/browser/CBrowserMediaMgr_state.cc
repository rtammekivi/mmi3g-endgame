/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN14CBrowserMediumC1Eii=0x0881fb48 _ZN14CBrowserMediumD1Ev=0x0881fd6c _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBrowserMediaMgr.h"

extern const char sourceFile[] __asm__("s_09657dd8");
extern const char textTrue[] __asm__("s_09657df0");
extern const char textFalse[] __asm__("s_09657df8");
extern const char textUpdated[] __asm__("s_09657c78");
extern const char textNotUpdated[] __asm__("s_09657c7c");
extern const CHBTraceInfo traceUpdateMediumState __asm__("d_09cfc950");
extern const char msgUpdateOk[] __asm__("s_09657e00");
extern const char msgUpdateFailed[] __asm__("s_09657e34");

void CBrowserMediaMgr::updateMediumState(int id, CHBString mountPath, CHBString devicePath, int state, int updated)
{
    CHBTrace trace(&traceUpdateMediumState);
    int index = mediumIndex(id);
    if (index <= -1)
        hbAssertFailed(294, sourceFile);
    if (index > -1) {
        if (trace.isEnabled(64))
            trace.debug(msgUpdateOk, id, state, updated ? textTrue : textFalse);
        CBrowserMedium &medium = m_media[index];
        medium.setMountPath(mountPath);
        medium.setDevicePath(devicePath);
        medium.setState(state);
        medium.setUpdated(updated);
    } else {
        if (trace.isEnabled(64))
            trace.debug(msgUpdateFailed, id, state, updated ? textUpdated : textNotUpdated);
    }
}

extern const CHBTraceInfo traceSetCurrentMedium __asm__("d_09cfc944");
extern const char msgIdNotFound[] __asm__("s_09658098");
extern const char msgNotAccessible[] __asm__("s_096580cc");
extern const char msgCurrentOk[] __asm__("s_09658108");

bool CBrowserMediaMgr::setCurrentMedium(int id)
{
    CHBTrace trace(&traceSetCurrentMedium);
    if (mediumIndex(id) == -1) {
        trace.warning(msgIdNotFound, id);
        return false;
    }
    if (medium(id).state() != MEDIUM_READY) {
        trace.warning(msgNotAccessible, id);
        return false;
    }
    trace.info(msgCurrentOk, id);
    m_currentId = id;
    return true;
}

extern const CHBTraceInfo traceAddMedium __asm__("d_09cfc95c");
extern const char msgAddMedium[] __asm__("s_09658170");

int CBrowserMediaMgr::addMedium(CHBString name, int type, CHBString insertRule, CHBString mountPathFilter)
{
    CHBTrace trace(&traceAddMedium);
    if (trace.isEnabled(64))
        trace.debug(msgAddMedium, name.c_str(), type, insertRule.c_str(), mountPathFilter.c_str());
    CBrowserMedium medium(m_media.count(), type);
    medium.setName(name);
    medium.setInsertRule(insertRule);
    medium.setMountPathFilter(mountPathFilter);
    m_media.append(medium);
    return medium.id();
}

extern const CHBTraceInfo traceDumpMediaList __asm__("d_09cfc92c");
extern const char msgDumpMediaList[] __asm__("s_09657c04");
extern const char msgDumpHeader[] __asm__("s_09657c24");
extern const char msgDumpMedium[] __asm__("s_09657c80");

void CBrowserMediaMgr::dumpMediaList(const CBrowserMediumList &media)
{
    CHBTrace trace(&traceDumpMediaList);
    if (trace.isEnabled(64))
        trace.debug(msgDumpMediaList, media.count());
    trace.info(msgDumpHeader);
    if (trace.isEnabled(8)) {
        for (int i = 0; i < media.count(); i++) {
            const CBrowserMedium &medium = media[i];
            if (trace.isEnabled(64))
                trace.debug(msgDumpMedium, medium.id(), medium.type(), medium.state(),
                            medium.isUpdated() ? textUpdated : textNotUpdated, medium.name().c_str(),
                            medium.insertRule().c_str(), medium.mountPath().c_str(),
                            medium.mountPathFilter().c_str());
        }
    }
}
