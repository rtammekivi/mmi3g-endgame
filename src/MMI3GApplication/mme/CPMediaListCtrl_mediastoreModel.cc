/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CPMediaListCtrl.h"

extern const CHBTraceInfo traceMediastoreModel __asm__("d_09cf78e8");
extern const char sEvent[] __asm__("s_095e76e8");
extern const char sAudioRegistered[] __asm__("s_095e7720");
extern const char sAudioFailed[] __asm__("s_095e7748");

const char *mediastoreEventText(int event) __asm__("FUN_08f75a44");
const char *audioStateText(int state) __asm__("FUN_08f759ec");

enum { MODEL_EVENT = 0x80000001, MODEL_AUDIO_STATE = 0xc0000004 };
enum { MODEL_VALID = 2 };
enum { AUDIO_REGISTERED = 4 };
enum {
    MEDIASTORE_ADDED,
    MEDIASTORE_CHANGED,
    MEDIASTORE_REMOVED = 4,
    MEDIASTORE_ACTIVATED,
    MEDIASTORE_DEACTIVATED,
    MEDIASTORE_SYNCHRONIZED = 8
};

void CPMediaListCtrl::onMediastoreModel(const SPlayerModelEvent &event)
{
    CHBTrace trace(&traceMediastoreModel);
    switch (event.id) {
    case MODEL_EVENT: {
        int type = m_mediastore->getEvent();
        long long msid = m_mediastore->getEventMsid();
        int eventState = m_mediastore->getEventState();
        int syncId = m_mediastore->getEventSyncId();
        if (eventState == MODEL_VALID) {
            if (trace.isEnabled(64))
                trace.debug(sEvent, mediastoreEventText(type), msid, syncId);
            switch (type) {
            case MEDIASTORE_ADDED:
                updateSyncs();
                requestMediastores();
                break;
            case MEDIASTORE_SYNCHRONIZED:
                requestMediastores();
                break;
            case MEDIASTORE_CHANGED:
                updateSyncs();
                onMediumChanged(msid);
                break;
            case MEDIASTORE_REMOVED:
                requestMediastores();
                break;
            case MEDIASTORE_ACTIVATED:
                requestMediastores();
                break;
            case MEDIASTORE_DEACTIVATED:
                requestMediastores();
                break;
            }
        }
        break;
    }
    case MODEL_AUDIO_STATE:
        if (m_mediastore->isAudioStateValid == MODEL_VALID) {
            int state = m_mediastore->getAudioState();
            int isFailed;
            if (state == AUDIO_REGISTERED) {
                trace.info(sAudioRegistered);
                isFailed = 0;
            } else {
                trace.info(sAudioFailed, audioStateText(state));
                isFailed = 1;
            }
            if (isFailed != m_isAudioFailed) {
                m_isAudioFailed = isFailed;
                updateAudio(isFailed);
            }
        }
        break;
    }
}
