/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
#include "tmcDataManager.h"

enum {
    TMC_EVENT_FIRST_JAM = 70,
    TMC_EVENT_LAST_JAM = 76,
    TMC_EVENT_JAM_EXPECTED = 124,
    TMC_EVENT_JAM_CLEARED = 136
};

static inline const unsigned short &firstEventCode(const TmcMessage *source)
{
    return source->m_events[0].m_code;
}

static inline unsigned eventCount(const TmcMessage *source)
{
    return source->m_lastEvent + 1;
}

static inline int isTrafficJam(const unsigned short &code)
{
    return (unsigned short)(code - TMC_EVENT_FIRST_JAM) <= TMC_EVENT_LAST_JAM - TMC_EVENT_FIRST_JAM
        || code == TMC_EVENT_JAM_EXPECTED;
}

void tmcSetEventFlags(TmcMessageStorage *storage, const TmcMessage *const source, TmcStoredMessage *message)
{
    bool hasOther = false;
    bool hasJam = false;
    if (!source->m_interRoad) {
        for (unsigned i = 0; i < eventCount(source); i++) {
            const unsigned short &code = firstEventCode(source);
            if (isTrafficJam(code) || code == TMC_EVENT_JAM_CLEARED)
                hasJam = true;
            else
                hasOther = true;
        }
    }
    message->m_otherEvent = hasOther ? 1 : 0;
    message->m_trafficJam = hasJam ? 1 : 0;
}
