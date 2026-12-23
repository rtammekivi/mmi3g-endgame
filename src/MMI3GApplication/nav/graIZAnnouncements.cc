/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CGraRing;

struct SGraManeuver {
    int m_count;
    int m_data[88];
};

struct SGraManeuverArms {
    int m_count;
    int m_data[120];
};

struct SGraState {
    int m_data[6];
};

struct SGraPosition {
    int m_data[4];
};

enum {
    MsgManeuver = 3601,
    MsgState = 3603,
    MsgPosition = 3607,
    MsgManeuverArms = 3700,
    MsgArmState = 3701
};

struct SGraMessage {
    int m_sender;
    int m_type;
    int m_id;
    union {
        int m_count;
        char m_data[3024];
    };
};

extern STraceChannel traceGra __asm__("d_09d66a18");
extern const char s_storeFailed[] __asm__("s_09924400");

CGraRing *graRing() __asm__("FUN_081fcacc");
int ac_ringsp_store(CGraRing *ring, const SGraMessage *message, int size, int wait) __asm__("FUN_08f321fc");
void convertArms(void *arms) __asm__("FUN_08f2da10");

int gra_send_maneuver_announcements(const SGraManeuver *maneuver) __asm__("FUN_08f32488");
int gra_send_maneuver_arms(const SGraManeuverArms *arms) __asm__("FUN_08f3250c");
int gra_send_state(const SGraState *state) __asm__("FUN_08f325a0");
int gra_send_arm_state(const SGraState *state) __asm__("FUN_08f32618");
int gra_send_position(const SGraPosition *position, int id) __asm__("FUN_08f32690");

int gra_send_maneuver_announcements(const SGraManeuver *maneuver)
{
    SGraMessage message;
    CGraRing *ring = graRing();
    message.m_sender = 0;
    message.m_type = MsgManeuver;
    message.m_id = 0;
    memcpy(message.m_data, maneuver, sizeof(*maneuver));
    short error = ac_ringsp_store(ring, &message, message.m_count * 44 + 16, 0);
    if (error) {
        rgTrace(&traceGra, s_storeFailed, error);
        return -9;
    }
    return 0;
}

int gra_send_maneuver_arms(const SGraManeuverArms *arms)
{
    SGraMessage message;
    CGraRing *ring = graRing();
    message.m_sender = 0;
    message.m_type = MsgManeuverArms;
    message.m_id = 0;
    memcpy(message.m_data, arms, sizeof(*arms));
    convertArms(message.m_data);
    short error = ac_ringsp_store(ring, &message, message.m_count * 60 + 16, 0);
    if (error) {
        rgTrace(&traceGra, s_storeFailed, error);
        return -9;
    }
    return 0;
}

int gra_send_state(const SGraState *state)
{
    SGraMessage message;
    CGraRing *ring = graRing();
    message.m_sender = 0;
    message.m_type = MsgState;
    message.m_id = 0;
    memcpy(message.m_data, state, sizeof(*state));
    short error = ac_ringsp_store(ring, &message, 36, 0);
    if (error) {
        rgTrace(&traceGra, s_storeFailed, error);
        return -9;
    }
    return 0;
}

int gra_send_arm_state(const SGraState *state)
{
    SGraMessage message;
    CGraRing *ring = graRing();
    message.m_sender = 0;
    message.m_type = MsgArmState;
    message.m_id = 0;
    memcpy(message.m_data, state, sizeof(*state));
    short error = ac_ringsp_store(ring, &message, 36, 0);
    if (error) {
        rgTrace(&traceGra, s_storeFailed, error);
        return -9;
    }
    return 0;
}

int gra_send_position(const SGraPosition *position, int id)
{
    SGraMessage message;
    CGraRing *ring = graRing();
    message.m_sender = 0;
    message.m_type = MsgPosition;
    message.m_id = id;
    memcpy(message.m_data, position, sizeof(*position));
    short error = ac_ringsp_store(ring, &message, 36, 0);
    if (error) {
        rgTrace(&traceGra, s_storeFailed, error);
        return -9;
    }
    return 0;
}
