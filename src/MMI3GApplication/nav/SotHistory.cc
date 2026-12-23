/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12SNavPositionC1Ev=0x08f3e364 _ZN10SotHistory5startEP13SotNavigation=0x08f37450 memset=0x0804b7cc */
#include "SotTrace.h"
#include "SotNavigation.h"

extern const char s_notSaved[] __asm__("s_09924a90");
extern const char s_noMemory[] __asm__("s_09924ae0");
int startState(SotHistory *history, SotNavigation *navigation) __asm__("FUN_08f3dc70");
int getSharedRegion(int id, SotSharedState **region, unsigned int *size) __asm__("FUN_08e82a30");
void clearSegment(SNavPosition *position) __asm__("FUN_08f37270");

void SotHistory::update()
{
    int first = 0;
    int last = 0;
    int isChanged = 0;
    SNavPosition position;
    SotPositionQueue *positions = m_navigation->positions();
    if (positions) {
        while (positions->read(&m_position, &position)) {
            if (m_tracer.process(&position))
                isChanged = 1;
            m_position = position;
        }
        m_tracer.getRange(&first, &last);
        m_tracer.publish(first, last);
        if (isChanged || first)
            sendChange();
    }
}

int SotHistory::start(SotNavigation *navigation)
{
    SotSharedState *region = 0;
    unsigned int size = 0;
    SotSharedState *state = 0;
    switch (startState(this, navigation)) {
    case 0:
        getSharedRegion(13, &region, &size);
        state = region;
        if (state->m_magic != SotSharedState::Valid)
            sotTrace(&sotError, s_notSaved);
        m_tracer.load(&state->m_tracer);
        m_position = state->m_position;
        m_tracer.notifyAll();
        break;
    case 7:
        getSharedRegion(13, &region, &size);
        state = region;
        m_tracer.init(&state->m_tracer);
        m_tracer.setMinDistance(3);
        m_tracer.setTolerance(7);
        m_tracer.setLimit(13, SotWayPointTracer::LengthLimit);
        m_tracer.setLimit(400, SotWayPointTracer::TimeLimit);
        memset(&m_position, 0, sizeof(m_position));
        clearSegment(&m_position);
        m_tracer.notifyAll();
        break;
    default:
        sotTrace(&sotError, s_noMemory);
        break;
    }
    state->m_magic = 0;
    return 0;
}
