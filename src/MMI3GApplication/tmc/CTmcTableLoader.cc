/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
#pragma interface
#include "CTmcTrackLocationTables.h"
#include "tmcTrace.h"

struct STmcTableRequest {
    int m_0[2];
};

extern const char textLoadStatus[] __asm__("s_0942fe38");
extern const char textLoadNothing[] __asm__("s_0942fe54");
extern const char textLoadBusy[] __asm__("s_0942fe70");
extern const char textLoadFailed[] __asm__("s_0942feb4");
extern const char textAddStatus[] __asm__("s_0942fed8");

const char *tmcLoaderStateName(int state) __asm__("FUN_08267574");
int dbmJobCount(void *queue) __asm__("FUN_08eaa1de");
int dbmJobAdd(void *queue, STmcTableRequest *request) __asm__("FUN_08eaa2dc");
int dbmIsBusy() __asm__("FUN_08eb1610");
int dbmStartJob(void *queue, short minimum, short maximum, void (*callback)(), CTmcTableLoader *loader) __asm__("FUN_08ebd380");
void tmcTablesLoaded() __asm__("FUN_08267778");

int CTmcTableLoader::step()
{
    if (m_state != 2) {
        navTrace(&tmcWarning, textLoadStatus, tmcLoaderStateName(m_state));
        return -2;
    }
    int count = dbmJobCount(m_queue);
    if (count <= 0) {
        navTrace(&tmcInfo, textLoadNothing);
        m_state = 6;
        return 1;
    }
    if (dbmIsBusy()) {
        navTrace(&tmcDebug, textLoadBusy);
        return 0;
    }
    m_state = 3;
    int minimum = m_minimum;
    int maximum = m_maximum;
    if (minimum > count)
        minimum = count;
    if (maximum > count)
        maximum = count;
    if (maximum < minimum)
        maximum = minimum;
    int result = dbmStartJob(m_queue, minimum, maximum, tmcTablesLoaded, this);
    if (result < 0)
        navTrace(&tmcInfo, textLoadFailed);
    return result;
}

int CTmcTableLoader::start(CTmcTableQueue *queue, int minimum, int maximum)
{
    if (m_state != 1) {
        navTrace(&tmcWarning, textAddStatus, tmcLoaderStateName(m_state));
        return -2;
    }
    int count = 0;
    for (unsigned i = 0; i < (unsigned)queue->m_count; i++) {
        STmcTableRequest request;
        if (queue->entry(i, &request)) {
            if (dbmJobAdd(m_queue, &request) >= 0)
                count++;
        }
    }
    m_minimum = minimum;
    m_maximum = maximum;
    return count;
}
