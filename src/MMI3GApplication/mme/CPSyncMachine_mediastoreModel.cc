/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI8CSyncJobEixEi=0x0879ee64 _ZN7CHBListI8CSyncJobE6removeEii=0x0879ef0c */
#include "CPMediaListCtrl.h"
#include "CPSyncMachine.h"

extern const CHBTraceInfo traceMediastoreModel __asm__("d_09cf941c");
extern const char msgUnexpectedEvent[] __asm__("s_096015dc");
extern const char msgCompleteStateError[] __asm__("s_09601638");
extern const char textFile[] __asm__("s_096016b4");
extern const char textNone[] __asm__("s_0960079c");
extern const char msgCompleted[] __asm__("s_096016bc");
extern const char msgTimestampLower[] __asm__("s_09601728");
extern const char msgRemoved[] __asm__("s_09601774");
extern const char msgCurrentRemoved[] __asm__("s_096017c8");
extern const char msgAborted[] __asm__("s_09601828");
extern const char msgAbortedUnexpectedly[] __asm__("s_09601854");
extern const char msgStarted[] __asm__("s_096018b0");
extern const char msgStartedAborting[] __asm__("s_096018dc");
extern const char msgStartedStateError[] __asm__("s_09601958");
extern const char msgUpdate[] __asm__("s_096019d8");
extern const char msgUpdateLower[] __asm__("s_09601a1c");
extern const char msgMmeError[] __asm__("s_09601a90");
extern const char msgSyncError[] __asm__("s_09601acc");

const char *mediastoreEventText(int event) __asm__("FUN_08f75a44");

enum { MODEL_ERROR = 0x80000000, MODEL_EVENT = 0x80000001, MODEL_SYNC_ID = 0x80000005 };
enum { MODEL_VALID = 2 };
enum {
    MEDIASTORE_EVENT_REMOVED = 1,
    MEDIASTORE_EVENT_UPDATE,
    MEDIASTORE_EVENT_SYNCSTARTED,
    MEDIASTORE_EVENT_4,
    MEDIASTORE_EVENT_SYNCFIRSTPASS,
    MEDIASTORE_EVENT_SYNCSECONDPASS,
    MEDIASTORE_EVENT_SYNCTHIRDPASS,
    MEDIASTORE_EVENT_SYNCCOMPLETE,
    MEDIASTORE_EVENT_SYNCABORTED,
    MEDIASTORE_EVENT_10,
    MEDIASTORE_EVENT_11
};

void CPSyncMachine::onMediastoreModel(const SPlayerModelEvent &event)
{
    CHBTrace trace(&traceMediastoreModel);
    if (!m_enabled)
        return;
    switch (event.id) {
    case MODEL_EVENT: {
        const int &type = m_mediastore->getEvent();
        int syncState = m_mediastore->getSyncState();
        const long long &eventMsid = m_mediastore->getEventMsid();
        const SMediastoreSync &sync = m_mediastore->getSync();
        long long msid = eventMsid;
        if (trace.isEnabled(8)) {
            switch (type) {
            case 0:
            case MEDIASTORE_EVENT_REMOVED:
            case MEDIASTORE_EVENT_UPDATE:
            case MEDIASTORE_EVENT_4:
            case MEDIASTORE_EVENT_10:
            case MEDIASTORE_EVENT_11:
                break;
            default:
                if (m_state != IDLE && msid != m_current.m_msid)
                    trace.error(msgUnexpectedEvent, mediastoreEventText(type), msid, stateName(), m_current.m_msid);
                break;
            }
        }
        if (syncState != MODEL_VALID)
            break;
        long long currentMsid = m_current.m_msid;
        if (msid == currentMsid || type == MEDIASTORE_EVENT_REMOVED) {
            switch (type) {
            case MEDIASTORE_EVENT_SYNCCOMPLETE:
                if (m_state != SYNCING)
                    trace.error(msgCompleteStateError, stateName());
                trace.info(msgCompleted, m_current.m_fileSync ? textFile : textNone, msid, sync.time);
                m_state = IDLE;
                if (sync.time > m_current.m_time)
                    m_current.m_time = sync.time;
                else if (sync.time < m_current.m_time)
                    trace.warning(msgTimestampLower, sync.time, m_current.m_time);
                if (!m_current.m_fileSync) {
                    m_current.m_passes |= 8;
                    notifySync(3, eventMsid);
                }
                processQueue();
                break;
            case MEDIASTORE_EVENT_REMOVED: {
                trace.info(msgRemoved, msid);
                for (int i = 0; i < m_queue.count();) {
                    if (m_queue[i].m_msid == msid)
                        m_queue.remove(i, i);
                    else
                        i++;
                }
                int wasCurrent = 0;
                if (m_state != IDLE && m_current.m_msid == msid) {
                    wasCurrent = 1;
                    trace.warning(msgCurrentRemoved, msid, stateName());
                    m_state = IDLE;
                }
                notifySync(0, eventMsid);
                if (wasCurrent)
                    processQueue();
                break;
            }
            case MEDIASTORE_EVENT_SYNCABORTED:
                if (m_state == ABORTING)
                    trace.info(msgAborted, msid);
                else
                    trace.error(msgAbortedUnexpectedly, msid, stateName());
                m_state = IDLE;
                processQueue();
                break;
            case MEDIASTORE_EVENT_SYNCSTARTED:
                if (m_state == STARTING_SYNC) {
                    trace.info(msgStarted, msid);
                    m_state = SYNCING;
                } else if (m_state == STARTING_SYNC_NEED_TO_SUSPEND) {
                    trace.info(msgStartedAborting, msid);
                    m_state = SYNCING;
                    abortSync();
                } else {
                    trace.error(msgStartedStateError, msid, stateName(), currentMsid);
                }
                break;
            case MEDIASTORE_EVENT_SYNCFIRSTPASS:
                if (!m_current.m_fileSync) {
                    m_current.m_passes |= 1;
                    notifySync(2, eventMsid);
                }
                break;
            case MEDIASTORE_EVENT_SYNCSECONDPASS:
                if (!m_current.m_fileSync) {
                    m_current.m_passes |= 2;
                    notifySync(2, eventMsid);
                }
                break;
            case MEDIASTORE_EVENT_SYNCTHIRDPASS:
                if (!m_current.m_fileSync) {
                    m_current.m_passes |= 4;
                    notifySync(2, eventMsid);
                }
                break;
            case MEDIASTORE_EVENT_UPDATE:
                if (!m_current.m_fileSync) {
                    if (sync.time > m_current.m_time) {
                        trace.info(msgUpdate, msid, sync.time);
                        m_current.m_time = sync.time;
                    } else if (sync.time < m_current.m_time) {
                        trace.warning(msgUpdateLower, msid, sync.time, m_current.m_time);
                    }
                }
                break;
            }
        }
        break;
    }
    case MODEL_SYNC_ID:
        m_current.m_syncId = m_mediastore->getEventSyncId();
        break;
    case MODEL_ERROR: {
        const int &errorType = m_mediastore->getErrorType();
        const int &errorReason = m_mediastore->getErrorReason();
        if (trace.isEnabled(2))
            trace.critical(msgMmeError, errorType, errorReason, m_mediastore->getErrorData());
        if (m_state != IDLE && errorType == 6 && errorReason == 5) {
            trace.error(msgSyncError, stateName());
            m_state = IDLE;
            processQueue();
        }
        break;
    }
    }
}
