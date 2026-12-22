/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN8CMcdRuleC1ERKS_=0x084678d0 _ZN8CMcdRuleD1Ev=0x08467b40 */
#include "CBrowserMediaMgr.h"

extern const CHBTraceInfo traceSetMediumState __asm__("d_09cfc938");
extern const char msgSetMediumState[] __asm__("s_09657e98");
extern const char msgInformationMedia[] __asm__("s_09658034");
extern const char ruleEjected[] __asm__("s_09657ec4");
extern const char ruleBoardBook[] __asm__("s_09657f04");
extern const char msgEjectRule[] __asm__("s_09657ecc");
extern const char msgEjected[] __asm__("s_09657ee8");
extern const char msgInsertRule[] __asm__("s_09657f10");
extern const char msgNotifying[] __asm__("s_09657f3c");
extern const char msgRuleIgnored[] __asm__("s_09657f54");
extern const char msgNoBoardBook[] __asm__("s_09658064");
extern const CHBTraceInfo traceMcdRuleListUpdate __asm__("d_09cfc8f0");
extern const char msgMcdRuleListUpdate[] __asm__("s_09657f68");
extern const char msgStateNotOk[] __asm__("s_09657f7c");
extern const char msgStateOk[] __asm__("s_09657f94");
extern const char msgMcdStatus[] __asm__("s_09657fac");

bool CBrowserMediaMgr::setMediumState(const CHBString &rule, const CHBString &mountPath, const CHBString &devicePath)
{
    CHBTrace trace(&traceSetMediumState);
    if (trace.isEnabled(64))
        trace.debug(msgSetMediumState, rule.c_str(), mountPath.c_str(), devicePath.c_str());
    int id;
    if (CHBString(ruleEjected) == rule) {
        trace.info(msgEjectRule);
        id = mediumIdByMountPath(mountPath);
        trace.info(msgEjected, id);
        if (id != -1) {
            updateMediumState(id, mountPath, devicePath, 1, 0);
            dumpMediaList(m_media);
            return true;
        }
        return false;
    }
    if (CHBString(ruleBoardBook) == rule) {
        id = mediumIdByMountPath(mountPath);
        if (id != -1) {
            trace.info(msgInsertRule, id);
            CHBString device(devicePath);
            CBrowserMedium &inserted = medium(id);
            updateMediumState(id, mountPath, devicePath, inserted.state(), 0);
            if (isMediumValid(inserted, mountPath))
                inserted.setState(MEDIUM_READY);
            else
                inserted.setState(MEDIUM_INVALID);
            updateMediumState(id, mountPath, devicePath, inserted.state(), 0);
            dumpMediaList(m_media);
            trace.info(msgNotifying);
            return true;
        }
        return false;
    }
    trace.info(msgRuleIgnored);
    return false;
}

void CBrowserMediaMgr::informationMedia(const CHBString &rule, const CHBString &mountPath, const CHBString &devicePath)
{
    CHBTrace trace(&traceSetMediumState);
    if (trace.isEnabled(64))
        trace.debug(msgInformationMedia, rule.c_str(), mountPath.c_str(), devicePath.c_str());
    int id;
    if (CHBString(ruleEjected) == rule) {
        trace.info(msgEjectRule);
        id = mediumIdByMountPath(mountPath);
        trace.info(msgEjected, id);
        if (id != -1) {
            updateMediumState(id, mountPath, devicePath, 1, 0);
            dumpMediaList(m_media);
            m_listener->mediaChanged(this);
        }
        return;
    }
    if (CHBString(ruleBoardBook) != rule) {
        trace.info(msgNoBoardBook);
        return;
    }
    id = mediumIdByMountPath(mountPath);
    if (id != -1) {
        trace.info(msgInsertRule, id);
        CHBString device(devicePath);
        CBrowserMedium &inserted = medium(id);
        updateMediumState(id, mountPath, devicePath, inserted.state(), 0);
        if (isMediumValid(inserted, mountPath))
            inserted.setState(MEDIUM_READY);
        else
            inserted.setState(MEDIUM_INVALID);
        updateMediumState(id, mountPath, devicePath, inserted.state(), 0);
        dumpMediaList(m_media);
        trace.info(msgNotifying);
        m_listener->mediaChanged(this);
        return;
    }
    trace.info(msgRuleIgnored);
}

void CBrowserMediaMgr::onMcdRuleListUpdate(const CMcdRuleList &rules, const int &state)
{
    CHBTrace trace(&traceMcdRuleListUpdate);
    trace.info(msgMcdRuleListUpdate);
    if (state != 2) {
        trace.warning(msgStateNotOk, state);
        return;
    }
    bool changed = false;
    trace.info(msgStateOk, state);
    for (int i = 0; i < rules.count(); i++) {
        CMcdRule rule(rules[i]);
        if (rule.m_status == 2)
            changed = changed || setMediumState(rule.m_rule, rule.m_mountPath, rule.m_devicePath);
        else
            trace.warning(msgMcdStatus, rule.m_status);
    }
    if (changed)
        m_listener->mediaChanged(this);
}
