/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fdefer-pop */
#include "kdvData.h"
#include "kdvTrace.h"

extern STraceChannel traceKdvState __asm__("d_09a5bfb4");
extern const char s_memoryStatus[] __asm__("s_098a15b8");
extern const char s_noMemory[] __asm__("s_098a15dc");
extern const char s_ids[] __asm__("s_098a15f8");
extern const char s_currentNumbers[] __asm__("s_098a1658");

int isTraceActive(STraceChannel *channel) __asm__("FUN_08e8319c");
void traceKdvMemory(const char *keyword) __asm__("FUN_08ed6360");

void traceKdvMemory(const char *keyword)
{
    if (!isTraceActive(&traceKdv))
        return;
    kdvTrace(&traceKdv, s_memoryStatus, keyword);
    SKdvData *data = kdvData();
    if (!data) {
        kdvTrace(&traceKdvState, s_noMemory);
        return;
    }
    kdvTrace(&traceKdv, s_ids, data->m_journey, data->m_way, data->m_guidance.m_values[0],
             data->m_guidance.m_values[1], data->m_guidance.m_values[2], data->m_guidance.m_values[3],
             data->m_guidance.m_values[4], data->m_guidance.m_values[5], data->m_guidance.m_values[6],
             data->m_guidance.m_values[7]);
    kdvTrace(&traceKdv, s_currentNumbers, data->m_target, data->m_start, data->m_viaList, data->m_navOption,
             data->m_currentWay);
}
