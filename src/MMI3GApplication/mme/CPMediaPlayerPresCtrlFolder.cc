/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN13CPlayPositionC1ERKS_=0x09182560 _ZN13CPlayPositionD1Ev=0x09182574 _ZN13CPlayPositionC1Ev=0x09182524 _ZN12CPFolderPathC1Ev=0x08774414 _ZN12CPFolderPathD1Ev=0x08776d68 */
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

extern const CHBTraceInfo traceCachedFolder __asm__("d_09cf8c28");
extern const char msgCachedFolderA[] __asm__("s_095f81b0");
extern const char msgCachedFolderB[] __asm__("s_095f8214");

struct CPCachedFolderSource {
    int getCachedFolder(const CPlayPosition &position, CPFolderPath &path, CHBString &folder, CHBString &file, int &flags)
        __asm__("FUN_087bb5e8");
};

struct CPCachedFolderTail {
    CPlayPosition m_position;
    long long m_stamp;
    unsigned long long m_entryID;
    long long m_position2;
    int m_state;
    int m_timePos;
};

class CPCachedFolderCtrl : public C_095fb50c_0 {
public:
    void onCachedFolder(const long long &fid) __asm__("FUN_087918e8");
    void applyPosition(const CPlayPosition &position) __asm__("FUN_08791484");

private:
    CPCachedFolderTail &tail() { return *(CPCachedFolderTail *)((char *)this + 0x77c); }
};

void CPCachedFolderCtrl::onCachedFolder(const long long &fid)
{
    CHBTrace trace(&traceCachedFolder);
    CPlayPosition position;
    position.m_id = fid;
    position.m_time = tail().m_timePos;
    CPFolderPath path;
    CHBString folder;
    CHBString file;
    int flags;
    tail().m_state = 1;
    tail().m_stamp = m_model->playPosition().m_id;
    tail().m_entryID = position.m_id;
    tail().m_position2 = 0;
    if (((CPCachedFolderSource *)((char *)this + 92))->getCachedFolder(position, path, folder, file, flags)) {
        if (trace.isEnabled(64))
            trace.debug(msgCachedFolderA, position.m_id, position.m_time, folder.c_str());
        CPFolderPath &current = m_model->m_folderPath;
        tail().m_position = position;
        if (current.m_count <= 0
            || (path.m_count > 0 && current.last().m_id != ((const CPFolderPath &)path).last().m_id))
            setPlaybackFolderPath(path, file, 0, position.m_id, flags);
        else
            applyPosition(CPlayPosition(tail().m_position));
    } else {
        trace.info(msgCachedFolderB);
    }
}
