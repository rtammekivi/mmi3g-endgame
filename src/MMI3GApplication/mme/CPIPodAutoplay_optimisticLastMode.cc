/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceOptimisticLastMode __asm__("d_09cf8acc");
extern const char msgAborted[] __asm__("s_095f52dc");
extern const char msgStarted[] __asm__("s_095f5350");
extern const char msgPathTooShort[] __asm__("s_095f539c");
extern const char msgNotFolder[] __asm__("s_095f53e0");
extern const char msgNoObserver[] __asm__("s_095f542c");
extern const char msgExploringFailed[] __asm__("s_095f5458");
extern const char separator[] __asm__("s_095f51e0");

void CPIPodAutoplayStrategy::onStartOptimisticLastMode()
{
    CHBTrace trace(&traceOptimisticLastMode);
    if (isAborted()) {
        if (!m_explorer->result()) {
            if (trace.isEnabled(64))
                trace.debug(msgAborted, m_explorer->session());
            m_explorer->closeSession(&m_sessionListener, m_explorer->session());
        }
        return;
    }
    if (!m_explorer->result()) {
        m_session = m_explorer->session();
        m_data->m_session = m_session;
        trace.info(msgStarted);
        CLastMode lastMode(m_data->m_lastMode);
        if (lastMode.m_playlist.count() <= 0) {
            trace.error(msgPathTooShort);
            return;
        }
        int folder = 0;
        for (int i = 0; i < lastMode.m_playlist.count(); i++) {
            if (i == 0) {
                lastMode.m_playlist[0].m_id = m_data->m_mapper.rootID();
            } else {
                int offset = CIPodAutoplayIDMapper::entryOffset(lastMode.m_playlist[i].m_id);
                CIPodAutoplayIDMapper::makeEntryID(lastMode.m_playlist[i].id(), offset, folder,
                                                   lastMode.m_playlist[i].m_artist.c_str());
            }
            folder = m_data->m_mapper.sequenceNumber(lastMode.m_playlist[i].m_id);
            if (lastMode.m_playlist[i].m_type != 4)
                trace.error(msgNotFolder);
        }
        int offset = CIPodAutoplayIDMapper::entryOffset(lastMode.m_24);
        CIPodAutoplayIDMapper::makeEntryID(lastMode.m_24, offset, folder, lastMode.m_56.c_str());
        m_data->setLastMode(lastMode);
        CPlaylistEntry entry;
        entry.m_type = 1;
        entry.m_id = lastMode.m_24;
        CIPodAutoplayIDMapper::entryFileName(entry.m_id, entry.m_title);
        entry.m_artist = lastMode.m_56;
        entry.m_20 = entry.m_24 = 0;
        CHBString path;
        getFolderPathName(lastMode.m_playlist, path);
        path.append(separator);
        path.append(entry.m_title);
        CPIPodAutoplayObserver *observer = m_observer;
        m_observer = 0;
        if (observer)
            observer->onAutoplayCompleted(1, entry, path, lastMode.m_playlist, lastMode.m_44);
        else
            trace.error(msgNoObserver);
    } else {
        trace.error(msgExploringFailed, m_explorer->result());
        abort();
    }
}
