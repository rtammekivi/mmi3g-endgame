/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

class CWorkBasket {
public:
    int hasDynaps() __asm__("FUN_0829d4fc");
    int state() __asm__("FUN_0829d50c");
    void restart(int mode) __asm__("FUN_082cc2c0");
    void setState(int state) __asm__("FUN_082cc3cc");
};

struct STmcState {
    int m_source;
    int m_message;
    int m_new;
    int m_deleted;
    int m_time;
    int m_retryTime;
};

extern STmcState lastTmcState __asm__("d_09cb7e1c");
extern STmcState tmcState __asm__("d_09cb7e34");
extern CWorkBasket routeWork __asm__("d_09cb0424");
extern const char s_noCounter[] __asm__("s_09463058");
extern const char s_navMessage[] __asm__("s_09463078");
extern const char s_newMessage[] __asm__("s_09463084");
extern const char s_deleted[] __asm__("s_094630a4");
extern const char s_retry[] __asm__("s_094630bc");
extern const char s_normal[] __asm__("s_094630cc");
extern const char s_cyclic[] __asm__("s_094630e4");
extern const char s_extraNew[] __asm__("s_0946310c");
extern const char s_extraDeleted[] __asm__("s_09463130");
extern const char s_dynaps[] __asm__("s_09463158");
extern const char s_check[] __asm__("s_09463170");

int currentTime() __asm__("FUN_082ad058");
int tmcSource() __asm__("FUN_0825f94c");
int tmcMode() __asm__("FUN_082b18d8");
void resetTmcState() __asm__("FUN_082b1968");
int isTmcReady() __asm__("FUN_0826123c");
int messageCount() __asm__("FUN_08f47678");
int readMessage(int *message, int kind) __asm__("FUN_082629ac");
int readCounters(int source, int *added, int *changed, int *moved, int *deleted) __asm__("FUN_08f475dc");
int routeMessageCount() __asm__("FUN_08262c00");
int zf_tmc_pruefen() __asm__("FUN_082b1a48");

static inline int areBoth(int first, int second)
{
    return first & second;
}

int zf_tmc_pruefen()
{
    int reason = 0;
    int now = currentTime();
    int source = tmcSource();
    source = tmcMode() ? source : 0;
    if (source != tmcState.m_source) {
        resetTmcState();
        tmcState.m_source = source;
    }
    if (isTmcReady()) {
        if (!tmcState.m_source) {
            memset(&tmcState, 0, sizeof(tmcState));
            if (routeWork.hasDynaps())
                reason = 1;
        } else {
            int mode = tmcMode();
            if (mode != 1) {
            if (mode > 1 && messageCount() > 0) {
                int message;
                int deleted;
                int added;
                int changed;
                int moved;
                int count;
                if (!readMessage(&message, 0) || !readCounters(source, &added, &changed, &moved, &deleted)
                    || (count = routeMessageCount()) < 0) {
                    rgTrace(&traceWarning, s_noCounter);
                } else {
                    added = added + changed + moved;
                    if (routeWork.state() == 2 && (!count || (count > 0 && message != tmcState.m_message)))
                        routeWork.setState(1);
                    if (!routeWork.hasDynaps() && routeWork.state() != 2) {
                        if (count > 0) {
                            rgTrace(&traceDebug, s_navMessage);
                            reason = 5;
                            tmcState.m_message = message;
                            tmcState.m_deleted = deleted;
                            tmcState.m_new = added;
                            tmcState.m_time = now + 30000;
                        }
                    } else {
                        if (count > 0 && message != tmcState.m_message && added != tmcState.m_new) {
                            rgTrace(&traceDebug, s_newMessage, tmcState.m_message, message);
                            reason = 3;
                            tmcState.m_message = message;
                            tmcState.m_deleted = deleted;
                            tmcState.m_new = added;
                            tmcState.m_time = now + 30000;
                        }
                        if (tmcState.m_time && now - tmcState.m_time > 0) {
                            if (!reason && tmcState.m_deleted != deleted) {
                                rgTrace(&traceDebug, s_deleted, tmcState.m_deleted, deleted);
                                reason = 4;
                                tmcState.m_deleted = deleted;
                            }
                            if (areBoth(!reason, count > 0)
                                && (routeWork.state() == 2 || (tmcState.m_retryTime && now - tmcState.m_retryTime > 89999))) {
                                rgTrace(&traceDebug, s_retry, count);
                                reason = 2;
                            }
                            tmcState.m_time = now + 30000;
                        }
                    }
                    if (!routeWork.state()) {
                        routeWork.setState(1);
                        routeWork.restart(3);
                    }
                }
            }
            }
        }
    }
    switch (reason) {
    case 1:
        rgTrace(&traceInfo, s_normal);
        break;
    case 2:
        rgTrace(&traceInfo, s_cyclic);
        break;
    case 3:
        rgTrace(&traceInfo, s_extraNew);
        break;
    case 4:
        rgTrace(&traceInfo, s_extraDeleted);
        break;
    case 5:
        rgTrace(&traceInfo, s_dynaps);
        break;
    }
    if (reason || (lastTmcState.m_time && now - lastTmcState.m_time > 3000) || tmcState.m_source != lastTmcState.m_source
        || tmcState.m_message != lastTmcState.m_message || tmcState.m_new != lastTmcState.m_new
        || tmcState.m_deleted != lastTmcState.m_deleted) {
        rgTrace(&traceInfo, s_check, lastTmcState.m_source, tmcState.m_source, lastTmcState.m_message, tmcState.m_message,
                lastTmcState.m_new, tmcState.m_new, lastTmcState.m_deleted, tmcState.m_deleted);
        memcpy(&lastTmcState, &tmcState, sizeof(lastTmcState));
        lastTmcState.m_time = now;
    }
    return reason;
}
