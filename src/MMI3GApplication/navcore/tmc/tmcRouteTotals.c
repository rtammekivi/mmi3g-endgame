/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memset=0x0804b7cc __movstrSI12_i4=0x0804d180 */
#include "tmcRouteDelay.h"

enum { TMC_NO_POSITION = 0x7fffffff };

extern char s_isDisabled __asm__("d_09a32bbc");
extern int s_version __asm__("d_09c8c1a4");

int prepareMutex(TmcMutex *mutex) __asm__("FUN_08e88e3c");
int lockMutex(TmcMutex *mutex) __asm__("FUN_08e88f4c");
int unlockMutex(TmcMutex *mutex) __asm__("FUN_08e88ed8");
int checkRoute(const TmcRoute *route) __asm__("FUN_08ecc628");
int seekRoute(const TmcRoute *route, int position) __asm__("FUN_08ecccc0");
int routePosition(const TmcRoute *route) __asm__("FUN_08eccd7c");
int restartRoute(const TmcRoute *route) __asm__("FUN_08ecd0b8");
unsigned routeLink(const TmcRoute *route) __asm__("FUN_08ecd1f8");
unsigned nextRouteLink(const TmcRoute *route) __asm__("FUN_08ecd28c");
int remainingLength(const TmcRoute *route) __asm__("FUN_08ecd3a4");
int routeId(const TmcRoute *route) __asm__("FUN_08ecd524");
unsigned routeOptions(const TmcRoute *route) __asm__("FUN_08ecf5c8");
void releaseDelays() __asm__("FUN_0824afd8");

static __inline__ int isEqual(const int left, const int right)
{
    return left == right;
}

static __inline__ int isWithin(const int value, const int last)
{
    return value <= last;
}

static __inline__ int isSet(const int value)
{
    return value != 0;
}

static __inline__ int isValid(const TmcDelayTotals *const totals)
{
    return totals->m_delay >= 0;
}

static __inline__ void setRange(const int from, const int to, const int passed, int *first, int *last, int *isPassed)
{
    *first = from;
    *last = to;
    *isPassed = passed;
}

int tmcSumDelays(const TmcRoute *route, TmcRouteDelays *delays, TmcDelayTotals *totals, int mode)
{
    TmcDelayTotals added;
    int isStored;
    int isPassed;
    int position;
    int first;
    int last;
    if (!totals || !route || checkRoute(route) < 0)
        return -1;
    memset(totals, 0, sizeof(*totals));
    isStored = delays != 0;
    if (routeOptions(route) >> 13 & 1) {
        if (!tmcLockDelays(10))
            return -1;
        if (tmcHasDelays()) {
            const int isDirect = delays == 0;
            int length;
            int i;
            unsigned link;
            if (isSet(mode) & isDirect)
                goto invalid;
            position = routePosition(route);
            if (position < 0) {
                restartRoute(route);
                position = routePosition(route);
            }
            memset(&added, 0, sizeof(added));
            length = remainingLength(route);
            if (length > 0) {
                tmcAddLinkDelay(routeLink(route), length, &added, 0);
                nextRouteLink(route);
                position++;
            }
            first = position;
            last = TMC_NO_POSITION;
            isPassed = 0;
            if (isDirect <= 0) {
                prepareMutex(&delays->m_mutex);
                lockMutex(&delays->m_mutex);
                if (delays->m_isValid && delays->m_route == routeId(route) &&
                    (mode || delays->m_version == s_version)) {
                    isStored = delays->m_version == s_version;
                    if (position < delays->m_count) {
                        *totals = delays->m_totals;
                        first = position;
                        last = delays->m_count - 1;
                        isPassed = 0;
                    } else {
                        *totals = delays->m_totals;
                        setRange(delays->m_count, position - 1, 1, &first, &last, &isPassed);
                    }
                }
                unlockMutex(&delays->m_mutex);
                if (isSet(mode) & isEqual(last, TMC_NO_POSITION)) {
                    s_isDisabled = 1;
                    goto invalid;
                }
            }
            i = first;
            if (seekRoute(route, i) == 0) {
                i = first < 0 ? 0 : i;
                link = routeLink(route);
                while (isSet(link) & isWithin(i, last)) {
                    tmcAddLinkDelay(link, 0, totals, isPassed);
                    i++;
                    link = nextRouteLink(route);
                }
            }
            if (isStored && delays) {
                lockMutex(&delays->m_mutex);
                delays->m_route = routeId(route);
                delays->m_count = position;
                delays->m_totals = *totals;
                delays->m_version = s_version;
                delays->m_isValid = 1;
                unlockMutex(&delays->m_mutex);
            }
            totals->m_delay += added.m_delay;
            totals->m_data[0] += added.m_data[0];
            totals->m_data[1] += added.m_data[1];
            totals->m_delay = (long long)totals->m_delay * 0x169b2 >> 16;
            goto end;
        invalid:
            totals->m_delay = -1;
            totals->m_data[0] = 0;
            totals->m_data[1] = 0;
        }
    end:
        releaseDelays();
    }
    if (isValid(totals) & isSet(isStored))
        s_isDisabled = 0;
    return isValid(totals);
}
