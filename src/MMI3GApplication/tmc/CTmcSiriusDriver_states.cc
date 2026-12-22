/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin-memset */
/* asmtree-syms: memset=0x0804b7cc */
#pragma interface
#include "CTmcSiriusDriver.h"
#include "tmcSystem.h"
#include "tmcTrace.h"

extern const char textNotInitialized[] __asm__("s_09430b14");
extern const char textInitTwice[] __asm__("s_09430b4c");
extern const char textNoAnswer[] __asm__("s_09430b6c");
extern const char textNewFid[] __asm__("s_09430bb0");
extern const char textBackToIdle[] __asm__("s_09430bf0");
extern const char textResetTimer[] __asm__("s_09430c40");
extern const char textSendNotification[] __asm__("s_09430c74");
extern const char textSendMapping[] __asm__("s_09430c90");
extern const char textUnknownState[] __asm__("s_09430cb8");
extern const char textReset[] __asm__("s_09430ce4");
extern const char textStateChange[] __asm__("s_09430cfc");

extern "C" void *memset(void *destination, int value, unsigned size);
const char *tmcSiriusEventName(int event) __asm__("FUN_08269ad4");
const char *tmcSiriusStateName(int state) __asm__("FUN_08269b58");

int CTmcSiriusDriver::handle(int event, const void *)
{
    int state = m_state;
    m_stateCalls++;
    m_calls++;
    int now = navTime();
    int result = 0;
    bool isReset = false;
    switch (m_state) {
    case Start:
        switch (event) {
        case EventInit:
            result = open();
            if (result > 0) {
                m_stateCalls = 1;
                state = WaitForNotification;
            }
            break;
        case EventIdle:
        case EventReset:
            break;
        default:
            navTrace(&tmcWarning, textNotInitialized, tmcSiriusEventName(event));
            break;
        }
        break;
    case WaitForNotification:
        switch (event) {
        case EventNotified:
            m_mappingTime = now + 30000;
            if (!m_mappingTime)
                m_mappingTime = 1;
            sendServiceMapping();
            state = WaitForMapping;
            break;
        case EventInit:
            navTrace(&tmcWarning, textInitTwice);
            break;
        case EventReset:
            m_stateCalls = 1;
            break;
        default:
            if (m_stateCalls > 5000 && m_notifications < 5) {
                sendNotification();
                m_notifications++;
                m_stateCalls = 1;
                if (m_notifications > 4)
                    navTrace(&tmcWarning, textNoAnswer);
            }
            break;
        }
        break;
    case Idle:
        switch (event) {
        case EventInit:
            navTrace(&tmcWarning, textInitTwice);
            break;
        case EventNeedsMapping:
            sendServiceMapping();
            m_mappingTime = now + 30000;
            if (!m_mappingTime)
                m_mappingTime = 1;
            state = WaitForMapping;
            m_needsSelection = 0;
            m_stateCalls = 1;
            break;
        case EventNeedsRate:
            state = WaitForRate;
            sendRate();
            m_needsRate = 0;
            m_stateCalls = 1;
            break;
        case EventNeedsSelection:
            m_stateCalls = 1;
            sendMask();
            state = WaitForSelection;
            break;
        case EventReset:
            isReset = true;
            break;
        case EventNotified:
        case EventMapping:
        case EventSelected:
        case EventRate:
        case EventIdle:
            break;
        }
        break;
    case WaitForMapping:
        switch (event) {
        case EventNotified:
            navTrace(&tmcInfo, textNewFid);
            state = WaitForMapping;
            sendServiceMapping();
            m_stateCalls = 1;
            break;
        case EventMapping:
            state = Idle;
            break;
        case EventIdle:
            if (m_stateCalls > 1000)
                isReset = true;
            break;
        case EventInit:
            navTrace(&tmcWarning, textInitTwice);
            break;
        case EventReset:
            isReset = true;
            break;
        case EventNeedsMapping:
        case EventSelected:
        case EventNeedsRate:
        case EventRate:
        case EventNeedsSelection:
            break;
        }
        break;
    case WaitForSelection:
        switch (event) {
        case EventNotified:
            state = WaitForMapping;
            sendServiceMapping();
            m_stateCalls = 1;
            break;
        case EventSelected:
            state = Idle;
            m_selectTime = now + 6000;
            m_needsSelection = 0;
            break;
        case EventIdle:
            if (m_stateCalls > 1000) {
                navTrace(&tmcWarning, textBackToIdle);
                state = Idle;
            }
            break;
        case EventInit:
            navTrace(&tmcWarning, textInitTwice);
            break;
        case EventReset:
            isReset = true;
            break;
        case EventNeedsMapping:
        case EventMapping:
        case EventNeedsRate:
        case EventRate:
        case EventNeedsSelection:
            break;
        }
        break;
    case WaitForRate:
        switch (event) {
        case EventNotified:
            state = WaitForMapping;
            sendServiceMapping();
            m_stateCalls = 1;
            break;
        case EventRate:
            state = Idle;
            m_needsRate = 0;
            break;
        case EventIdle:
            if (m_stateCalls > 1000)
                isReset = true;
            break;
        case EventInit:
            navTrace(&tmcWarning, textInitTwice);
            break;
        case EventReset:
            isReset = true;
            break;
        case EventNeedsMapping:
        case EventMapping:
        case EventSelected:
        case EventNeedsRate:
        case EventNeedsSelection:
            break;
        }
        break;
    case Reset:
        if (event == EventNotified) {
            state = ResetNotified;
        } else if (now - m_resetTime > 0) {
            navTrace(&tmcInfo, textResetTimer, m_resetTime, now);
            navTrace(&tmcInfo, textSendNotification);
            state = WaitForNotification;
            sendNotification();
            m_stateCalls = 0;
            m_notifications = 1;
        }
        break;
    case ResetNotified:
        if (now - m_resetTime > 0) {
            navTrace(&tmcInfo, textResetTimer, m_resetTime, now);
            navTrace(&tmcInfo, textSendMapping);
            state = WaitForMapping;
            sendServiceMapping();
            m_stateCalls = 0;
        }
        break;
    default:
        navTrace(&tmcInfo, textUnknownState);
        state = Idle;
        break;
    }
    if (isReset) {
        state = Reset;
        memset(m_mask, 0, sizeof m_mask);
        memset(&m_selection, 0, sizeof m_selection);
        m_bits = 0;
        m_stateCalls = 1;
        m_isMaskAvailable = 0;
        m_resetTime = now + 2500;
        navTrace(&tmcInfo, textResetTimer, m_resetTime, now);
    }
    if (event == EventReset)
        navTrace(&tmcInfo, textReset);
    if (state != m_state) {
        const char *name = tmcSiriusStateName(m_state);
        navTrace(&tmcInfo, textStateChange, name, tmcSiriusStateName(state));
        m_state = state;
    }
    int age = m_dumpTime > now ? m_dumpTime - now : now - m_dumpTime;
    if (age > 3000) {
        dump(now);
        m_dumpTime = now;
        m_calls = 0;
    }
    return result;
}
