/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-defer-pop */
/* asmtree-syms: memcpy=0x08049910 */
#include "kdvData.h"
#include "kdvTrace.h"

enum { TIMESTAMP_COUNT = 2 };

extern const char s_illegalNumber[] __asm__("s_098a145c");
extern const char s_noTimestamp[] __asm__("s_098a14d0");
extern const char s_noGuidance[] __asm__("s_098a153c");

extern "C" void *memcpy(void *to, const void *from, unsigned size);

SKdvTimestamp *timestampOf(unsigned number) __asm__("FUN_08ed6144");
int kdv_set_timestamp(unsigned number, const SKdvTimestamp *timestamp) __asm__("FUN_08ed6188");
int kdv_get_timestamp(unsigned number, SKdvTimestamp *timestamp) __asm__("FUN_08ed61fc");
void kdv_write_zf_daten(const SKdvGuidance *guidance) __asm__("FUN_08ed6270");

SKdvTimestamp *timestampOf(unsigned number)
{
    SKdvData *data = kdvData();
    if (number >= TIMESTAMP_COUNT)
        return 0;
    return &data->m_timestamps[number];
}

int kdv_set_timestamp(unsigned number, const SKdvTimestamp *timestamp)
{
    SKdvTimestamp *to = timestampOf(number);
    if (!to) {
        kdvTrace(&traceKdvError, s_illegalNumber, -1, 803, number);
        return -1;
    }
    if (!timestamp) {
        kdvTrace(&traceKdvError, s_noTimestamp, -1, 808);
        return -1;
    }
    *to = *timestamp;
    return 0;
}

int kdv_get_timestamp(unsigned number, SKdvTimestamp *timestamp)
{
    const SKdvTimestamp *from = timestampOf(number);
    if (!from) {
        kdvTrace(&traceKdvError, s_illegalNumber, -1, 825, number);
        return -1;
    }
    if (!timestamp) {
        kdvTrace(&traceKdvError, s_noTimestamp, -1, 833);
        return -1;
    }
    *timestamp = *from;
    return 0;
}

void kdv_write_zf_daten(const SKdvGuidance *guidance)
{
    SKdvData *data = kdvData();
    if (!guidance) {
        kdvTrace(&traceKdvError, s_noGuidance, -1, 853);
        return;
    }
    data->m_guidance = *guidance;
    data->m_hasGuidance = 1;
}
