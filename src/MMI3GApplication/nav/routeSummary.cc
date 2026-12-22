/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
#include "CRGRouteList.h"
#include "rgTrace.h"

class CRouteWay {
public:
    char m_0[888];
};

struct SMostConnection {
    char m_0[20];
    int m_isOpen;
};

struct SMostSummary {
    int m_0;
    int m_property;
    int m_8;
    int m_summary;
    int m_16[66];
};

struct SProfile {
    char m_0[7];
    signed char m_avoided[9];
};

class CRouteOption;

extern int guidancePhase __asm__("d_09cb8888");
extern int lastSummary __asm__("d_09cb81e0");

extern const char s_invalidWay[] __asm__("s_094648b4");
extern const char s_sent[] __asm__("s_094648d0");
extern const char s_notSent[] __asm__("s_094648f4");

int isOffroad() __asm__("FUN_082b2b54");
int optimizerState() __asm__("FUN_0829d5f4");
int isDigitizing() __asm__("FUN_082b4554");
int zfsc_scout_running() __asm__("FUN_082a2f58");
CRGRouteList *routeList() __asm__("FUN_0829908c");
int isRouteUsable(CRGRouteList *list) __asm__("FUN_082976c0");
void readWay(CRouteWay *way) __asm__("FUN_08ecdb84");
int checkWay(const CRouteWay *way) __asm__("FUN_08ecce40");
int wayWarnings(const CRouteWay *way) __asm__("FUN_08ecf5e4");
CRouteOption *currentProfile() __asm__("FUN_0829b208");
SProfile *profileData(const CRouteOption *option) __asm__("FUN_0829b24c");
int isViolated(int setting) __asm__("FUN_082b6190");
SMostConnection *mostConnection() __asm__("FUN_081fcbc8");
int sendMost(SMostConnection *connection, const SMostSummary *message, int size, int flags) __asm__("FUN_08ea1938");
void sendRouteSummary() __asm__("FUN_082b61b8");

void sendRouteSummary()
{
    CRouteWay way;
    int kind;
    int summary = 0;
    if (isOffroad())
        summary = 0x400;
    if (optimizerState() <= 5) {
        kind = 1;
        if (!isDigitizing() && zfsc_scout_running())
            summary |= 0x2000;
    } else {
        kind = 2;
        summary |= 0x8000;
        if (!isRouteUsable(routeList()))
            summary |= 0x4000;
        if (optimizerState() > 9)
            summary |= 0x1000;
        readWay(&way);
        int error = checkWay(&way);
        if (error) {
            rgTrace(&traceInfo, s_invalidWay, error);
        } else {
            kind = 6;
            int flags = wayWarnings(&way);
            int isKnown = flags & 1;
            if (isKnown) {
                kind = 14;
                int is4 = flags & 4;
                if (is4) {
                    summary |= 1;
                    if (isViolated(profileData(currentProfile())->m_avoided[0]))
                        summary |= 0x10000;
                }
                int is8 = flags & 8;
                if (is8) {
                    summary |= 2;
                    if (isViolated(profileData(currentProfile())->m_avoided[1]))
                        summary |= 0x20000;
                }
                int is16 = flags & 16;
                if (is16) {
                    summary |= 4;
                    if (isViolated(profileData(currentProfile())->m_avoided[2]))
                        summary |= 0x40000;
                }
                int is32 = flags & 32;
                if (is32) {
                    summary |= 0x40;
                    if (isViolated(profileData(currentProfile())->m_avoided[5]))
                        summary |= 0x400000;
                }
                int is64 = flags & 64;
                if (is64) {
                    summary |= 0x80;
                    if (isViolated(profileData(currentProfile())->m_avoided[4]))
                        summary |= 0x800000;
                }
                int is512 = flags & 0x200;
                if (is512) {
                    summary |= 8;
                    if (isViolated(profileData(currentProfile())->m_avoided[3]))
                        summary |= 0x80000;
                }
                int is1024 = flags & 0x400;
                if (is1024) {
                    if (isViolated(profileData(currentProfile())->m_avoided[6]))
                        summary |= 0x2000000;
                }
            }
        }
    }
    if (guidancePhase > 4) {
        summary |= 0x800;
        summary &= ~0x1000;
    }
    if (summary != lastSummary) {
        SMostConnection *connection = mostConnection();
        if (connection && connection->m_isOpen) {
            SMostSummary message;
            message.m_0 = 0;
            message.m_property = 0xe9;
            message.m_8 = 0;
            message.m_summary = summary;
            int result = sendMost(connection, &message, sizeof(message), 0) >= 0 ? 0 : -1;
            if (result >= 0) {
                rgTrace(&traceDebug, s_sent, kind, lastSummary, summary);
                lastSummary = summary;
            } else {
                rgTrace(&traceDebug, s_notSent, kind, lastSummary, summary);
            }
        }
    }
}
