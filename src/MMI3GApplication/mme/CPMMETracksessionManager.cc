/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN20CTracksessionMappingC1Ev=0x087aea00 _ZN7CHBListI20CTracksessionMappingEixEi=0x087af9f0 _ZNK7CHBListI20CTracksessionMappingEixEi=0x087afa28 _ZN13CPlayerStatusC1ERKS_=0x0845fba0 _ZN13CPlayerStatusD1Ev=0x0845fbb4 _ZN7CHBListI20CTracksessionMappingE6appendERKS0_=0x087b0a18 */
#include "CHBTrace.h"
#include "CPMMETracksessionManager.h"

enum { TOP_IDLE = 0, TOP_ESTABLISHING = 1, TOP_READY = 2 };
enum {
    SESSION_ACTIVE = 0,
    SESSION_INVALID = 1,
    SESSION_STOPPED = 2,
    SESSION_PAUSED = 3,
    SESSION_CREATING = 4,
    SESSION_CREATING_SEAMLESS = 5,
    SESSION_QUEUED = 6,
};
enum { PLAY_STATE_PLAYING = 1, PLAY_STATE_STOPPED = 2, PLAY_STATE_PAUSED = 3 };
enum { TRACE_DEBUG = 64 };
enum { TRACE_EVENT_USER_STRING = 0x30000020, TRACE_EVENT_PRESCTRL = 501 };
enum { MEDIUM_EVENT_TRACKSESSION = (int)0xc0000006 };

extern "C" int TraceEvent(int code, ...) __asm__("FUN_0804b9c4");

extern const CHBTraceInfo traceSetDeviceIsReadyForPlayback __asm__("d_09cf9b00");
extern const char msgNotReady[] __asm__("s_0960a0f8");
extern const char msgEmptyQuery[] __asm__("s_0960a168");
extern const char msgSetDeviceIsReady[] __asm__("s_0960a1cc");
extern const char msgIdle[] __asm__("s_0960a218");
extern const char msgMediumUnknown[] __asm__("s_0960a290");
extern const char msgRaceCondition[] __asm__("s_0960a2d4");
extern const char msgChangeRequested[] __asm__("s_0960a35c");
extern const char msgResumeIPod[] __asm__("s_0960a42c");
extern const char msgResumeCDC[] __asm__("s_0960a484");
extern const char msgChangeDVDTrack[] __asm__("s_0960a4e8");
extern const char msgChangeTrack[] __asm__("s_0960a538");
extern const char msgUnexpectedQuery[] __asm__("s_0960a58c");
extern const char msgCDCChanged[] __asm__("s_0960a5f4");
extern const char msgEstablishedUnknown[] __asm__("s_0960a658");
extern const char msgChangeTrackProbably[] __asm__("s_0960a69c");
extern const char msgQueryDiffers[] __asm__("s_0960a6f8");
extern const char msgNewTracksession[] __asm__("s_0960a760");
extern const char msgInvalidSessionState[] __asm__("s_0960a7e4");
extern const char msgCalledWhileStopped[] __asm__("s_0960a85c");
extern const char msgBeingCreated[] __asm__("s_0960a92c");
extern const char msgQueued[] __asm__("s_0960a9a0");
extern const char msgUnknownSessionState[] __asm__("s_0960a9f8");
extern const char msgUnknownTopState[] __asm__("s_0960aa2c");
extern const CHBTraceInfo traceChangePlaybackState __asm__("d_09cf9ae8");
extern const CHBTraceInfo traceTriggerMediumEstablished __asm__("d_09cf9aac");
extern const CHBTraceInfo traceMapTracksession __asm__("d_09cf9ad0");
extern const CHBTraceInfo traceChangeActiveMedia __asm__("d_09cf9b0c");
extern const char msgChangePlaybackState[] __asm__("s_096090fc");
extern const char evtReadyToPlay[] __asm__("s_09609148");
extern const char evtCreateTrackSession[] __asm__("s_09609350");
extern const char msgIPodArtificial[] __asm__("s_09609c10");
extern const char msgIPodNoLastMode[] __asm__("s_09609ca4");
extern const char msgEstablishedCDC[] __asm__("s_09609d28");
extern const char msgEstablished[] __asm__("s_09609d78");
extern const char msgNoNeedToRestore[] __asm__("s_09609dd4");
extern const char msgRestoringLastMode[] __asm__("s_09609e20");
extern const char msgCreatingDiffersFromLastMode[] __asm__("s_09609e94");
extern const char msgCreatingCurrentInvalid[] __asm__("s_09609f14");
extern const char msgCreatingLastModeInvalid[] __asm__("s_09609f98");
extern const char msgMappedToAnotherMsid[] __asm__("s_0960aac8");
extern const char msgEmptySqlOverwritten[] __asm__("s_0960ab18");
extern const char msgMapped[] __asm__("s_0960ab54");
extern const char msgAlreadyMapped[] __asm__("s_0960abac");
extern const char msgChangeActiveMediaDisabled[] __asm__("s_0960abf4");
extern const char msgChangeToMediaZero[] __asm__("s_0960ac5c");
extern const char msgChangeActiveMedia[] __asm__("s_0960ac94");
extern const char msgAlreadyActive[] __asm__("s_0960ace8");
extern const char msgActiveMediumChanging[] __asm__("s_0960ad4c");
extern const CHBTraceInfo traceSetPlaymode __asm__("d_09cf9a88");
extern const char msgPlaymodeIPod[] __asm__("s_096092c0");
extern const char msgPlaymodeDevice[] __asm__("s_096092f0");
extern const char msgPlaymodeLibrary[] __asm__("s_09609320");
extern const char playmodeIs[] __asm__("s_096092b0");
extern const char playmodeChangedTo[] __asm__("s_096092b4");
extern const CHBString emptyQuery __asm__("d_09a6b4c0");
extern const CHBTraceInfo tracePause __asm__("d_09cf9b54");
extern const CHBTraceInfo traceStop __asm__("d_09cf9b48");
extern const char msgPauseNotSet[] __asm__("s_09609204");
extern const char msgStopNotSet[] __asm__("s_0960925c");
extern const char tracksessionVtbl[] __asm__("d_09608e60");
extern const CHBTraceInfo tracePlaymodeChanged __asm__("d_09cf9adc");
extern const char msgPlaymodeWhileCreating[] __asm__("s_09608f88");
extern const char msgPlaymodeRecreate[] __asm__("s_09608fec");
extern const char msgPlaymodeNoSession[] __asm__("s_09609034");
extern const char msgPlaymodeNotReady[] __asm__("s_09609098");
extern const CHBTraceInfo traceResume __asm__("d_09cf9b3c");
extern const CHBTraceInfo tracePlay __asm__("d_09cf9b60");
extern const char msgResumeStopped[] __asm__("s_096098dc");
extern const char evtResumeTracksession[] __asm__("s_09609924");
extern const char msgResumeIPodBusy[] __asm__("s_09609948");
extern const char msgResumeBusy[] __asm__("s_096099a8");
extern const char evtResume[] __asm__("s_096099f0");
extern const char msgResumePaused[] __asm__("s_09609a04");
extern const char msgResumeNotSet[] __asm__("s_09609a64");
extern const char msgPlayIPodBusy[] __asm__("s_09609abc");
extern const char msgPlayBusy[] __asm__("s_09609b18");
extern const char evtPlay[] __asm__("s_09609b60");
extern const char msgPlayNotSet[] __asm__("s_09609b70");
extern const CHBTraceInfo traceSetFolderForPlayMode __asm__("d_09cf9af4");
extern const char msgFolderNotReady[] __asm__("s_0960936c");
extern const char msgFolderEmptyQuery[] __asm__("s_096093d0");
extern const char msgFolderTopState[] __asm__("s_09609428");
extern const char msgFolderIPod[] __asm__("s_09609494");
extern const char msgFolderChangeRequested[] __asm__("s_096094f4");
extern const char msgFolderNewTracksession[] __asm__("s_096095a8");
extern const char msgFolderSameQuery[] __asm__("s_09609600");
extern const char msgFolderAlreadyCreating[] __asm__("s_09609670");
extern const char msgFolderQueuedInvalid[] __asm__("s_096096cc");
extern const char msgFolderBeingCreated[] __asm__("s_0960971c");
extern const char msgFolderQueuedCreating[] __asm__("s_09609780");
extern const char msgFolderQueuedSeamless[] __asm__("s_096097e0");
extern const char msgFolderQueued[] __asm__("s_0960983c");
extern const char msgFolderSessionState[] __asm__("s_09609890");

void CPMMETracksessionManager::changePlaybackState(int state)
{
    CHBTrace trace(&traceChangePlaybackState);
    if (trace.isEnabled(TRACE_DEBUG))
        trace.debug(msgChangePlaybackState, state, sessionStateName(state), m_manager->state(),
                    sessionStateName(m_manager->state()));
    if (state == PLAY_STATE_PLAYING)
        TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtReadyToPlay);
    m_manager->setPlaybackState(state);
}

void CPMMETracksessionManager::createTracksession(const CHBString &query, int seamless)
{
    if (!seamless) {
        m_player->stop();
        if (!isIPod() && !isDVD())
            m_manager->notify(MEDIUM_EVENT_TRACKSESSION);
        setPlaymode();
    }
    m_104 = 1;
    m_creatingQuery = query;
    changePlaybackState(PLAY_STATE_STOPPED);
    m_player->startTracksession(this, query, 1);
    TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtCreateTrackSession);
}

void CPMMETracksessionManager::triggerMediumEstablished(const CHBString &query)
{
    CHBTrace trace(&traceTriggerMediumEstablished);
    m_trackChanging = 0;
    m_sessionState = SESSION_INVALID;
    if (isIPod() == true) {
        if (m_position > 0) {
            trace.info(msgIPodArtificial, m_establishedMedium, m_position);
            m_sessionState = SESSION_STOPPED;
            resumeTracksession(query);
        } else {
            trace.info(msgIPodNoLastMode, m_establishedMedium, m_position);
            m_sessionState = SESSION_INVALID;
            m_position = 0;
            createTracksession(query, 0);
        }
    } else if (isCDC() == true) {
        trace.info(msgEstablishedCDC, m_establishedMedium);
        m_sessionState = SESSION_STOPPED;
        resumeTracksession(query);
    } else {
        trace.info(msgEstablished, m_establishedMedium);
        if (m_lastModeId > 0) {
            if (m_player->m_state == 2) {
                if (m_player->currentTrack() == m_lastModeId) {
                    trace.info(msgNoNeedToRestore, m_lastModeId);
                    m_query = query;
                    m_sessionState = SESSION_ACTIVE;
                    changePlaybackState(PLAY_STATE_PLAYING);
                } else {
                    const CHBString &lastQuery = lastModeQuery(m_lastModeId);
                    if (query == lastQuery) {
                        trace.info(msgRestoringLastMode, m_lastModeId);
                        m_sessionState = SESSION_INVALID;
                        restoreTracksession(query, m_lastModeId);
                    } else {
                        trace.info(msgCreatingDiffersFromLastMode, query.c_str(), lastQuery.c_str());
                        m_sessionState = SESSION_CREATING;
                        createTracksession(query, 0);
                    }
                }
            } else {
                trace.info(msgCreatingCurrentInvalid, m_lastModeId, query.c_str());
                m_sessionState = SESSION_CREATING;
                createTracksession(query, 0);
            }
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgCreatingLastModeInvalid, query.c_str(), m_lastModeId);
            m_sessionState = SESSION_CREATING;
            createTracksession(query, 0);
        }
    }
}

void CPMMETracksessionManager::setDeviceIsReadyForPlayback(const long long &track, int position,
                                                           const CHBString &query, const CHBString &name)
{
    CHBTrace trace(&traceSetDeviceIsReadyForPlayback);
    if (!m_ready) {
        trace.error(msgNotReady);
        return;
    }
    if (!query.length()) {
        trace.error(msgEmptyQuery);
        return;
    }
    trace.info(msgSetDeviceIsReady, m_mediumId, m_topState, m_sessionState);
    m_track = track;
    m_position = position;
    m_name = name;

    int topState = m_topState;
    switch (topState) {
    case TOP_IDLE:
        trace.error(msgIdle);
        return;
    case TOP_ESTABLISHING:
        m_topState = TOP_READY;
        switch (m_sessionState) {
        case SESSION_ACTIVE:
        case SESSION_STOPPED:
            m_establishedMedium = m_mediumId;
            m_medium = m_manager->getMedium(m_mediumId);
            if (!m_medium.m_deviceType)
                trace.error(msgMediumUnknown, m_establishedMedium);
            triggerMediumEstablished(query);
            break;
        default:
            trace.warning(msgRaceCondition, m_topState, m_sessionState, m_mediumId);
            m_pending.m_medium = m_mediumId;
            m_pendingTopState = topState;
            m_pending.m_lastModeId = m_lastModeId;
            m_pending.m_query = query;
            break;
        }
        break;
    case TOP_READY:
        if (m_pendingTopState == TOP_ESTABLISHING) {
            trace.error(msgChangeRequested);
            return;
        }
        switch (m_sessionState) {
        case SESSION_ACTIVE: {
            bool same = query == m_query;
            if (same) {
                if (isIPod() == true) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(msgResumeIPod, m_establishedMedium, m_position, m_name.c_str());
                    if (!m_position)
                        m_player->resume(m_establishedMedium, &m_name, &m_position, m_position);
                    if (playState() == PLAY_STATE_PAUSED)
                        changePlaybackState(PLAY_STATE_PAUSED);
                    else
                        changePlaybackState(PLAY_STATE_PLAYING);
                    break;
                }
                if (isCDC() == true && m_position) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(msgResumeCDC, m_track, m_player->currentTrack());
                    changePlaybackState(playState());
                    break;
                }
                if (isDVD() == true) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(msgChangeDVDTrack, m_player->currentTrack());
                    changePlaybackState(playState());
                    break;
                }
                if (trace.isEnabled(TRACE_DEBUG))
                    trace.debug(msgChangeTrack, m_track, m_player->currentTrack());
                m_player->changeTrack(&m_track, &m_position, 1);
                changePlaybackState(playState());
                break;
            }
            if (isIPod() == true) {
                trace.error(msgUnexpectedQuery);
            } else if (isCDC() == true) {
                if (!m_establishedMedium) {
                    trace.warning(msgCDCChanged, m_mediumId);
                    m_establishedMedium = m_mediumId;
                    m_medium = m_manager->getMedium(m_mediumId);
                    if (!m_medium.m_deviceType)
                        trace.error(msgEstablishedUnknown, m_establishedMedium);
                    triggerMediumEstablished(query);
                    break;
                }
                if (m_trackChanging == true) {
                    if (trace.isEnabled(TRACE_DEBUG))
                        trace.debug(msgChangeTrackProbably, m_track, m_player->currentTrack());
                    if (query != m_creatingQuery)
                        trace.warning(msgQueryDiffers, query.c_str(), m_creatingQuery.c_str());
                    m_trackChanging = same;
                    m_player->changeTrack(&m_track, &m_position, 1);
                    changePlaybackState(playState());
                    break;
                }
            }
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgNewTracksession, m_track, query.c_str(), m_query.c_str());
            m_sessionState = SESSION_CREATING;
            createTracksession(query, 0);
            break;
        }
        case SESSION_INVALID:
            trace.error(msgInvalidSessionState);
            break;
        case SESSION_STOPPED:
        case SESSION_PAUSED: {
            const char *managerState = sessionStateName(m_manager->state());
            trace.warning(msgCalledWhileStopped, m_establishedMedium, managerState, sessionStateName(playState()));
            if (playState() != PLAY_STATE_PAUSED)
                changePlaybackState(PLAY_STATE_PLAYING);
            break;
        }
        case SESSION_CREATING:
        case SESSION_CREATING_SEAMLESS: {
            bool same = query == m_creatingQuery;
            if (same) {
                trace.warning(msgBeingCreated, m_creatingQuery.c_str(), m_sessionState, SESSION_CREATING);
                m_sessionState = SESSION_CREATING;
                break;
            }
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgQueued, query.c_str(), m_sessionState);
            m_sessionState = SESSION_QUEUED;
            m_queuedSeamless = same;
            m_queuedQuery = query;
            break;
        }
        case SESSION_QUEUED:
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgQueued, query.c_str(), m_sessionState);
            m_queuedSeamless = 0;
            m_queuedQuery = query;
            break;
        default:
            trace.error(msgUnknownSessionState, m_sessionState);
            break;
        }
        break;
    default:
        trace.error(msgUnknownTopState, m_topState);
        return;
    }
}

void CPMMETracksessionManager::mapTracksession(unsigned medium, const unsigned long long &id, const CHBString &name)
{
    CHBTrace trace(&traceMapTracksession);
    CTracksessionMapping mapping;
    mapping.m_msid = medium;
    mapping.m_id = id;
    mapping.m_query = name;
    if (medium && id > 0) {
        bool mapped = false;
        for (int i = 0; i < m_mappings.count(); i++) {
            if (m_mappings[i].m_id == id) {
                if (m_mappings[i].m_msid != medium) {
                    unsigned msid = m_mappings[i].m_msid;
                    trace.error(msgMappedToAnotherMsid, id, msid);
                } else if (m_mappings[i].m_query.isEmpty()) {
                    trace.info(msgEmptySqlOverwritten);
                    m_mappings[i].m_query = name;
                }
                mapped = true;
                break;
            }
        }
        if (!mapped) {
            m_mappings.append(mapping);
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgMapped, mapping.m_id, mapping.m_msid, m_mappings.count());
        } else {
            trace.info(msgAlreadyMapped, id, medium);
        }
    }
}

void CPMMETracksessionManager::changeActiveMedia(const int &medium, const unsigned long long &id, const CHBString &name)
{
    CHBTrace trace(&traceChangeActiveMedia);
    if (!m_ready) {
        trace.error(msgChangeActiveMediaDisabled);
        return;
    }
    if (!medium) {
        trace.error(msgChangeToMediaZero);
        return;
    }
    trace.info(msgChangeActiveMedia, medium, m_topState, m_sessionState, id);
    mapTracksession(medium, id, name);
    m_trackChanging = 0;
    m_mediumId = medium;
    m_lastModeId = id;
    if (medium == m_establishedMedium) {
        if (m_topState == TOP_IDLE || m_pendingTopState == TOP_ESTABLISHING)
            m_topState = TOP_ESTABLISHING;
        trace.warning(msgAlreadyActive, medium);
    } else {
        trace.info(msgActiveMediumChanging, medium, id, m_establishedMedium);
        m_topState = TOP_ESTABLISHING;
        changePlaybackState(PLAY_STATE_STOPPED);
    }
}

void CPMMETracksessionManager::resumeTracksession(const CHBString &query)
{
    m_player->stop();
    m_104 = 2;
    m_creatingQuery = query;
    changePlaybackState(PLAY_STATE_STOPPED);
    changePlaybackState(PLAY_STATE_PLAYING);
}

void CPMMETracksessionManager::setPlaymode()
{
    CHBTrace trace(&traceSetPlaymode);
    if (isIPod()) {
        trace.info(msgPlaymodeIPod, m_64 == 3 ? playmodeIs : playmodeChangedTo);
        m_64 = 3;
    } else if (isCDC() || m_medium.m_deviceType == 9) {
        trace.info(msgPlaymodeDevice, m_64 == 2 ? playmodeIs : playmodeChangedTo);
        m_64 = 2;
    } else {
        trace.info(msgPlaymodeLibrary, m_64 == 0 ? playmodeIs : playmodeChangedTo);
        m_64 = 0;
    }
    m_player->setPlaymode(&m_64);
}

void CPMMETracksessionManager::restoreTracksession(const CHBString &query, unsigned long long id)
{
    m_player->stop();
    setPlaymode();
    m_104 = 1;
    m_creatingQuery = query;
    changePlaybackState(PLAY_STATE_STOPPED);
    m_player->restoreTracksession(id);
    TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtCreateTrackSession);
}

int CPMMETracksessionManager::playState()
{
    int state = 0;
    if (m_player->m_124 == 2) {
        CPlayerStatus status(m_player->m_status);
        switch (status.m_state) {
        case 0:
            state = 3;
            break;
        case 1:
            state = 5;
            break;
        case 2:
            state = 4;
            break;
        case 3:
            state = 8;
            break;
        case 4:
            state = 9;
            break;
        case 5:
            state = 6;
            break;
        case 6:
            state = 7;
            break;
        }
    }
    return state;
}

const CHBString &CPMMETracksessionManager::lastModeQuery(const unsigned long long &id)
{
    const CHBList<CTracksessionMapping> &mappings = m_mappings;
    for (int i = 0; i < mappings.count(); i++) {
        if (mappings[i].m_id == id)
            return mappings[i].m_query;
    }
    return emptyQuery;
}

int CPMMETracksessionManager::isTracksessionSet()
{
    if (m_ready == 1 && m_topState == TOP_READY) {
        bool set = m_sessionState == SESSION_ACTIVE || m_sessionState == SESSION_STOPPED;
        return set ? 1 : 0;
    }
    return 0;
}

void CPMMETracksessionManager::pause()
{
    CHBTrace trace(&tracePause);
    if (isTracksessionSet() == 1)
        m_player->pause();
    else
        trace.warning(msgPauseNotSet);
}

void CPMMETracksessionManager::stop()
{
    CHBTrace trace(&traceStop);
    if (isTracksessionSet() == 1) {
        m_player->stop();
        int position = 0;
        m_player->changeTrack((long long *)(tracksessionVtbl + 0x44), &position, 1);
    } else {
        trace.warning(msgStopNotSet);
    }
}

void CPMMETracksessionManager::playmodeChanged()
{
    CHBTrace trace(&tracePlaymodeChanged);
    if (isIPod() || isCDC())
        return;
    if (m_104 == 1) {
        trace.warning(msgPlaymodeWhileCreating);
        m_104 = 0;
    } else if (m_topState == TOP_READY) {
        if (m_sessionState == SESSION_ACTIVE) {
            m_104 = 1;
            trace.info(msgPlaymodeRecreate);
            m_player->updatePlaymode();
        } else {
            trace.info(msgPlaymodeNoSession);
            m_104 = 0;
        }
    } else {
        trace.error(msgPlaymodeNotReady);
    }
}

void CPMMETracksessionManager::resume()
{
    CHBTrace trace(&traceResume);
    if (isTracksessionSet() == 1) {
        int state = playState();
        if (m_sessionState == SESSION_STOPPED) {
            trace.info(msgResumeStopped, m_establishedMedium);
            TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtResumeTracksession);
            setPlaymode();
            m_sessionState = SESSION_PAUSED;
            long long medium = m_establishedMedium;
            m_player->selectMedium(medium);
            m_timer.start(10000, 1);
        } else if (state == 4) {
            if (isIPod() == true && (m_manager->state() == 4 || m_manager->state() == 11)) {
                trace.error(msgResumeIPodBusy, m_manager->state());
                return;
            }
            if (m_manager->state() == 11 || m_manager->state() == 2) {
                trace.error(msgResumeBusy, m_manager->state());
                return;
            }
        }
        TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtResume);
        if (m_manager->state() == 1) {
            int paused = state == 3 || state == 10;
            if (paused) {
                trace.warning(msgResumePaused);
                changePlaybackState(PLAY_STATE_PAUSED);
            }
        }
        m_player->play();
    } else {
        trace.warning(msgResumeNotSet);
    }
}

void CPMMETracksessionManager::play()
{
    CHBTrace trace(&tracePlay);
    if (isTracksessionSet() == 1) {
        if (m_sessionState == SESSION_STOPPED) {
            trace.info(msgResumeStopped, m_establishedMedium);
            TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtResumeTracksession);
            setPlaymode();
            m_sessionState = SESSION_PAUSED;
            long long medium = m_establishedMedium;
            m_player->selectMedium(medium);
            m_timer.start(10000, 1);
        } else if (playState() == 4) {
            if (isIPod() == true && (m_manager->state() == 4 || m_manager->state() == 11)) {
                trace.error(msgPlayIPodBusy, m_manager->state());
                return;
            }
            if (m_manager->state() == 11 || m_manager->state() == 2) {
                trace.error(msgPlayBusy, m_manager->state());
                return;
            }
        }
        TraceEvent(TRACE_EVENT_USER_STRING, TRACE_EVENT_PRESCTRL, evtPlay);
        m_player->play();
    } else {
        trace.warning(msgPlayNotSet);
    }
}

void CPMMETracksessionManager::setFolderForPlayMode(const void *mode, const int &index,
                                                    const unsigned long long &entryID, const CHBString &query)
{
    CHBTrace trace(&traceSetFolderForPlayMode);
    if (!m_ready) {
        trace.error(msgFolderNotReady);
        return;
    }
    if (!query.length()) {
        trace.error(msgFolderEmptyQuery);
        return;
    }
    if (m_topState != TOP_READY) {
        trace.error(msgFolderTopState, m_topState);
        return;
    }
    if (isIPod()) {
        trace.info(msgFolderIPod);
        return;
    }
    if (m_pendingTopState == TOP_ESTABLISHING) {
        trace.error(msgFolderChangeRequested);
        return;
    }
    m_track = entryID;
    m_position = 0;
    switch (m_sessionState) {
    case SESSION_ACTIVE:
        m_queuedSeamless = 1;
        if (query != m_query) {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgFolderNewTracksession, index, query.c_str());
            m_sessionState = SESSION_CREATING_SEAMLESS;
            createTracksession(query, 1);
        } else {
            if (trace.isEnabled(TRACE_DEBUG))
                trace.debug(msgFolderSameQuery, index, query.c_str());
        }
        break;
    case SESSION_INVALID:
        if (query == m_creatingQuery) {
            trace.warning(msgFolderAlreadyCreating, m_creatingQuery.c_str(), m_sessionState);
        } else {
            trace.info(msgFolderQueuedInvalid, index);
            m_sessionState = SESSION_QUEUED;
            m_queuedSeamless = 1;
            m_queuedQuery = query;
        }
        break;
    case SESSION_CREATING: {
        bool same = query == m_creatingQuery;
        if (same) {
            trace.warning(msgFolderBeingCreated, m_creatingQuery.c_str(), m_sessionState);
        } else {
            trace.info(msgFolderQueuedCreating, index, m_sessionState);
            m_sessionState = SESSION_QUEUED;
            m_queuedSeamless = same;
            m_queuedQuery = query;
        }
        break;
    }
    case SESSION_CREATING_SEAMLESS:
        if (query == m_creatingQuery) {
            trace.warning(msgFolderBeingCreated, m_creatingQuery.c_str(), m_sessionState);
        } else {
            trace.info(msgFolderQueuedSeamless, index, m_sessionState);
            m_sessionState = SESSION_QUEUED;
            m_queuedSeamless = 1;
            m_queuedQuery = query;
        }
        break;
    case SESSION_QUEUED:
        trace.info(msgFolderQueued, index, m_sessionState);
        m_queuedQuery = query;
        break;
    default:
        trace.error(msgFolderSessionState, m_sessionState);
        break;
    }
}
