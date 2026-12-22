/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12SNavPositionC1Ev=0x08f3e364 memset=0x0804b7cc */
#include "SotTrace.h"
#include "SotHistory.h"

extern const char s_notSaved[] __asm__("s_09924a90");
extern const char s_noMemory[] __asm__("s_09924ae0");

int startState() __asm__("FUN_08f3dc70");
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
