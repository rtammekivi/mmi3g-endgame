/* cflags: -gcc=3.4 -std=gnu99 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav -Isrc/MMI3GApplication/tmc */
#include "mmiMostOrder.h"

enum { SYSTEMS_RESULT = 11, SYSTEM_RESULT = 13 };
enum { MOST_UNKNOWN, MOST_DEFAULT, MOST_METRIC, MOST_IMPERIAL_GB, MOST_IMPERIAL_US };
enum { METRIC = 1, IMPERIAL_GB, IMPERIAL_US };

typedef struct SMostMetricSystems {
    int m_id;
    int m_type;
    int m_amount;
    int m_systems[3];
} SMostMetricSystems;

extern const char s_systems[] __asm__("s_09a23a20");
extern const char s_file[] __asm__("s_09a23a4c");
extern const char s_metric[] __asm__("s_09a23ac8");
extern const char s_imperialUs[] __asm__("s_09a23ad0");
extern const char s_imperialGb[] __asm__("s_09a23adc");
extern const char s_unknown[] __asm__("s_09a23ae8");
extern const char s_system[] __asm__("s_09a23af0");
extern const char s_metricDefault[] __asm__("s_09a23b04");
extern const char s_requested[] __asm__("s_09a23b18");

int unitSystem(void) __asm__("FUN_08e84e38");
int setUnitSystem(int system) __asm__("FUN_08e84b74");
void resetLanguages(void) __asm__("FUN_08e84f40");

int mostSendMetricSystems(SMostOwner *owner, int id) __asm__("FUN_093a0b68");
int mostSendMetricSystem(SMostOwner *owner, int id) __asm__("FUN_093a0be8");
int mostSetMetricSystem(SMostOwner *owner) __asm__("FUN_093a0ca8");

int mostSendMetricSystems(SMostOwner *owner, int id)
{
    navTrace(&mostDebug, s_systems);
    SMostMetricSystems *result = (SMostMetricSystems *)mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 47, 0);
        return -1;
    }
    result->m_type = SYSTEMS_RESULT;
    result->m_amount = 2;
    result->m_id = id;
    int end = result->m_amount == 0;
    result->m_systems[0] = MOST_IMPERIAL_US;
    int *systems = result->m_systems;
    result->m_systems[1] = MOST_IMPERIAL_GB;
    systems[2] = end;
    mostSendResult(owner);
    return 0;
}

int mostSendMetricSystem(SMostOwner *owner, int id)
{
    const char *name;
    int system = unitSystem();
    SMostOrder *result = mostOpenResult(owner);
    if (!result) {
        navTrace(&mostError, s_file, 83, 0);
        return -1;
    }
    result->m_id = id;
    result->m_type = SYSTEM_RESULT;
    switch (system) {
    case METRIC:
        name = s_metric;
        result->m_values[0] = MOST_METRIC;
        break;
    case IMPERIAL_US:
        name = s_imperialUs;
        result->m_values[0] = MOST_IMPERIAL_US;
        break;
    case IMPERIAL_GB:
        name = s_imperialGb;
        result->m_values[0] = MOST_IMPERIAL_GB;
        break;
    default:
        name = s_unknown;
        result->m_values[0] = MOST_UNKNOWN;
        break;
    }
    navTrace(&mostDebug, s_system, name);
    mostSendResult(owner);
    return 0;
}

int mostSetMetricSystem(SMostOwner *owner)
{
    SMostContext *context = owner->m_context;
    const char *name = s_unknown;
    switch (context->m_order->m_values[0]) {
    case MOST_DEFAULT:
        name = s_metricDefault;
        setUnitSystem(METRIC);
        break;
    case MOST_METRIC:
        name = s_metric;
        setUnitSystem(METRIC);
        break;
    case MOST_IMPERIAL_US:
        name = s_imperialUs;
        setUnitSystem(IMPERIAL_US);
        break;
    case MOST_IMPERIAL_GB:
        name = s_imperialGb;
        setUnitSystem(IMPERIAL_GB);
        break;
    }
    resetLanguages();
    navTrace(&mostDebug, s_requested, name);
    mostSendMetricSystem(owner, context->m_order->m_id);
    return 0;
}
