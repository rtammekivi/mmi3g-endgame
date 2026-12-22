/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN18CPlaylistEntryListC1Ev=0x08774414 _ZN9SLastModeD1Ev=0x0877fa98 */
#include "CHBTraceMacros.h"
#include "CPMMEPlayerPresCtrlParts.h"

extern const CHBTraceInfo traceStoreLastMode __asm__("d_09cf84d4");
extern const char sIsNot[] __asm__("s_095ed690");
extern const char sIs[] __asm__("s_095ee198");
extern const char sStoring[] __asm__("s_095ee19c");
extern const char sNoTracksession[] __asm__("s_095ee1e8");
extern const char sTrue[] __asm__("s_095ee260");
extern const char sFalse[] __asm__("s_095ee268");
extern const char sIgnored[] __asm__("s_095ee270");

enum { MODEL_VALID = 2 };
enum { MEDIA_ESTABLISHED = 2 };
enum { BROWSEMODE_DEFAULT = 1 };

static inline const char *mediumStateText(int state)
{
    return state == MODEL_VALID ? sIs : sIsNot;
}

static inline bool isValid(int state)
{
    return state == MODEL_VALID;
}

void CPMMEPlayerPresCtrl::savePauseState()
{
    CHBTrace trace(&traceStoreLastMode);
    SLastMode lastMode;
    if (trace.isEnabled(64))
        trace.debug(sStoring, position().mediumID, mediumStateText(m_mediumState));
    if (m_isMediaSet == MEDIA_ESTABLISHED && isValid(m_mediumState) && isValid(m_folderPathState) && isValid(m_playedEntryState)) {
        if (!m_pauseState.isEstablished(position().mediumID)) {
            trace.error(sNoTracksession);
            return;
        }
        lastMode.deviceID = position().deviceID;
        lastMode.mediumID = position().mediumID;
        lastMode.folderPath = m_position.folderPath;
        lastMode.entryID = playedEntry().entryID;
        lastMode.time = playedEntry().time;
        if (m_contentFilterState == MODEL_VALID)
            lastMode.contentFilter = contentFilter();
        else
            lastMode.contentFilter = 0;
        if (m_browseModeState == MODEL_VALID)
            lastMode.browseMode = browseMode();
        else
            lastMode.browseMode = BROWSEMODE_DEFAULT;
        m_pauseState.pause();
        lastMode.tracksessionID = m_pauseState.tracksessionID();
        getFolderName(m_media, reinterpret_cast<const int &>(position().mediumID), lastMode.serialNumber);
        active().fillLastMode(lastMode);
        m_lastModes.store(lastMode);
    } else {
        const char *isMediumValid = m_mediumState == MODEL_VALID ? sTrue : sFalse;
        const char *isFolderPathValid = m_folderPathState == MODEL_VALID ? sTrue : sFalse;
        const char *isPlayedEntryValid = m_playedEntryState == MODEL_VALID ? sTrue : sFalse;
        trace.info(sIgnored, m_isMediaSet, isMediumValid, isFolderPathValid, isPlayedEntryValid);
        m_lastModes.save();
    }
}
