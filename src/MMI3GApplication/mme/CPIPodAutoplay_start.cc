/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN14CPlaylistEntryC1Ev=0x09077a40 _ZN14CPlaylistEntryD1Ev=0x087743ec _ZN14SAutoplayLevelC1Ev=0x0878c4c0 _ZN14SAutoplayLevelC1ERKS_=0x0878c4f8 _ZN9CPlaylistC1Ev=0x08774414 _ZN9CPlaylistC1ERKS_=0x08780498 _ZN9CPlaylistD1Ev=0x08776d68 _ZN9CLastModeD1Ev=0x0878c6d4 */
#include "CPIPodAutoplay.h"

extern const CHBTraceInfo traceStartAutoplay __asm__("d_09cf8b98");
extern const char msgStarting[] __asm__("s_095f59e8");
extern const char msgDeviceID[] __asm__("s_095f5a18");
extern const char msgMediaID[] __asm__("s_095f5a2c");
extern const char msgEntryID[] __asm__("s_095f5a40");
extern const char msgFileName[] __asm__("s_095f5a54");
extern const char msgTime[] __asm__("s_095f5a68");
extern const char msgTotalEntries[] __asm__("s_095f5a7c");
extern const char msgSerialNumber[] __asm__("s_095f5a94");
extern const char textIsSet[] __asm__("s_095f5aac");
extern const char textIsNotSet[] __asm__("s_095f5ab4");
extern const char msgContentFilter[] __asm__("s_095f5ac0");
extern const char fmtFirstFolder[] __asm__("s_095f5ad8");
extern const char fmtFolder[] __asm__("s_095f5ae4");
extern const char msgFolderPath[] __asm__("s_095f5af0");
extern const char textTrue[] __asm__("s_095f5b04");
extern const char textFalse[] __asm__("s_095f5b0c");
extern const char msgCheckConsistency[] __asm__("s_095f5b14");
extern const char msgOptimisticLastMode[] __asm__("s_095f5b30");
extern const char msgFirstTrack[] __asm__("s_095f5b6c");
extern const char msgLastMode[] __asm__("s_095f5ba8");
extern const char msgUnexpectedMode[] __asm__("s_095f5bf4");

int CPIPodAutoplayStrategy::startAutoplay(CPIPodAutoplayObserver *observer, int isConsistencyChecked)
{
    CHBTrace trace(&traceStartAutoplay);
    reset();
    m_data->setStatus(3);
    const CLastMode &lastMode = m_data->m_lastMode;
    CHBString path;
    m_observer = observer;
    m_levels.clear();
    m_state = 1;
    if (lastMode.m_playlist.count() > 0 && lastMode.m_24 != 0 && lastMode.m_8 != 0)
        m_state = 2;
    CHBString folder;
    if (trace.isEnabled(8)) {
        trace.info(msgStarting);
        trace.info(msgDeviceID, lastMode.m_0);
        trace.info(msgMediaID, lastMode.m_8);
        trace.info(msgEntryID, lastMode.m_24);
        if (trace.isEnabled(64))
            trace.debug(msgFileName, lastMode.m_56.c_str());
        trace.info(msgTime, lastMode.m_16);
        trace.info(msgTotalEntries, lastMode.m_44);
        if (trace.isEnabled(64))
            trace.debug(msgSerialNumber, lastMode.m_60.c_str());
        trace.info(msgContentFilter, lastMode.m_48 ? textIsSet : textIsNotSet);
        for (int i = 0; i < lastMode.m_playlist.count(); i++) {
            if (i == 0)
                folder.format(fmtFirstFolder, lastMode.m_playlist[0].m_title.c_str(), lastMode.m_playlist[0].id());
            else
                folder.format(fmtFolder, lastMode.m_playlist[i].m_title.c_str(), lastMode.m_playlist[i].id());
            path.append(folder);
        }
        if (trace.isEnabled(64))
            trace.debug(msgFolderPath, path.c_str());
        trace.info(msgCheckConsistency, isConsistencyChecked ? textTrue : textFalse);
    }
    if (m_state == 2 && !isConsistencyChecked) {
        CHBString name;
        getFolderPathName(lastMode.m_playlist, name);
        trace.info(msgOptimisticLastMode, name.c_str());
        CIPodExplorer *explorer = m_explorer;
        explorer->startSession(&m_optimisticListener, lastMode.mediumID(), name, 0);
    } else {
        switch (m_state) {
        case 1:
            trace.info(msgFirstTrack);
            startFirstTrack();
            break;
        case 2:
            if (trace.isEnabled(64))
                trace.debug(msgLastMode, lastMode.m_24, lastMode.m_playlist.parentFolder().m_id);
            startLastMode();
            break;
        default:
            trace.error(msgUnexpectedMode, m_state);
            m_state = 0;
            break;
        }
    }
    return m_state;
}
