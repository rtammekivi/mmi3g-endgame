/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
#include "CReorderTripDefinition.h"
#include "CGrmCommunication.h"
#include "navTrace.h"

extern char reorderInfo[] __asm__("d_09b9e744");
extern void *const reorderTiming __asm__("d_09874e68");
extern const char s_markSend[] __asm__("s_09420b60");
extern const char s_distances[] __asm__("s_09420b88");

void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");

struct SReorderResult {
    int m_orderNumber;
    int m_orderType;
    int m_result;
    SReorderSender m_sender;
    int m_trip;
    int m_segment;
    int m_count;
    int m_length;
    int m_air;
    int m_time;
    int m_destinationLength;
    int m_destinationAir;
    int m_destinationTime;
    int m_56[253];
};

void CReorderTripDefinition::sendDTI(const CReorderOptions &options, const SReorderSender *sender,
                                     const SReorderEntry &entry, int count)
{
    traceTiming(reorderTiming, s_markSend);
    if (options.isSet(CReorderOptions::eSend)) {
        SReorderResult result;
        result.m_orderNumber = 0;
        result.m_orderType = 109;
        result.m_result = 0;
        result.m_sender = *sender;
        result.m_trip = (unsigned char)(m_tripNumber + 1);
        result.m_segment = entry.m_index;
        result.m_air = entry.m_route.m_air;
        result.m_length = entry.m_route.m_length;
        result.m_time = entry.m_route.m_time;
        result.m_count = count;
        result.m_destinationAir = entry.m_destination.m_air;
        result.m_destinationLength = entry.m_destination.m_length;
        result.m_destinationTime = entry.m_destination.m_time;
        navTrace(reorderInfo, s_distances, result.m_trip, result.m_segment, result.m_air, result.m_length,
                 result.m_time, result.m_count, result.m_destinationAir, result.m_destinationLength,
                 result.m_destinationTime);
        CGrmCommunication::sendToQueue((const SGrmResult *)&result);
    }
}
