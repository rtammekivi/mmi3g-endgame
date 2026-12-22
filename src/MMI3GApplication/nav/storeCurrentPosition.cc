/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: atomic_set_value=0x0804b36c _ZN14CPositionStateC1Es=0x082019a0 */
#include "CGrmCommunication.h"
#include "CGrmUtilities.h"
#include "CNavCoordinate.h"
#include "CRouteHandle.h"
#include "CScoutInOut.h"
#include "navTrace.h"

extern char grmTrace[] __asm__("d_09b0dac8");
extern unsigned systemState __asm__("d_09d11b3c");
extern const char s_noWay[] __asm__("s_0941ab60");
extern const char s_caller[] __asm__("s_0941abb8");
extern const char s_offroadFailed[] __asm__("s_0941abe8");
extern const char s_noTwid[] __asm__("s_0941ac44");
extern const char s_changedStart[] __asm__("s_0941acac");
extern const char s_changedDirection[] __asm__("s_0941ad0c");

extern "C" unsigned atomic_set_value(unsigned *value, unsigned bits);

CGrmCommunication *grmCommunication() __asm__("FUN_08208448");
int clearDestination(int number) __asm__("FUN_08ecb8b0");
int readDestination(int number, SScoutDestination *destination) __asm__("FUN_08ecb728");
int writeDestination(int number, const SScoutDestination *destination) __asm__("FUN_08ecb604");
int setReference(int number, int index) __asm__("FUN_08ecb588");
int addTwid(SScoutDestination *destination, int twid) __asm__("FUN_08ecb944");
int setType(SScoutDestination *destination, int type) __asm__("FUN_08ecb9ec");
short readCurrentPosition(int *twid, SNavPosition *position, const char *caller) __asm__("FUN_08eabf20");
int searchOffroadStart(const SNavPosition *position, int option, int radius) __asm__("FUN_082b3f74");
int currentDestination(int trip) __asm__("FUN_08ed1420");
int readDirection(unsigned segment, char *direction) __asm__("FUN_08201ac4");
int storeCurrentPosition(int trip, int destination) __asm__("FUN_08201b0c");

class CPositionState {
public:
    enum { eMatched = 1, eOffroad = 2 };

    CPositionState(short state);

    int isSet(int flag) const __asm__("FUN_082019b0");
    int value() const __asm__("FUN_08201afc");

private:
    short m_state;
};

static inline short isSystemStarting()
{
    unsigned starting = atomic_set_value(&systemState, 0) & 8;
    return starting != 0;
}

enum { eCurrentStart = 60, eCurrentPosition = 13 };

int storeCurrentPosition(int trip, int destination)
{
    SScoutDestination stored;
    int isStored;
    do {
        clearDestination(destination);
        if (readDestination(destination, &stored)) {
            isStored = 0;
            break;
        }
        int twid = 0;
        if (grmCommunication()->isRGActive(0)) {
            CRouteHandle way;
            way.openCurrent();
            if (way.check() == 0)
                twid = way.isValid();
            else
                navTrace(grmTrace, s_noWay);
        }
        if (twid == 0) {
            CPositionState state(readCurrentPosition(&twid, &stored.m_position, s_caller));
            if (state.isSet(CPositionState::eOffroad) && !state.isSet(CPositionState::eMatched)) {
                twid = searchOffroadStart(&stored.m_position, 0, 0);
                if (!twid) {
                    navTrace(grmTrace, s_offroadFailed);
                    isStored = 0;
                    break;
                }
            } else if (!state.value()) {
                SScoutDestination start;
                if (readDestination(eCurrentStart, &start) == 0 && start.m_twidCount > 0) {
                    twid = start.m_twids[0];
                } else {
                    navTrace(grmTrace, s_noTwid);
                    isStored = 0;
                    break;
                }
            }
            if (isSystemStarting() == 1 && !grmCommunication()->isRGActive(0)) {
                int current = currentDestination(trip);
                SScoutDestination start;
                if (current != -1 && readDestination(current, &start) == 0 && start.m_twidCount > 0) {
                    navTrace(grmTrace, s_changedStart, twid, start.m_twids[0]);
                    twid = start.m_twids[0];
                }
            }
        }
        char direction;
        if (readDirection(twid & ~0x8001, &direction)) {
            int current = twid & 1;
            if (direction != current) {
                twid = (direction == 1) | (twid & ~0x8001);
                navTrace(grmTrace, s_changedDirection, twid);
            }
        }
        if (addTwid(&stored, twid)) {
            isStored = 0;
            break;
        }
        if (!segmentCoordinate(twid, (CNavCoordinate *)&stored.m_position)) {
            isStored = 0;
            break;
        }
        if (setType(&stored, eCurrentPosition)) {
            isStored = 0;
            break;
        }
        setReference(destination, 0);
        writeDestination(destination, &stored);
        isStored = 1;
    } while (0);
    return isStored;
}
