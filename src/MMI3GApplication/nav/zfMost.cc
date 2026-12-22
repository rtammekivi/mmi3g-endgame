/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);

struct SMostTable {
    unsigned int m_isDirty : 1;
    unsigned int m_1 : 31;
    char m_4[272];
};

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

extern SMostTable mostTables[] __asm__("d_09cb81ec");
extern char mostVersion[2] __asm__("d_09cb8528");
extern signed char mostActive __asm__("d_09cb81e4");
extern short mostDistance __asm__("d_09cb81e6");
extern short mostStatus __asm__("d_09cb81e8");
extern int mostManeuver __asm__("d_09cb81e0");
extern signed char isMostReady __asm__("d_09a32e88");
extern const char s_init[] __asm__("s_09464630");
extern const char s_guidedActive[] __asm__("s_09464718");
extern const char s_guidedStatus[] __asm__("s_0946472c");

int openMost(int port) __asm__("FUN_082c0274");
int startMost(int port) __asm__("FUN_082c0234");
int restartMost(int port) __asm__("FUN_082c01f4");
void traceMost(const char *cause) __asm__("FUN_082b527c");
SMostConnection *mostConnection() __asm__("FUN_081fcbc8");
int sendMost(SMostConnection *connection, const SMostMessage *message, int size, int flags) __asm__("FUN_08ea1938");

void clearMostTables(unsigned int first) __asm__("FUN_082b5230");
void resetMost(const char *cause) __asm__("FUN_082b52ac");
void zf_most_init(int restart) __asm__("FUN_082b530c");
int sendGuidedActive(int active) __asm__("FUN_082b5de4");

void clearMostTables(unsigned int first)
{
    for (; first <= 2; first++) {
        memset(&mostTables[first], 0, sizeof(mostTables[first]));
        mostTables[first].m_isDirty = 1;
    }
}

void resetMost(const char *cause)
{
    openMost(2);
    traceMost(cause);
    memset(mostVersion, 0, sizeof(mostVersion));
    mostActive = -1;
    mostDistance = -1;
    mostStatus = -1;
    mostManeuver = -1;
}

void zf_most_init(int restart)
{
    if (!restart && isMostReady)
        return;
    if (restart)
        restartMost(2);
    else
        startMost(2);
    resetMost(s_init);
    isMostReady = 1;
}

int sendGuidedActive(int active)
{
    int value = active != 0;
    int result;
    if (value == mostActive) {
        result = 0;
    } else {
        SMostConnection *connection = mostConnection();
        if (connection && connection->m_isOpen) {
            SMostMessage message;
            message.m_0 = 0;
            message.m_property = 0xd5;
            message.m_8 = 0;
            message.m_value = value;
            rgTrace(&traceDebug, s_guidedActive, value);
            if (sendMost(connection, &message, sizeof(message), 0) < 0) {
                result = -1;
            } else {
                result = 1;
                mostActive = value;
            }
        } else {
            result = -1;
        }
    }
    return result;
}
