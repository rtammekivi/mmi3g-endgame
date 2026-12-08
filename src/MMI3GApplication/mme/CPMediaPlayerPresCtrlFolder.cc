/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CPlayPositionC1ERKS_=0x09182560 _ZN13CPlayPositionD1Ev=0x09182574 */
#include "CHBTrace.h"
#include "CPMediaPlayerPresCtrlDefaultImpl.h"

extern const CHBTraceInfo traceFolderPath __asm__("d_09cf8d00");
extern const char msgFolderPathA[] __asm__("s_095f8058");
extern const char msgFolderPathB[] __asm__("s_095f80b4");
extern const char msgFolderPathC[] __asm__("s_095f80f8");
extern const char emptyFolderName[] __asm__("d_095f6d00");
void playerSetFileName(const CHBString &name, CPMMEPlayer *player) __asm__("FUN_087ad950");

class CPFolderCtrl : public C_095fb50c_0 {
public:
    void setPath(CPFolderPath &path, const CHBString &name, const long long &unused, const long long &entryID, int flags)
        __asm__("FUN_08791624");
    void applyPosition(const CPlayPosition &position) __asm__("FUN_08791484");

private:
    CPlayPosition &position() { return *(CPlayPosition *)((char *)this + 0x77c); }
    int &flagsRef() { return *(int *)((char *)this + 0x7ac); }
};

void CPFolderCtrl::setPath(CPFolderPath &path, const CHBString &name, const long long &, const long long &entryID,
                           int flags)
{
    CHBTrace trace(&traceFolderPath);
    if (path.m_count > 0) {
        if (trace.isEnabled(64))
            trace.debug(msgFolderPathA, path.last().m_name.c_str(), path.count(), name.c_str(), entryID);
    } else {
        trace.warning(msgFolderPathB);
    }
    flagsRef() = flags;
    CHBString file(emptyFolderName);
    for (int i = 0; i < path.m_count; i++) {
        long long id = path[i].m_id;
        file = path[i].m_name;
        if (trace.isEnabled(64))
            trace.debug(msgFolderPathC, id, file.c_str(), path[i].m_title.c_str(), path[i].contentType(),
                        path[i].length(), path[i].flags());
    }
    m_model->setFolderPath(path);
    if (m_dvd->m_state == 2) {
        ((long long *)((char *)this + 0x77c))[0] = entryID;
        position().m_time = m_dvd->status().m_position;
    }
    if (((unsigned long long *)((char *)this + 0x77c))[0] != m_model->playPosition().m_id)
        playerSetFileName(name, m_player);
    applyPosition(CPlayPosition(position()));
}
