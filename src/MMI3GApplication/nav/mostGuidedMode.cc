/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "rgTrace.h"

struct SMostConnection {
    char m_0[20];
    int m_isOpen;
};

struct SMostMessage {
    int m_0;
    int m_property;
    int m_8;
    int m_value;
    char m_16[264];
};

enum {
    MOST_GUIDED_MODE = 214,
    MOST_GUIDED_STATUS = 216
};

enum {
    MODE_SECOND = 64,
    MODE_FIRST = 128
};

extern short mostGuidedMode __asm__("d_09cb81e6");
extern short mostGuidedStatus __asm__("d_09cb81e8");
extern const char guidedModeText[] __asm__("s_09464700");
extern const char guidedStatusText[] __asm__("s_0946472c");

SMostConnection *mostConnection() __asm__("FUN_081fcbc8");
int sendMost(SMostConnection *connection, const SMostMessage *message, int size, int flags) __asm__("FUN_08ea1938");
int sendGuidedMode(int first, int second) __asm__("FUN_082b5d20");
int sendGuidedStatus(int isGuided) __asm__("FUN_082b5e74");

int sendGuidedMode(int first, int second)
{
    int result = 0;
    const short &current = mostGuidedMode;
    short mode;
    if (current >= 0)
        mode = current;
    else
        mode = 0;
    if (first > 0)
        mode |= MODE_FIRST;
    else if (first == 0)
        mode &= ~MODE_FIRST;
    if (second > 0)
        mode |= MODE_SECOND;
    else if (second == 0)
        mode &= ~MODE_SECOND;
    if (mode != mostGuidedMode) {
        SMostConnection *connection = mostConnection();
        if (connection && connection->m_isOpen) {
            SMostMessage message;
            message.m_0 = 0;
            message.m_property = MOST_GUIDED_MODE;
            message.m_8 = 0;
            message.m_value = mode;
            rgTrace(&traceDebug, guidedModeText, mode);
            if (sendMost(connection, &message, sizeof(message), 0) >= 0) {
                result = 1;
                mostGuidedMode = mode;
            } else {
                result = -1;
            }
        } else {
            result = -1;
        }
    }
    return result;
}

int sendGuidedStatus(int isGuided)
{
    int result = 0;
    const short &current = mostGuidedStatus;
    short status;
    if (current >= 0)
        status = current;
    else
        status = 0;
    if (isGuided > 0)
        status |= MODE_FIRST;
    else if (isGuided == 0)
        status &= ~MODE_FIRST;
    if (status != mostGuidedStatus) {
        SMostConnection *connection = mostConnection();
        if (connection && connection->m_isOpen) {
            SMostMessage message;
            message.m_0 = 0;
            message.m_property = MOST_GUIDED_STATUS;
            message.m_8 = 0;
            message.m_value = status;
            rgTrace(&traceDebug, guidedStatusText, status);
            if (sendMost(connection, &message, sizeof(message), 0) >= 0) {
                result = 1;
                mostGuidedStatus = status;
            } else {
                result = -1;
            }
        } else {
            result = -1;
        }
    }
    return result;
}
