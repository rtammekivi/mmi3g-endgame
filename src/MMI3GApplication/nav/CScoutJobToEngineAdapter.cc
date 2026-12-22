/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 */
#include "rgTrace.h"

extern "C" void *memcpy(void *target, const void *source, unsigned int size);

struct SScoutRequest {
    unsigned short m_id;
    int m_command;
    int m_length;
    int m_options;
    unsigned short m_first;
    unsigned short m_second;
    short m_kind;
    int m_start;
    int m_end;
    unsigned short m_hasArea;
    int m_areaFirst;
    int m_areaSecond;
    int m_longitude;
    int m_latitude;
};

struct SScoutStatus {
    short m_state;
    short m_error;
    unsigned short m_id;
};

struct SScoutBlockedWay {
    int m_number;
    int m_usage;
};

struct SScoutJob {
    enum { MaxBlockedWays = 16 };

    int m_command;
    int m_kind;
    unsigned short m_first;
    unsigned short m_second;
    int m_options;
    int m_isActive;
    int m_reserved;
    SScoutBlockedWay m_ways[MaxBlockedWays];
    int m_areaFirst;
    int m_areaSecond;
    int m_160;
    int m_164;
    int m_168;
    int m_172;
    int m_mode;
};

struct SScoutResult {
    int m_0;
    int m_length;
    int m_state;
    int m_12[4];
    int m_start;
    int m_end;
    int m_longitude;
    int m_latitude;
};

class CScoutScheduler {
public:
    void cancel(SScoutResult *result) __asm__("FUN_081fd774");
    void start(int priority, SScoutJob *job, SScoutResult *result) __asm__("FUN_081fd73c");
};

SScoutRequest *scoutRequest() __asm__("FUN_08f335d0");
SScoutResult *scoutResult() __asm__("FUN_08f3359c");
SScoutJob *scoutJob() __asm__("FUN_08f33588");
int isPending(SScoutResult *result) __asm__("FUN_081fd2e0");
int isFinished(SScoutResult *result) __asm__("FUN_0820a0b2");
CScoutScheduler *scoutScheduler() __asm__("FUN_081ffd9c");
int sleepMilliseconds(int milliseconds) __asm__("FUN_08e880d8");
int readOption(int number, int *option) __asm__("FUN_08ecca38");
int readUsage(int number, int *usage) __asm__("FUN_08ecc86c");
const void *routeWay(int number) __asm__("FUN_08ecfe04");
int wayState(const void *way) __asm__("FUN_08ecc760");
int hasDynamicRoute() __asm__("FUN_08eac4fc");

extern void *scoutTiming __asm__("d_09874e68");
void traceTiming(void *timing, const char *text) __asm__("FUN_08e89ac0");

extern STraceChannel traceBlocked __asm__("d_09b0dac8");
extern STraceChannel traceNotBlocked __asm__("d_09b0dad8");
extern const char s_cancelAndWait[] __asm__("s_09924470");
extern const char s_wait[] __asm__("s_099244a0");
extern const char s_addBlocked[] __asm__("s_099244c8");
extern const char s_noBlocked[] __asm__("s_09924504");

void cancelAndWait() __asm__("FUN_08f335e4");
int readScoutStatus(SScoutStatus *status) __asm__("FUN_08f33698");
void translateRequest(const SScoutRequest *request, SScoutJob *job, SScoutResult *result) __asm__("FUN_08f3371c");
int handleScoutRequest(const SScoutRequest *request) __asm__("FUN_08f338b0");

void cancelAndWait()
{
    int rounds = 0;
    SScoutResult *result = scoutResult();
    if (isPending(result)) {
        traceTiming(scoutTiming, s_cancelAndWait);
        scoutScheduler()->cancel(result);
    }
    while (isPending(result)) {
        sleepMilliseconds(1);
        rounds++;
        if (rounds % 10 == 0)
            traceTiming(scoutTiming, s_wait);
    }
}

int readScoutStatus(SScoutStatus *status)
{
    if (status) {
        status->m_error = 0;
        status->m_id = scoutRequest()->m_id;
        if (isFinished(scoutResult())) {
            switch (scoutResult()->m_state) {
            case 0:
                status->m_state = 11;
                break;
            case -1:
            case -2:
                status->m_state = 12;
                break;
            case -3:
                status->m_state = 14;
                break;
            }
        } else {
            status->m_state = 13;
        }
    }
    return 0;
}

void translateRequest(const SScoutRequest *request, SScoutJob *job, SScoutResult *result)
{
    job->m_command = request->m_command;
    switch (request->m_kind) {
    case 1:
        job->m_kind = 1;
        break;
    case 2:
        job->m_kind = 2;
        break;
    default:
        job->m_kind = 0;
        break;
    }
    job->m_first = request->m_first;
    job->m_second = request->m_second;
    job->m_options = request->m_options;
    job->m_isActive = 1;
    job->m_reserved = 0;
    unsigned int count = 0;
    for (unsigned int i = 0; (i < SScoutJob::MaxBlockedWays) & (count < SScoutJob::MaxBlockedWays); i++) {
        int number = i + 4;
        int usage;
        int option = 0;
        if (readOption(number, &option) == 0 && option == 0 && readUsage(number, &usage) == 0 && usage != 0) {
            const void *way = routeWay(number);
            if (way && wayState(way) == 1) {
                rgTrace(&traceBlocked, s_addBlocked, number, usage);
                job->m_ways[count].m_number = number;
                job->m_ways[count].m_usage = usage;
                count++;
            } else {
                rgTrace(&traceNotBlocked, s_noBlocked, number, usage);
            }
        }
    }
    for (; count < SScoutJob::MaxBlockedWays; count++)
        job->m_ways[count].m_number = -1;
    if (request->m_hasArea) {
        job->m_areaFirst = request->m_areaFirst;
        job->m_areaSecond = request->m_areaSecond;
    } else {
        job->m_areaFirst = -3;
        job->m_areaSecond = -2;
    }
    job->m_160 = -2;
    job->m_164 = -2;
    job->m_168 = 0;
    if (!hasDynamicRoute())
        job->m_mode = 0;
    else
        job->m_mode = 3;
    result->m_length = request->m_length;
    result->m_start = request->m_start;
    result->m_end = request->m_end;
    result->m_longitude = request->m_longitude;
    result->m_latitude = request->m_latitude;
}

int handleScoutRequest(const SScoutRequest *request)
{
    if (request) {
        switch (request->m_command) {
        case 0: {
            memcpy(scoutRequest(), request, sizeof(SScoutRequest));
            scoutScheduler()->cancel(scoutResult());
            break;
        }
        case 2:
        case 4:
        case 6: {
            cancelAndWait();
            memcpy(scoutRequest(), request, sizeof(SScoutRequest));
            translateRequest(request, scoutJob(), scoutResult());
            scoutScheduler()->start(255, scoutJob(), scoutResult());
            break;
        }
        case 1:
        case 3:
        case 5:
            break;
        }
    }
    return 0;
}
