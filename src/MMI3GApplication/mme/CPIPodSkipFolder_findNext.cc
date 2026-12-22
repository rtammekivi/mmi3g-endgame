/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN16SSkipFolderLevelC1Ev=0x087b5a34 _ZN16SSkipFolderLevelD1Ev=0x087b5a54 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
#include "CPIPodSkipFolder.h"

extern const CHBTraceInfo traceFindNext __asm__("d_09cf9dbc");
extern const char msgPathTooShort[] __asm__("s_0960d930");
extern const char msgMsidDiffers[] __asm__("s_0960d998");
extern const char msgIgnoring[] __asm__("s_0960da1c");
extern const char namePrevious[] __asm__("s_0960da88");
extern const char nameNext[] __asm__("s_0960da94");
extern const char msgRequesting[] __asm__("s_0960da9c");
extern const char msgQueueStarting[] __asm__("s_0960dafc");
extern const char msgQueueEntering[] __asm__("s_0960db74");
extern const char msgStarting[] __asm__("s_0960dbe0");

void CPIPodSkipFolder::findNextPlayableFolder(const long long &msid, CSkipFolderObserver *observer, CPFolderPath &path,
                                              int backward)
{
    CHBTrace trace(&traceFindNext);
    if (path.count() <= 2) {
        if (trace.isEnabled(2))
            trace.critical(msgPathTooShort, path.count());
        return;
    }
    if (isExploring()) {
        if (m_msid != msid) {
            trace.error(msgMsidDiffers, msid, m_msid, m_status);
            reset();
        }
    }
    if ((m_status == STATUS_STARTING || (m_status == STATUS_EXPLORING && m_isEntering)) && m_startPath.count() > 0
        && ((const CPFolderPath &)m_startPath).last().m_id == path.last().m_id) {
        trace.warning(msgIgnoring);
        return;
    }
    m_backward = backward;
    CHBString name;
    m_levels.clear();
    m_observer = observer;
    m_startPath = path;
    fillLevels(path, m_levels, backward);
    getPathName(name);
    if (trace.isEnabled(64))
        trace.debug(msgRequesting, backward ? namePrevious : nameNext, path.last().m_name.c_str(), path.last().m_id,
                    name.c_str());
    switch (m_status) {
    case STATUS_STARTING:
        trace.warning(msgQueueStarting);
        m_isQueued = 1;
        break;
    case STATUS_EXPLORING:
        if (m_isEntering == 1) {
            trace.warning(msgQueueEntering);
            m_isQueued = 1;
        } else {
            enterParent();
        }
        break;
    default:
        trace.info(msgStarting, msid);
        m_msid = msid;
        startExploring(name);
        break;
    }
}
