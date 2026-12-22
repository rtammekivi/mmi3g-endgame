/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-builtin -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x08049910 */
#pragma interface
typedef __SIZE_TYPE__ size_t;
extern "C" void *memcpy(void *to, const void *from, size_t size);

struct SManeuverArrows {
    int m_4;
    int m_8;
    int m_count;
    unsigned char m_items[256];
};

struct SManeuverDescription {
    int m_state;
    SManeuverArrows m_arrows;
};

struct SManeuverMessage {
    enum { NextManeuver = 230 };

    int m_type;
    int m_id;
    int m_size;
    char m_data[2052];
};

class CGpsRingQueue {
public:
    int put(const SManeuverMessage *message, unsigned size, int flags) __asm__("FUN_08ea1938");
    void sendNextManeuver(const SManeuverDescription *description) __asm__("FUN_08287c24");
};

void rgTrace(void *ctx, const char *format, ...) __asm__("FUN_08e832b0");
int rgTraceEnabled(void *ctx) __asm__("FUN_08e8319c");
void rgTraceHex(void *ctx, const char *text, const unsigned char *data, int length) __asm__("FUN_08e82d44");
unsigned rgTime() __asm__("FUN_08e882c4");
const char *displayStateName(int state) __asm__("FUN_082c0900");
extern char guidanceTrace[] __asm__("d_09a32f08");
extern int displayState __asm__("d_09a32d34");
extern unsigned displayStateTime __asm__("d_09a32d38");
extern const char sDisplayState[] __asm__("s_0945b8a0");
extern const char sManeuverData[] __asm__("s_0945b8c0");
extern const char sNextManeuver[] __asm__("s_0945b8c4");

void CGpsRingQueue::sendNextManeuver(const SManeuverDescription *description)
{
    if (displayState != description->m_state) {
        unsigned now = rgTime();
        rgTrace(guidanceTrace, sDisplayState, displayStateName(displayState), displayStateName(description->m_state),
                now - displayStateTime);
        displayState = description->m_state;
        displayStateTime = now;
    }
    SManeuverMessage message;
    message.m_id = SManeuverMessage::NextManeuver;
    message.m_type = 0;
    message.m_size = 0;
    const SManeuverArrows *arrows = &description->m_arrows;
    memcpy(message.m_data, arrows, sizeof(*arrows));
    if (rgTraceEnabled(guidanceTrace))
        rgTraceHex(guidanceTrace, sManeuverData, arrows->m_items, arrows->m_count * 3);
    else
        rgTrace(guidanceTrace, sNextManeuver);
    put(&message, 280, 0);
}
